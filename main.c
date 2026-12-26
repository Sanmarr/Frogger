/* 
 * File:   main.c
 * Author: Ignacio Sammartino
 *
 * Created on March 25, 2023, 11:42 AM
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "sim.h"
#include "backEnd.h"

#ifdef RASPI
    #include <pthread.h>
    #include "dispRaspi.h"
    #include "joystck.h"
#else
    #include "sound.h"
    #include "make.h"
    #include "display_settings.h"
    #include "keyboard_settings.h"
#endif


#ifdef RASPI

int main(void)
{
    static world_t sim;     //static: arranca con todo en cero
    world_t* simPtr = &sim;
    pthread_t t1, t2;

    srand(time(NULL));
    sim.redraw = 3;
    sim.running = ON;
    sim.menu_status = MAIN_MENU;
    initialize_objects(&sim);

    pthread_create(&t2, NULL, &joystick, (void*)&simPtr);
    pthread_create(&t1, NULL, &display, (void*)&simPtr);
    pthread_join(t2, NULL);
    pthread_join(t1, NULL);
    return 0;
}

#else

/**********************************************************************************************
*	static void game_loop(world_t*):	
*	Espera eventos (sin gastar CPU) y los atiende de a uno: cada tick del timer avanza la 
*	simulacion un paso y cada tecla se procesa en keyboard.c. Se dibuja solo cuando no quedan
*	eventos pendientes, asi la velocidad del juego no depende de lo que tarde el dibujo.
**********************************************************************************************/
static void game_loop(world_t* sim)
{
    ALLEGRO_EVENT event;

    al_start_timer(sim->timer);
    while(sim->running)
    {
        al_wait_for_event(sim->event_queue, &event);
        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                update_game(sim);
                sim->redraw = ON;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
                handle_key(sim, event.keyboard.keycode);
                break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                sim->running = OFF;
                break;
        }

        if(sim->running && sim->redraw && al_is_event_queue_empty(sim->event_queue))
        {
            sim->redraw = OFF;
            draw_screen(sim);
            al_flip_display();
        }
    }
}

int main(void)
{
    static world_t sim;     //static: arranca con todo en cero

    srand(time(NULL));
    if(allegro_init(&sim) || load_images(&sim))
    {
        fprintf(stderr, "Fallé realizando las inicializaciones de Allegro.\n");
        destroy_allegro(&sim);
        return 1;
    }
    load_sound_effects(&sim, INICIAR);

    al_register_event_source(sim.event_queue, al_get_display_event_source(sim.display));
    al_register_event_source(sim.event_queue, al_get_timer_event_source(sim.timer));
    al_register_event_source(sim.event_queue, al_get_keyboard_event_source());

    sim.running = ON;
    sim.menu_status = MAIN_MENU;
    initialize_objects(&sim);

    game_loop(&sim);

    load_sound_effects(&sim, APAGAR);
    destroy_allegro(&sim);
    return 0;
}

#endif
