/*
 * File:   backEnd.c
 * Logica del juego: transito, rio, nenufares y niveles.
 */

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "backEnd.h"
#include "winCond.h"

#ifndef RASPI
    #include "make.h"
    #include "sound.h"
#endif

#define INC_RATE 0.05       //aumento de velocidad por nivel
//Topes de dificultad: con mas velocidad o mas vehiculos (ver max_rep) hay momentos en que no queda
//ningun camino para cruzar la calle
#define MAX_SPEED_UP 1.25
#define MAX_LEVEL 100

#define VEL(v) ((v)*(3.0/60)/20.0)

//Velocidades en cuadraditos por paso de simulacion
#ifdef RASPI
    #define X_CAR_SPEED 30
    #define X_BOAT_SPEED 6
    #define FROG_MIN_X 0.0
    #define FROG_MAX_X 15.99
    #define LILY_TOLERANCE 0.5
#else
    #define X_CAR_SPEED 7.2
    #define X_BOAT_SPEED 3.6
    #define FROG_MIN_X -0.5
    #define FROG_MAX_X 15.5
    #define LILY_TOLERANCE 0.7      //que tan lejos del centro del nenufar se puede caer

    //Ciclo de las tortugas que se hunden
    #define TURTLE_CYCLE   (7 * TICKS_PER_SEC)
    #define TURTLE_WARN_AT (4 * TICKS_PER_SEC)
    #define TURTLE_DIVE_AT (TURTLE_WARN_AT + 3 * TICKS_PER_SEC / 2)

    #define FLY_TICKS (5 * TICKS_PER_SEC)
#endif

static void move_traffic(world_t* sim);
static void check_lily(world_t* sim);
static void check_level_complete(world_t* sim);
static int touches(const world_t* sim, int macro_type, int k);
static int find_boat(const world_t* sim, int* type, int* rep);
static int in_water(const world_t* sim);

#ifndef RASPI
static void update_fly(world_t* sim);
static int on_croc_head(const world_t* sim, int macro_type, int k);
#endif

static float random01(void)
{
    return rand() / (RAND_MAX + 1.0f);
}

void initialize_objects(world_t* sim)
{
    static const float speed[OBJ_MAX] = {0, X_CAR_SPEED * VEL(5), X_CAR_SPEED * VEL(5),
                        X_CAR_SPEED * VEL(9), X_CAR_SPEED * VEL(5), X_CAR_SPEED * VEL(5), X_BOAT_SPEED * VEL(5),
                        X_BOAT_SPEED * VEL(5), X_BOAT_SPEED * VEL(5), X_BOAT_SPEED * VEL(5)};
    //Sentido de cada carril en el primer nivel
    static const int direction[OBJ_MAX] = {1, -1, 1, -1, -1, 1, -1, 1, -1, 1};
    static const int coor_y[OBJ_MAX] = {ROW_START, 13, 12, 11, 10, 9, 7, 6, 5, 4};

    //Cantidad de copias en el primer nivel, maximo de copias y ancho de cada objeto
    #ifndef RASPI
        static const int base_rep[OBJ_MAX] = {1, 3, 3, 1, 4, 3, 3, 3, 3, 3};
        static const int max_rep[OBJ_MAX] = {1, 4, 3, 2, 4, 3, 3, 3, 3, 3};
        static const int squares[OBJ_MAX] = {1, 1, 1, 1, 1, 2, 3, 3, 3, 3};
    #else
        static const int base_rep[OBJ_MAX] = {1, 3, 0, 1, 0, 3, 3, 3, 3, 3};
        static const int max_rep[OBJ_MAX] = {1, 4, 0, 2, 0, 3, 3, 3, 3, 3};
        static const int squares[OBJ_MAX] = {1, 1, 1, 1, 1, 2, 5, 5, 5, 5};
    #endif

    int i, k;
    int river_sign = (rand() % 2) ? 1 : -1;

    sim->lives = CANT_DE_VIDAS;
    if(sim->nivel == 0)
    {
        sim->points = 0;
    }

    for(i = 0; i < CANT_LILYS; i++)
    {
        sim->lily[i] = 0;
    }

    float speed_up = pow(1 + INC_RATE, sim->nivel);
    if(speed_up > MAX_SPEED_UP)
    {
        speed_up = MAX_SPEED_UP;
    }

    for(i = CAR1; i < OBJ_MAX; i++)
    {
        object_t* obj = &sim->objetos[i];
        int sign = direction[i];
        int rep = base_rep[i];

        if(sim->nivel >= 1)
        {
            if(i > TRUCK)
            {
                //En el rio las filas vecinas siempre van en sentidos opuestos: con el mismo sentido y
                //la misma velocidad sus botes podrian no alinearse nunca, y no se podria cruzar
                sign = direction[i] * river_sign;
                rep = rand() % 2 + 2;       //botes: minimo 2, maximo 3
            }
            else if(rep != 0)
            {
                sign = (rand() % 2) ? 1 : -1;
                rep += sim->nivel / 2 + rand() % 2;     //cada vez mas transito, nunca menos que al principio
                if(rep > max_rep[i])
                {
                    rep = max_rep[i];
                }
            }
        }

        obj->y = coor_y[i];
        obj->speed = sign * speed[i] * speed_up;
        obj->cant_squares = squares[i];
        obj->screen_rep = rep;

        //Se divide el carril en partes iguales y cada copia cae en un lugar al azar de la suya,
        //dejando siempre el espacio minimo con la siguiente
        int min_sep = (i < TRUCK) ? MIN_SEP_CAR : (i == TRUCK) ? MIN_SEP_TRUCK : MIN_SEP_BOAT;
        float slot = rep ? (float)(16 + squares[i]) / rep : 0;
        float margin = slot - squares[i] - min_sep;
        if(margin < 0)
        {
            margin = 0;
        }
        for(k = 0; k < rep; k++)
        {
            obj->x[k] = k * slot + random01() * margin - squares[i];
        }
    }

    sim->objetos[FROG].cant_squares = 1;
    sim->objetos[FROG].screen_rep = 1;
    rePositionFrog(sim);

    #ifndef RASPI
        sim->dying_ticks = 0;
        sim->banner_ticks = 0;
        sim->fly_lily = -1;
        sim->fly_ticks = FLY_TICKS;
        assign_images(sim);
    #endif
}


void move_objects(world_t* sim)
{
    object_t* frog = &sim->objetos[FROG];

    move_traffic(sim);

    #ifndef RASPI
        sim->tick++;
        if(sim->hop_ticks > 0)
        {
            sim->hop_ticks--;
        }
        if(sim->dying_ticks > 0)        //la rana no participa hasta que termine la animacion
        {
            if(--sim->dying_ticks == 0)
            {
                finishDeath(sim);
            }
            return;
        }
        if(--sim->time_left <= 0)
        {
            killFrog(sim, DEATH_TIME);
            return;
        }
        update_fly(sim);
    #endif

    if(in_water(sim))
    {
        int type, rep;

        if(!frog->speed)
        {
            sim->onBoard = 0;
        }
        frog->x[0] += frog->speed;      //la rana se mueve con el bote

        if(frog->x[0] < FROG_MIN_X || frog->x[0] > FROG_MAX_X)     //el bote la saco de la pantalla
        {
            killFrog(sim, DEATH_WATER);
            return;
        }
        if(find_boat(sim, &type, &rep))
        {
            #ifdef RASPI
            if(!sim->onBoard)
            #endif
                frog->speed = sim->objetos[type].speed;
            sim->onBoard = 1;

            #ifndef RASPI
            if(on_croc_head(sim, type, rep))
            {
                killFrog(sim, DEATH_CROC);
            }
            #endif
            return;
        }
        #ifdef RASPI
        if(sim->onBoard)        //en la matriz de leds, una vez a bordo no se cae
        {
            return;
        }
        #endif
        killFrog(sim, DEATH_WATER);
        return;
    }

    sim->onBoard = 0;
    frog->speed = 0;

    if(frog->y == ROW_LILY)
    {
        check_lily(sim);
        return;
    }

    //En tierra la coordenada x es un numero entero entre 0 y 15
    frog->x[0] = (int)(frog->x[0] + 0.5);
    if(frog->x[0] > 15)
    {
        frog->x[0] = 15;
    }

    if(collide(sim))
    {
        killFrog(sim, DEATH_CAR);
    }
}


static void move_traffic(world_t* sim)
{
    int i, k;
    for(i = CAR1; i < OBJ_MAX; i++)
    {
        object_t* obj = &sim->objetos[i];
        float lap = 16 + obj->cant_squares;     //recorrido completo: la pantalla mas el ancho del objeto

        for(k = 0; k < obj->screen_rep; k++)
        {
            obj->x[k] += obj->speed;

            //Al salir por un lado entra por el otro, sin perder la separacion con los demas
            if(obj->speed > 0 && obj->x[k] >= 16)
            {
                obj->x[k] -= lap;
            }
            else if(obj->speed < 0 && obj->x[k] <= -obj->cant_squares)
            {
                obj->x[k] += lap;
            }
        }
    }
}


//Resuelve la llegada de la rana a la fila de los nenufares
static void check_lily(world_t* sim)
{
    object_t* frog = &sim->objetos[FROG];
    int i;

    for(i = 0; i < CANT_LILYS; i++)
    {
        //Los nenufares estan en x = 2, 4, 6, 8, 10 y 12
        if(!sim->lily[i] && fabs(frog->x[0] - (2 + 2*i)) <= LILY_TOLERANCE)
        {
            sim->lily[i] = 1;
            sim->points += POINTS_LILY;
            #ifndef RASPI
                sim->points += sim->time_left / TICKS_PER_SEC;      //un punto por segundo restante
                if(sim->fly_lily == i)
                {
                    sim->points += POINTS_FLY;
                    sim->fly_lily = -1;
                    sim->fly_ticks = FLY_TICKS;
                }
                play_sound(sim, MENU_SELECT_SOUND);
            #endif
            rePositionFrog(sim);
            check_level_complete(sim);
            return;
        }
    }

    #ifndef RASPI
        killFrog(sim, DEATH_BANK);      //cayo en la orilla o en un nenufar ocupado
    #endif
}


static void check_level_complete(world_t* sim)
{
    int i;
    for(i = 0; i < CANT_LILYS; i++)
    {
        if(!sim->lily[i])
        {
            return;
        }
    }

    sim->nivel++;
    sim->points += POINTS_LEVEL;

    if(sim->nivel > MAX_LEVEL)
    {
        #ifdef RASPI
            sim->menu_status = MAIN_MENU;
            sim->key_pressed = WIN;     //indica q el jugador GANO
            sim->nivel = 0;
        #else
            gameOver(sim);              //guarda el puntaje y muestra el ranking
            return;
        #endif
    }
    initialize_objects(sim);

    #ifndef RASPI
        sim->banner_ticks = BANNER_TICKS;
        play_sound(sim, WIN_SOUND);
    #endif
}


static int in_water(const world_t* sim)
{
    int y = sim->objetos[FROG].y;
    return y <= sim->objetos[TORTU1].y && y >= sim->objetos[TRONCO2].y;
}


//Indica si la rana toca la copia k del objeto
static int touches(const world_t* sim, int macro_type, int k)
{
    const object_t* obj = &sim->objetos[macro_type];
    float frog_x = sim->objetos[FROG].x[0];

    if(obj->y != sim->objetos[FROG].y)
    {
        return 0;
    }

    #ifdef RASPI
        //En la matriz de leds se compara led a led
        int i;
        for(i = 0; i < obj->cant_squares; i++)
        {
            if((int)frog_x == (int)round_if(obj->x[k] + i, obj->speed))
            {
                return 1;
            }
        }
        return 0;
    #else
        if(macro_type > TRUCK)      //en un bote alcanza con que este apoyado el centro de la rana
        {
            return frog_x + 0.5 >= obj->x[k] && frog_x + 0.5 <= obj->x[k] + obj->cant_squares;
        }
        //con los vehiculos se perdonan los roces
        return frog_x + 0.8 > obj->x[k] && frog_x + 0.2 < obj->x[k] + obj->cant_squares;
    #endif
}


int collide(world_t* sim)
{
    int macro_type, k;
    for(macro_type = CAR1; macro_type <= TRUCK; macro_type++)
    {
        for(k = 0; k < sim->objetos[macro_type].screen_rep; k++)
        {
            if(touches(sim, macro_type, k))
            {
                return 1;
            }
        }
    }
    return 0;
}


//Busca el bote que sostiene a la rana. Devuelve 0 si no hay ninguno.
static int find_boat(const world_t* sim, int* type, int* rep)
{
    int i, k;
    for(i = TORTU1; i < OBJ_MAX; i++)
    {
        for(k = 0; k < sim->objetos[i].screen_rep; k++)
        {
            if(!touches(sim, i, k))
            {
                continue;
            }
            #ifndef RASPI
            if(turtle_state(sim, i, k) == TURTLE_UNDER)
            {
                continue;
            }
            #endif
            *type = i;
            *rep = k;
            return 1;
        }
    }
    return 0;
}


#ifndef RASPI

int move_frog(world_t* sim, int dx, int dy)
{
    object_t* frog = &sim->objetos[FROG];
    float x = frog->x[0] + dx;
    int y = frog->y + dy;

    if(sim->dying_ticks > 0 || sim->banner_ticks > 0)
    {
        return 0;
    }

    sim->facing = dy < 0 ? LOOK_UP : dy > 0 ? LOOK_DOWN : dx < 0 ? LOOK_LEFT : LOOK_RIGHT;

    if(x < FROG_MIN_X || x > FROG_MAX_X || y < ROW_LILY || y > ROW_START)
    {
        return 0;
    }

    frog->x[0] = x;
    frog->y = y;
    if(dy)
    {
        frog->speed = 0;        //se bajo del bote; si cae en otro, toma su velocidad
    }
    if(y < sim->best_row && y > ROW_LILY)
    {
        sim->best_row = y;
        sim->points++;
    }
    sim->hop_dx = dx;
    sim->hop_dy = dy;
    sim->hop_ticks = HOP_TICKS;
    return 1;
}


int turtle_state(const world_t* sim, int macro_type, int k)
{
    //Se hunde un grupo de la primera fila; desde el segundo nivel, tambien uno de la otra
    if(k != 0 || !(macro_type == TORTU1 || (macro_type == TORTU2 && sim->nivel >= 1)))
    {
        return TURTLE_UP;
    }

    unsigned int phase = (sim->tick + (macro_type == TORTU2 ? TURTLE_CYCLE / 2 : 0)) % TURTLE_CYCLE;
    if(phase >= TURTLE_DIVE_AT)
    {
        return TURTLE_UNDER;
    }
    return phase >= TURTLE_WARN_AT ? TURTLE_WARNING : TURTLE_UP;
}


int is_croc(const world_t* sim, int macro_type, int k)
{
    return macro_type == TRONCO2 && k == 0 && sim->nivel >= 1;
}


//La cabeza ocupa el casillero de adelante; el resto del cocodrilo se puede pisar
static int on_croc_head(const world_t* sim, int macro_type, int k)
{
    if(!is_croc(sim, macro_type, k))
    {
        return 0;
    }
    const object_t* croc = &sim->objetos[macro_type];
    float center = sim->objetos[FROG].x[0] + 0.5 - croc->x[k];
    return croc->speed > 0 ? center > croc->cant_squares - 1 : center < 1;
}


//La mosca aparece cada tanto en un nenufar libre y da puntos extra
static void update_fly(world_t* sim)
{
    if(--sim->fly_ticks > 0)
    {
        return;
    }
    sim->fly_ticks = FLY_TICKS;

    if(sim->fly_lily >= 0)
    {
        sim->fly_lily = -1;
        return;
    }
    int i = rand() % CANT_LILYS;
    while(sim->lily[i])         //siempre queda alguno libre: si no, se pasa de nivel
    {
        i = (i + 1) % CANT_LILYS;
    }
    sim->fly_lily = i;
}

#endif


float round_if(float n, float speed)
{
    if(speed > 0)       //si la velocidad es mayor a 0
    {
        if(n >= (int)n + 0.5)       //redondeo al entero proximo mayor
        {
            return ( (int)n+1 );
        }
        else
        {
            return n;
        }
    }
    else if(speed < 0)
    {
        
        if(n <= (int)n + 0.5)       
        {
            return ( (int)n );  
        }
        else
        {
            return n + 1;
        }
    }
    return n;
}
