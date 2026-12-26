/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   sound.h
 * Author: sanmar
 *
 * Created on March 25, 2023, 4:23 PM
 */

#ifndef SOUND_H
#define SOUND_H

    #include "sim.h"

    #define SOUND_MAX 5

    enum sound_list {DEATH_SOUND = 0, MOVEMENT_SOUND, MENU_SOUND, MENU_SELECT_SOUND, WIN_SOUND};
	enum sound {INICIAR = 0, APAGAR};

    void load_sound_effects(world_t* sim, int sound_flag);
    void play_sound(world_t* sim, int sound_key);
    void pause_Music(world_t* sim);
    

#endif /* SOUND_H */

