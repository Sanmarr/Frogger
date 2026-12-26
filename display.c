/* 
 * File:   display.c
 * Author: sanmar
 *
 * Created on March 25, 2023, 11:52 AM
 */

#include <stdio.h>

#include "display_settings.h"
#include "keyboard_settings.h"
#include "Text.h"

#define WHITE al_map_rgb(255, 255, 255)

static void draw_level(world_t* sim);
static void draw_menu(world_t* sim, ALLEGRO_COLOR background);
static void draw_hud(world_t* sim);
static void draw_lilys(world_t* sim);
static void draw_object(world_t* sim, int macro_type);
static void draw_frog(world_t* sim);
static void draw_sprite(ALLEGRO_BITMAP* image, float x, float y, float w, float h, float alpha, int flags);


void update_game(world_t* sim)
{
    if(sim->menu_status != GAME)
    {
        return;
    }
    if(sim->banner_ticks > 0)
    {
        sim->banner_ticks--;
        return;
    }
    move_objects(sim);
}

void draw_screen(world_t* sim)
{
    switch(sim->menu_status)
    {
        case GAME:
            draw_level(sim);
            break;

        case MAIN_MENU:
            draw_menu(sim, WHITE);
            break;

        case NICKNAME_MENU:
            draw_menu(sim, al_map_rgb(0, 255, 0));
            al_draw_text(sim->font, al_map_rgb(0, 255, 0), 4*CUADRADITO_SIZE, 9*CUADRADITO_SIZE, ALLEGRO_ALIGN_LEFT, sim->nickName);
            break;

        case HALL_OF_FAME_MENU:
            draw_menu(sim, WHITE);
            drawScores(sim);
            break;

        case CHOOSE_FROG_MENU:
            draw_menu(sim, al_map_rgb(0, 0, 255));
            break;

        case PAUSE_MENU:
            draw_level(sim);        //el juego queda visible detras del menu
            draw_menu(sim, al_map_rgba(0, 0, 0, 0));
            al_draw_text(sim->font2, WHITE, 6*CUADRADITO_SIZE, 12*CUADRADITO_SIZE, ALLEGRO_ALIGN_CENTER, "Already");
            al_draw_textf(sim->font2, WHITE, 6*CUADRADITO_SIZE, 13*CUADRADITO_SIZE, ALLEGRO_ALIGN_CENTER, "%s?", sim->nickName);
            break;
    }
}

//Dibuja la imagen del menu actual y el rectangulo de seleccion
static void draw_menu(world_t* sim, ALLEGRO_COLOR background)
{
    ALLEGRO_BITMAP* image = sim->menu_bitmaps[sim->menu_status];
    selection_t s = get_selection(sim);

    if(background.a > 0)
    {
        al_clear_to_color(background);
    }
    al_draw_scaled_bitmap(image, 0, 0, al_get_bitmap_width(image), al_get_bitmap_height(image),
                          0, 0, SIZE_W, SIZE_H, 0);
    al_draw_rectangle(s.x_start*CUADRADITO_SIZE, s.y_start*CUADRADITO_SIZE,
                      s.x_end*CUADRADITO_SIZE, s.y_end*CUADRADITO_SIZE, al_map_rgb(255, 255, 0), 4.0);
}

static void draw_level(world_t* sim)
{
    ALLEGRO_BITMAP* background = sim->menu_bitmaps[GAME];
    int j;

    al_draw_scaled_bitmap(background, 0, 0, al_get_bitmap_width(background), al_get_bitmap_height(background), 
                          0, 0, SIZE_W, SIZE_H, 0); 
    draw_lilys(sim);

    for(j = TORTU1; j <= TRONCO2; j++)
    {
        draw_object(sim, j);
    }

    draw_frog(sim);

	//Se dibujan los autos/camiones despues para dar la impresion que se pisa a la rana        
    for(j = CAR1; j <= TRUCK; j++)
    {
        draw_object(sim, j);
    }

    //Los objetos que asoman por arriba o abajo no tapan los datos
    draw_hud(sim);

    if(sim->banner_ticks > 0)
    {
        al_draw_filled_rectangle(0, 6*CUADRADITO_SIZE, SIZE_W, 9*CUADRADITO_SIZE, al_map_rgb(0, 255, 255)); 
        al_draw_textf(sim->font2, al_map_rgb(0, 0, 0), SIZE_W / 2, 7*CUADRADITO_SIZE, ALLEGRO_ALIGN_CENTER,
                      "Next level: %d", sim->nivel + 1);
    }
}

//Puntos, vidas, nivel y tiempo restante
static void draw_hud(world_t* sim)
{
    float left = (float)sim->time_left / TIME_LIMIT;
    float x = 4*CUADRADITO_SIZE, y = 15*CUADRADITO_SIZE;
    float w = 11.5*CUADRADITO_SIZE, margin = CUADRADITO_SIZE / 4.0;

    al_draw_textf(sim->font2, WHITE, 0, 0, ALLEGRO_ALIGN_LEFT, "Level: %d", sim->nivel + 1);
    al_draw_textf(sim->font2, WHITE, SIZE_W - margin, 0, ALLEGRO_ALIGN_RIGHT, "%d", sim->points);
    al_draw_textf(sim->font2, WHITE, 0, CUADRADITO_SIZE, ALLEGRO_ALIGN_LEFT, "Lives Left: %d", sim->lives);

    al_draw_text(sim->font2, WHITE, 0, y, ALLEGRO_ALIGN_LEFT, "Time");
    al_draw_filled_rectangle(x, y + margin, x + w * left, y + CUADRADITO_SIZE - margin,
                             left > 0.25 ? al_map_rgb(0, 200, 0) : al_map_rgb(220, 0, 0));
    al_draw_rectangle(x, y + margin, x + w, y + CUADRADITO_SIZE - margin, WHITE, 2.0);
}

static void draw_lilys(world_t* sim)
{
    int i;
    for(i = 0; i < CANT_LILYS; i++)
    {
        if(sim->lily[i]) 
        {
            draw_sprite(sim->img_lilyfrog, 2 + 2*i, ROW_LILY, 1, 1, 1, 0);
        }
        else if(sim->fly_lily == i)
        {
            draw_sprite(sim->img_fly, 2 + 2*i, ROW_LILY, 1, 1, 1, 0);
        }
    }
}

//Dibuja todas las copias de un objeto
static void draw_object(world_t* sim, int macro_type)
{
    object_t* obj = &sim->objetos[macro_type];
    int right = obj->speed > 0;
    int flags = right ? ALLEGRO_FLIP_HORIZONTAL : 0;
    int k;

    for(k = 0; k < obj->screen_rep; k++)
    {
        ALLEGRO_BITMAP* image = obj->image;
        float alpha = 1;

        if(macro_type == TORTU1 || macro_type == TORTU2)
        {
            int state = turtle_state(sim, macro_type, k);
            if(state == TURTLE_UNDER)
            {
                alpha = 0.15;
            }
            else if(state == TURTLE_WARNING)        //parpadea antes de hundirse
            {
                alpha = (sim->tick / 8) % 2 ? 0.8 : 0.4;
            }
        }
        else if(is_croc(sim, macro_type, k))
        {
            image = sim->img_croc;
        }
        draw_sprite(image, obj->x[k], obj->y, obj->cant_squares, 1, alpha, flags);
    }
}

static void draw_frog(world_t* sim)
{
    object_t* frog = &sim->objetos[FROG];
    float x = frog->x[0], y = frog->y, size = 1;

    if(sim->dying_ticks > 0)
    {
        ALLEGRO_BITMAP* image = sim->death_cause == DEATH_WATER ? sim->img_splash : sim->img_splat;
        float progress = 1 - (float)sim->dying_ticks / DEATH_TICKS;

        size = 0.7 + 0.6 * progress;        //crece y se desvanece
        draw_sprite(image, x + (1 - size)/2, y + (1 - size)/2, size, size, 1 - progress * progress, 0);
        return;
    }

    if(sim->hop_ticks > 0)      //salto: se desliza desde el casillero anterior y se agranda en el aire
    {
        float left = (float)sim->hop_ticks / HOP_TICKS;
        x -= sim->hop_dx * left;
        y -= sim->hop_dy * left;
        size = 1 + left * (1 - left);
        x -= (size - 1) / 2;
        y -= (size - 1) / 2;
    }

    int sideways = sim->facing == LOOK_LEFT || sim->facing == LOOK_RIGHT;
    int flags = sim->facing == LOOK_LEFT ? ALLEGRO_FLIP_HORIZONTAL :
                sim->facing == LOOK_DOWN ? ALLEGRO_FLIP_VERTICAL : 0;
    draw_sprite(sim->img_frogs[sim->frogChosen][sideways], x, y, size, size, 1, flags);
}

//Dibuja una imagen en la posicion y con el tamaño indicados en cuadraditos
static void draw_sprite(ALLEGRO_BITMAP* image, float x, float y, float w, float h, float alpha, int flags)
{
    al_draw_tinted_scaled_bitmap(image, al_map_rgba_f(alpha, alpha, alpha, alpha),
        0, 0, al_get_bitmap_width(image), al_get_bitmap_height(image), 
        x*CUADRADITO_SIZE, y*CUADRADITO_SIZE, w*CUADRADITO_SIZE, h*CUADRADITO_SIZE, flags);
}
