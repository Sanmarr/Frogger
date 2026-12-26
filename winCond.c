/*
 * File:   winCond.c
 * Vidas, muerte de la rana y fin de la partida.
 */

#include "winCond.h"
#include "backEnd.h"

#ifndef RASPI
    #include "Text.h"
    #include "sound.h"
#endif

void rePositionFrog(world_t* sim)
{ 
    sim->objetos[FROG].x[0] = 8;                
    sim->objetos[FROG].y = ROW_START;
    sim->objetos[FROG].speed = 0;
    sim->onBoard = 0;
    #ifndef RASPI
        sim->facing = LOOK_UP;
        sim->hop_ticks = 0;
        sim->time_left = TIME_LIMIT;
        sim->best_row = ROW_START;
    #endif
}

void resetFrog(world_t* sim)
{
    rePositionFrog(sim);
    sim->lives = CANT_DE_VIDAS;
    sim->points = 0;
}

void killFrog(world_t* sim, int cause)
{
    sim->lives--;
    #ifndef RASPI
        sim->death_cause = cause;
        sim->dying_ticks = DEATH_TICKS;     //finishDeath se llama al terminar la animacion
        sim->hop_ticks = 0;
        play_sound(sim, DEATH_SOUND);
    #else
        (void)cause;
        finishDeath(sim);
    #endif
}

void finishDeath(world_t* sim)
{
    if(sim->lives > 0)
    {
        rePositionFrog(sim);
        return;
    }
    #ifdef RASPI
        sim->redraw = 1;    //se arranca a reasignar
    #endif
    gameOver(sim);
    #ifdef RASPI
        sim->redraw = 0;    //se termino de reasignar
    #endif
}

void gameOver(world_t* sim)
{
    #ifndef RASPI
        writeNick(sim);
        loadScores();
        sim->menu_status = HALL_OF_FAME_MENU;
        sim->menu_option = 0;
    #else
        sim->menu_status = MAIN_MENU;
        sim->key_pressed = GAMEOVER; //indica q el jugador perdio
    #endif
    sim->nivel = 0;
    initialize_objects(sim);        //con nivel 0 tambien reinicia vidas y puntos
}
