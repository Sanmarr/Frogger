/* 
 * File:   keyboard.c
 * Author: Ignacio Sammartino
 *
 * Created on March 25, 2023, 11:52 AM
 */

#include <string.h>

#include "keyboard_settings.h"
#include "sound.h"
#include "backEnd.h"
#include "winCond.h"
#include "Text.h"

//Opciones de cada menu, de arriba hacia abajo
enum MAIN_OPTIONS {OPT_PLAY = 0, OPT_LEADERBOARDS, OPT_EXIT, MAIN_OPTIONS_MAX};
enum NICK_OPTIONS {OPT_NICKNAME = 0, OPT_NICK_RETURN, NICK_OPTIONS_MAX};
enum PAUSE_OPTIONS {OPT_RESUME = 0, OPT_VOLUME, OPT_PAUSE_EXIT, PAUSE_OPTIONS_MAX};
#define OPT_FROG_RETURN CANT_FROGS      //antes estan las ranas: 0 a 2 a la izquierda, 3 a 5 a la derecha
#define FROG_ROWS 3

//Rectangulos de seleccion, en cuadraditos: x_start, y_start, x_end, y_end
static const selection_t MAIN_RECTS[] = {{4, 7, 8, 9}, {3, 11, 9, 12}, {5, 14, 7, 15}};
static const selection_t NICK_RECTS[] = {{3, 9, 9, 10}, {3, 14, 7, 15}};
static const selection_t PAUSE_RECTS[] = {{3, 7, 9, 8}, {4, 10, 8, 11}, {5, 14, 7, 15}};
static const selection_t FROG_RECTS[] = {{3, 8, 6, 9}, {3, 10, 6, 11}, {3, 12, 6, 13},
                                         {6.5, 8, 9.5, 9}, {6.5, 10, 9.5, 11}, {6.5, 12, 9.5, 13},
                                         {3, 14, 7, 15}};
static const selection_t RETURN_RECT = {3, 14, 7, 15};

static void game_key(world_t* sim, int key);
static void navigate(world_t* sim, int key);
static void select_option(world_t* sim);
static void write_nickname(world_t* sim, int key);
static void open_menu(world_t* sim, int menu);


void handle_key(world_t* sim, int key)
{
    if(key == ALLEGRO_KEY_ESCAPE)
    {
        sim->running = OFF;
    }
    else if(sim->menu_status == GAME)
    {
        game_key(sim, key);
    }
    else if(sim->menu_status == PAUSE_MENU && key == ALLEGRO_KEY_P)
    {
        sim->menu_status = GAME;
    }
    else if(key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER || key == ALLEGRO_KEY_SPACE)
    {
        play_sound(sim, MENU_SELECT_SOUND);
        select_option(sim);
    }
    else
    {
        play_sound(sim, MENU_SOUND);
        navigate(sim, key);
        if(sim->menu_status == NICKNAME_MENU)
        {
            write_nickname(sim, key);
        }
    }
}

selection_t get_selection(const world_t* sim)
{
    switch(sim->menu_status)
    {
        case MAIN_MENU:         return MAIN_RECTS[sim->menu_option];
        case NICKNAME_MENU:     return NICK_RECTS[sim->menu_option];
        case CHOOSE_FROG_MENU:  return FROG_RECTS[sim->menu_option];
        case PAUSE_MENU:        return PAUSE_RECTS[sim->menu_option];
        default:                return RETURN_RECT;
    }
}

static void game_key(world_t* sim, int key)
{
    int moved = 0;
    switch(key)
    {
        case ALLEGRO_KEY_P:     open_menu(sim, PAUSE_MENU);     break;
        case ALLEGRO_KEY_UP:    moved = move_frog(sim, 0, -1);  break;
        case ALLEGRO_KEY_DOWN:  moved = move_frog(sim, 0, 1);   break;
        case ALLEGRO_KEY_LEFT:  moved = move_frog(sim, -1, 0);  break;
        case ALLEGRO_KEY_RIGHT: moved = move_frog(sim, 1, 0);   break;
    }
    if(moved)
    {
        play_sound(sim, MOVEMENT_SOUND);
    }
}

//Mueve la seleccion con las flechas
static void navigate(world_t* sim, int key)
{
    int step = (key == ALLEGRO_KEY_DOWN) - (key == ALLEGRO_KEY_UP);
    int option = sim->menu_option;

    switch(sim->menu_status)
    {
        case MAIN_MENU:
            option = (option + step + MAIN_OPTIONS_MAX) % MAIN_OPTIONS_MAX;
            break;

        case NICKNAME_MENU:
            option = (option + step + NICK_OPTIONS_MAX) % NICK_OPTIONS_MAX;
            break;

        case PAUSE_MENU:
            option = (option + step + PAUSE_OPTIONS_MAX) % PAUSE_OPTIONS_MAX;
            break;

        case CHOOSE_FROG_MENU:
            if(option == OPT_FROG_RETURN)
            {
                if(step < 0)
                {
                    option = FROG_ROWS - 1;
                }
            }
            else if(key == ALLEGRO_KEY_LEFT && option >= FROG_ROWS)
            {
                option -= FROG_ROWS;
            }
            else if(key == ALLEGRO_KEY_RIGHT && option < FROG_ROWS)
            {
                option += FROG_ROWS;
            }
            else if(step > 0)
            {
                option = (option % FROG_ROWS == FROG_ROWS - 1) ? OPT_FROG_RETURN : option + 1;
            }
            else if(step < 0 && option % FROG_ROWS != 0)
            {
                option--;
            }
            break;
    }
    sim->menu_option = option;
}

//Ejecuta la opcion seleccionada
static void select_option(world_t* sim)
{
    switch(sim->menu_status)
    {
        case MAIN_MENU:
            if(sim->menu_option == OPT_PLAY)
            {
                open_menu(sim, NICKNAME_MENU);
            }
            else if(sim->menu_option == OPT_LEADERBOARDS)
            {
                loadScores();
                open_menu(sim, HALL_OF_FAME_MENU);
            }
            else
            {
                sim->running = OFF;
            }
            break;

        case NICKNAME_MENU:
            open_menu(sim, sim->menu_option == OPT_NICKNAME ? CHOOSE_FROG_MENU : MAIN_MENU);
            break;

        case HALL_OF_FAME_MENU:
            open_menu(sim, MAIN_MENU);
            break;

        case CHOOSE_FROG_MENU:
            if(sim->menu_option == OPT_FROG_RETURN)
            {
                open_menu(sim, NICKNAME_MENU);
            }
            else
            {
                sim->frogChosen = sim->menu_option;
                sim->menu_status = GAME;
            }
            break;

        case PAUSE_MENU:
            if(sim->menu_option == OPT_RESUME)
            {
                sim->menu_status = GAME;
            }
            else if(sim->menu_option == OPT_VOLUME)
            {
                pause_Music(sim);
            }
            else
            {
                gameOver(sim);      //guarda el puntaje y muestra el ranking
            }
            break;
    }
}

static void write_nickname(world_t* sim, int key)
{
    size_t len = strlen(sim->nickName);
    char letter = '\0';

    if(key == ALLEGRO_KEY_DELETE || key == ALLEGRO_KEY_BACKSPACE)
    {
        if(len > 0)
        {
            sim->nickName[len - 1] = '\0';
        }
        return;
    }
    if(key >= ALLEGRO_KEY_A && key <= ALLEGRO_KEY_Z)
    {
        letter = key - ALLEGRO_KEY_A + 'a';
    }
    else if(key >= ALLEGRO_KEY_0 && key <= ALLEGRO_KEY_9)
    {
        letter = key - ALLEGRO_KEY_0 + '0';
    }
    if(letter && len < NICK_LEN)
    {
        sim->nickName[len] = letter;
        sim->nickName[len + 1] = '\0';
    }
}

static void open_menu(world_t* sim, int menu)
{
    sim->menu_status = menu;
    sim->menu_option = 0;
}
