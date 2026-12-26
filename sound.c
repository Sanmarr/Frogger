/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
#include <stdio.h>

#include "sim.h"
#include "sound.h"
#include "backEnd.h"


void load_sound_effects(world_t* sim, int sound_flag)    // [flag == 0] -> initialize sound effects and initialize music
{                                                        // [flag == 1] -> delete_ sound effects and delete music  
    int j;
    switch(sound_flag)
    {
        case 0: //caso de inicializar effectos de sonido + musica
          
            sim->sound_effects[DEATH_SOUND] =       al_load_sample("sounds/effects/death.wav");
            sim->sound_effects[MOVEMENT_SOUND] =    al_load_sample("sounds/effects/frog_movement.wav");
            sim->sound_effects[MENU_SOUND] =        al_load_sample("sounds/effects/menu.wav");
            sim->sound_effects[MENU_SELECT_SOUND] = al_load_sample("sounds/effects/menu_select.wav");
            sim->sound_effects[WIN_SOUND] =         al_load_sample("sounds/effects/win.wav");
            
            for(j = 0; j <SOUND_MAX; ++j)
            {
                if(sim->sound_effects[j] == NULL)
                    printf("Error al cargar efecto de sonido sound_effects[%d]\n",j);
            }
            
            sim->music = al_load_audio_stream("sounds/music2.opus", 2, 2048);
            
            if(sim->music == NULL)
            {
                printf("Error al cargar musica\n");
            }
            else
            {
                al_set_audio_stream_playmode(sim->music, ALLEGRO_PLAYMODE_LOOP);
                al_attach_audio_stream_to_mixer(sim->music, al_get_default_mixer());
            }
            printf("Se inicilizaron todos los sonidos correctamente\n");
            break;
        
        case 1: //caso de destruir efectos de sonido + musica

            for(int i = 0; i < SOUND_MAX; ++i)
            {
                al_destroy_sample(sim->sound_effects[i]);
            }
            al_set_audio_stream_playing(sim->music, 0);
            al_drain_audio_stream(sim->music);
            al_destroy_audio_stream(sim->music);
            printf("Se destruyo toda la musica correctamente\n");
            break;
    }
    
}

void play_sound(world_t* sim, int sound_key)
{
    al_play_sample( sim->sound_effects[sound_key],   // the sample to play
                   1.0,                         // gain ('volume')
                   0.0,                         // pan ('balance')
                   1.25,                         // speed
                   ALLEGRO_PLAYMODE_ONCE,       // play mode
                   NULL                         // sample id
                   );
}

void pause_Music(world_t* sim)
{ 
    int isPlaying = al_get_audio_stream_playing(sim->music);
    if (isPlaying) 
        al_set_audio_stream_playing(sim->music, 0);
    else 
        al_set_audio_stream_playing(sim->music, 1);
    
}
