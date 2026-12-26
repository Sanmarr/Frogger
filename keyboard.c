/* 
 * File:   keyboard.c
 * Author: Ignacio Sammartino
 *
 * Created on March 25, 2023, 11:52 AM
 */

#include <stdio.h>
#include <pthread.h>

#include "keyboard_settings.h"
#include "display_settings.h"
#include "sim.h"
#include "sound.h"
#include "backEnd.h"

/**********************************************************************************************
*	void check_display_status(world_t* sim, int keyPressed):
*	Funcion encargada de evaluar en que instancia del programa se encuentra el usuario y que 
*	el teclado funcione acorde a lo que se ve
**********************************************************************************************/
static void check_display_status(world_t* sim, int keyPressed);

/**********************************************************************************************
*	static int check_position(world_t* sim, int keys):
*	Funcion encargada de evaluar si es posible el moviemiento que se pretende realizar con las
*	flechas direccionales, ya sea en el juego o en una de las pantallas de menu
**********************************************************************************************/
static int check_position(world_t* sim, int keys);

/**********************************************************************************************
*	static void position_frog(world_t* sim, int key):
*	Funcion encargada de evaluar si es posible el moviemiento que se pretende realizar con las
*	flechas direccionales, ya sea en el juego o en una de las pantallas de menu
**********************************************************************************************/
static void position_frog(world_t* sim, int key);

void* keyboard(void* simPtrPtr)
{
    world_t** simPtr = (world_t**)simPtrPtr;
    world_t *sim = *simPtr;
    int key;
    
    //Mientras el programa se encuentre encendido
    while( sim->running )   
    {
        //Espera el evento y analiza que tipo de evento es
        al_wait_for_event(sim->event_queue, &(sim->event));   
        switch(sim->event.type)  
        {
            //Si es un evento del timer (determinado por FPS en display.h)  
            //Se actualiza el display
            case ALLEGRO_EVENT_TIMER:    
                sim->redraw = ON;
                break;
                
            //Si se presiona una tecla se evalua cual   
            case ALLEGRO_EVENT_KEY_DOWN:    
                
                sim->key_pressed = (sim->event.keyboard.keycode);
                key = (sim->event.keyboard.keycode);

                if(key == ALLEGRO_KEY_ESCAPE)
                {
                    sim->running = OFF; //program finishes
                    break;
                }
                if(key!= ALLEGRO_KEY_ESCAPE)
                {
                    check_display_status(sim,key);
                    break;
                }    
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                sim->running = OFF;
                sim-> key_pressed = ALLEGRO_KEY_ESCAPE;   
                break;
        }
    }
    printf("Fin de keyboard thread \n");
    pthread_exit(0);
}

static void check_display_status(world_t* sim, int key)
{
    static int nickname_len = 0;
    switch(sim->menu_status)
    {
        case(GAME):
            play_sound(sim, MOVEMENT_SOUND);      
            
            //Se evalua si es pausa
            if(key == ALLEGRO_KEY_P)
            {
                check_position(sim, ALLEGRO_KEY_P);
            }
            //Se evalua si una tecla direccional
            else
            {
                position_frog(sim, key); 
            }
            break;
            
        case(PAUSE_MENU):
            
            if(key == ALLEGRO_KEY_P)
            {
                sim->menu_status = GAME;
            }
            else if(key == ALLEGRO_KEY_UP)   
            {
                check_position(sim,ALLEGRO_KEY_UP); 
            }
            else if(key == ALLEGRO_KEY_DOWN)
            {
                check_position(sim,ALLEGRO_KEY_DOWN);   
            }
            else if(key == ALLEGRO_KEY_LEFT)
            {
                check_position(sim,ALLEGRO_KEY_LEFT);   
            }
            else if(key == ALLEGRO_KEY_RIGHT)
            {
                check_position(sim,ALLEGRO_KEY_RIGHT);  
            }
            else if((key == ALLEGRO_KEY_SPACE) || (key == ALLEGRO_KEY_ENTER) )
            {
                sim-> select_option.pressed = 1;  
            }
            break;
            
        case(NICKNAME_MENU):
            play_sound(sim, MENU_SOUND);
             
            if(key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_DOWN)
                    check_position(sim,key); 
            
            if (key == ALLEGRO_KEY_DELETE || key == ALLEGRO_KEY_BACKSPACE ) {
                if (nickname_len > 0) 
                {
                    nickname_len--;
                    sim->nickName[nickname_len] = ' ';
                    
                }
            }
            else if (key >= ALLEGRO_KEY_A && key <= ALLEGRO_KEY_Z) {
                if (nickname_len < 4) 
                {
                    sim->nickName[nickname_len] = key - ALLEGRO_KEY_A + 'a';
                    nickname_len++;
                }
            }
            
            else if (key >= ALLEGRO_KEY_0 && key <= ALLEGRO_KEY_9) {
                if (nickname_len < 4) 
                {
                    sim->nickName[nickname_len] = key - ALLEGRO_KEY_0 + '0';
                    nickname_len++;
                }
            }
            else if((key == ALLEGRO_KEY_SPACE) || (key == ALLEGRO_KEY_ENTER)) 
            {
                sim-> select_option.pressed = 1;
                nickname_len = 0;
            }
            break;
        
        default:
            
            play_sound(sim, MENU_SOUND);      

            if(key == ALLEGRO_KEY_UP)  
            {
                check_position(sim,ALLEGRO_KEY_UP); 
            }
            else if(key == ALLEGRO_KEY_DOWN)
            {
                check_position(sim,ALLEGRO_KEY_DOWN);   
            }
            else if(key == ALLEGRO_KEY_LEFT)
            {
                check_position(sim,ALLEGRO_KEY_LEFT);   
            }
            else if(key == ALLEGRO_KEY_RIGHT)
            {
                check_position(sim,ALLEGRO_KEY_RIGHT);  
            }
            else if((key == ALLEGRO_KEY_SPACE) || (key == ALLEGRO_KEY_ENTER))
            {
                sim->select_option.pressed = ON;  
            }
            break;
          
    }
}

static int check_position(world_t* sim, int keys) 
{
    //dato si es posible el movimiento 
    short int state = OFF;    
    if(sim->menu_status == GAME)    
    {
        // Analizo que tecla se presiono
        switch (keys)   
        {
            case(ALLEGRO_KEY_P):
            {
                sim->menu_status = PAUSE_MENU;
                sim->select_option = SELECT_RETURN_TO_GAME;
                break;
            }
            
            case(ALLEGRO_KEY_UP):
            {
                //Evalua si se encuentra en el borde superior
                if( (sim->objetos[FROG].y) > 3)    
                {
                    state = 1;
                }
                break;
            }

            case(ALLEGRO_KEY_DOWN):
            {
                //Evalua si se encuentra en el borde inferior
                if( (sim->objetos[FROG].y) < 14)   
                {
                    state = 1;
                }
                break;
            }

            case(ALLEGRO_KEY_LEFT):
            {
                //Evalua si se encuentra en el borde izquierdo
                if( (sim->objetos[FROG].x[0]) > 0)   
                {
                    state = 1;
                }
                break;
            }

            case( ALLEGRO_KEY_RIGHT):
            {
                //Evalua si se encuentra en el borde derecho
                if( (sim->objetos[FROG].x[0]) < 15)    
                {
                    state = 1;
                }
                break;
            }
        } 
    }
    
    else if(sim->menu_status == MAIN_MENU)       
    {
        //Analiza que tecla se presiona
        switch (keys)   
        {
            case(ALLEGRO_KEY_UP):
            {
                if( sim->select_option.y_start == SELECT_PLAY.y_start )  
                {
                    sim->select_option = SELECT_EXIT;
                }
                else if(sim->select_option.y_start == SELECT_LEADERBOARDS.y_start  )  
                {
                    sim->select_option = SELECT_PLAY;
                }
                else if(sim->select_option.y_start  == SELECT_EXIT.y_start )  
                {
                    sim->select_option = SELECT_LEADERBOARDS;
                }
                break;
            }

            case(ALLEGRO_KEY_DOWN):
            {
                if( sim->select_option.y_start == SELECT_PLAY.y_start )  
                {
                    sim->select_option = SELECT_SETTINGS;
                }
                else if(sim->select_option.y_start == SELECT_SETTINGS.y_start )  
                {
                    sim->select_option = SELECT_EXIT; 
                }
                else if(sim->select_option.y_start == SELECT_EXIT.y_start) 
                {
                    sim->select_option = SELECT_PLAY;
                }
                break;
            }

            case(ALLEGRO_KEY_LEFT):
            
                //printf("solo flechas arriba y abajo\n");
                break;
            

            case(ALLEGRO_KEY_RIGHT):
            
                //printf("solo flechas arriba y abajo\n");
                break;
            
        }   
    }
    
    else if (sim->menu_status == NICKNAME_MENU)  
    {
        switch (keys) 
        {
            case(ALLEGRO_KEY_UP):
            {
                if( sim->select_option.y_start == SELECT_NICKNAME.y_start)  
                {
                    sim->select_option = SELECT_RETURN;
                }
                else if(sim->select_option.y_start == SELECT_RETURN.y_start )  
                {
                    sim->select_option = SELECT_NICKNAME;
                }
                break;
            }

            case(ALLEGRO_KEY_DOWN):
            {
                if( sim->select_option.y_start == SELECT_NICKNAME.y_start )  
                {
                    sim->select_option = SELECT_RETURN;
                }
                else if(sim->select_option.y_start == SELECT_RETURN.y_start) 
                {
                    sim->select_option = SELECT_NICKNAME;
                }
                break;
            }

            case(ALLEGRO_KEY_LEFT):
            {
                //printf("solo flechas arriba y abajo\n");
                break;
            }

            case(ALLEGRO_KEY_RIGHT):
            {
                //printf("solo flechas arriba y abajo\n");
                break;
            }
        }
    }
    
    else if(sim->menu_status == HALL_OF_FAME_MENU)   
    {
    //  no operation 
    }
    
    else if(sim->menu_status == CHOOSE_FROG_MENU)
    {
        switch (keys) 
        {
            case(ALLEGRO_KEY_UP):
            {
                if( (sim->select_option.y_start) > 8*CUADRADITO_SIZE)
                { 
                    if(sim->select_option.y_start == 14*CUADRADITO_SIZE)
                        sim->select_option.x_end -= CUADRADITO_SIZE;
                        
                    sim->select_option.y_start -= (2*CUADRADITO_SIZE);
                    sim->select_option.y_end -= (2*CUADRADITO_SIZE);   
                }
                
                break;
            }

            case(ALLEGRO_KEY_DOWN):
            {
                if(sim->select_option.y_start < 14*CUADRADITO_SIZE)
                {
                    if( (sim->select_option.y_start == 12*CUADRADITO_SIZE) && (sim->select_option.x_start == (7*CUADRADITO_SIZE - CUADRADITO_SIZE/2)) )
                    { /* no operation (por alguno motivo no funciona con !=) */ }  
                    else
                    {
                        sim->select_option.y_start += (2*CUADRADITO_SIZE);
                        sim->select_option.y_end += (2*CUADRADITO_SIZE);
                    }
                    
                    if(sim->select_option.y_start == 14*CUADRADITO_SIZE)    
                        sim->select_option.x_end += CUADRADITO_SIZE;
                }
                
                break;
            }

            case(ALLEGRO_KEY_LEFT):
            {
                if( sim->select_option.x_start > 3*CUADRADITO_SIZE && (sim->select_option.y_start != 14*CUADRADITO_SIZE) )
                { 
                    sim->select_option.x_start -= (4*CUADRADITO_SIZE - CUADRADITO_SIZE/2);
                    sim->select_option.x_end -= (4*CUADRADITO_SIZE - CUADRADITO_SIZE/2);   
                }
                
                break;
            }

            case(ALLEGRO_KEY_RIGHT):
            {
                if( sim->select_option.x_start < (7*CUADRADITO_SIZE - CUADRADITO_SIZE/2) && (sim->select_option.y_start != 14*CUADRADITO_SIZE) )
                { 
                    sim->select_option.x_start += (4*CUADRADITO_SIZE - CUADRADITO_SIZE/2);
                    sim->select_option.x_end += (4*CUADRADITO_SIZE  -CUADRADITO_SIZE/2);   
                }
                
                break;
            }
        }   
    }
    
    else if(sim->menu_status == PAUSE_MENU)    
    {
        //Analiza que tecla se presiona
        switch (keys)   
        {
            case(ALLEGRO_KEY_P):
            {
                sim->menu_status = GAME;
            }
            case(ALLEGRO_KEY_UP):
            {
                if( sim->select_option.y_start == SELECT_RETURN_TO_GAME.y_start )  
                {
                    sim->select_option = SELECT_EXIT;
                }
                else if(sim->select_option.y_start == SELECT_VOLUME.y_start )  
                {
                    sim->select_option = SELECT_RETURN_TO_GAME;
                }
                else if(sim->select_option.y_start == SELECT_EXIT.y_start)  
                {
                    sim->select_option = SELECT_VOLUME;
                }
                break;
            }

            case(ALLEGRO_KEY_DOWN):
            {
                if( sim->select_option.y_start== SELECT_RETURN_TO_GAME.y_start )  
                {
                    sim->select_option = SELECT_VOLUME;
                }
                else if(sim->select_option.y_start == SELECT_VOLUME.y_start )  
                {
                    sim->select_option = SELECT_EXIT;
                }
                else if(sim->select_option.y_start == SELECT_EXIT.y_start)  
                {
                    sim->select_option = SELECT_RETURN_TO_GAME;
                }
                break;
            }

            case(ALLEGRO_KEY_LEFT):
            {
                //printf("solo flechas arriba y abajo\n");
                break;
            }

            case(ALLEGRO_KEY_RIGHT):
            {
                //printf("solo flechas arriba y abajo\n");
                break;
            }
        }   
    }
    
    else
        printf("Error de: (sim->menu_status) en keyboard.c: check_position(world_t* sim, int keys) \n");
    
    return state;
}


static void position_frog(world_t* sim, int key) 
{  
    if( (key == ALLEGRO_KEY_UP) )   
    {
         //evalua si se puede mover la rana. Si puede, entra al if, de lo contrario esta chocando con una pared
        if( check_position(sim, ALLEGRO_KEY_UP) )   
        {
            sim->key_pressed = ALLEGRO_KEY_UP;
            (sim->objetos[FROG].y) = (sim->objetos[FROG].y) - 1;
            sim->rotation_flag = 0;
            sim->objetos[FROG].speed = 0;
        }
    }
    
    
    else if( (key == ALLEGRO_KEY_DOWN) ) 
    {
        //Evalua si se puede mover la rana. Si puede, entra al if, de lo contrario esta chocando con una pared
        if( check_position(sim, ALLEGRO_KEY_DOWN) )  
        {
            sim->key_pressed = ALLEGRO_KEY_DOWN;     
            (sim->objetos[FROG].y) = (sim->objetos[FROG].y) + 1;    
            sim->rotation_flag = ALLEGRO_FLIP_VERTICAL;
            sim->objetos[FROG].speed = 0;
        }
    }
    
    
    else if( (key == ALLEGRO_KEY_LEFT) )
    {   
        //Evalua si se puede mover la rana. Si puede, entra al if, de lo contrario esta chocando con una pared
        if( check_position(sim, ALLEGRO_KEY_LEFT) )
        {
            sim->key_pressed = ALLEGRO_KEY_LEFT; 
            if(!(sim->objetos[FROG].y <= sim->objetos[TORTU1].y && sim->objetos[FROG].y >= sim->objetos[TRONCO2].y))
                (sim->objetos[FROG].x[0]) = (sim->objetos[FROG].x[0]) - 1 ;    
            sim->rotation_flag = ALLEGRO_FLIP_HORIZONTAL;
        }
    }
    
    else if( (key == ALLEGRO_KEY_RIGHT) )
    {
        //Evalua si se puede mover la rana. Si puede, entra al if, de lo contrario esta chocando con una pared
        if( check_position(sim, ALLEGRO_KEY_RIGHT) ) 
        {
            sim->key_pressed = ALLEGRO_KEY_RIGHT;    
            if(!(sim->objetos[FROG].y <= sim->objetos[TORTU1].y && sim->objetos[FROG].y >= sim->objetos[TRONCO2].y))
                (sim->objetos[FROG].x[0]) = (sim->objetos[FROG].x[0]) + 1;    
            sim->rotation_flag = 0;
        }
    }
         
}
