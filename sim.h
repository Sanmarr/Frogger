/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   sim.h
 * Author: sanmar
 *
 * Created on March 25, 2023, 4:46 PM
 */

#ifndef SIM_H
#define SIM_H

    #include "object.h"

    #define CANT_LILYS 6
    #define NICK_LEN 4
    #define CANT_FROGS 6
    #define CANT_CARS 21
    #define CANT_BUSES 10

    enum DIRECTIONS {LOOK_UP = 0, LOOK_DOWN, LOOK_LEFT, LOOK_RIGHT};
    enum DEATHS {DEATH_CAR = 0, DEATH_WATER, DEATH_CROC, DEATH_BANK, DEATH_TIME};

    typedef struct
    {
        short int running;
        short int redraw;
        int key_pressed;
        int menu_status;
        
        int onBoard;   //applies to frog only
       
        int nivel;
        short int lives;
        int points;
        int lily[CANT_LILYS];
        
#ifndef RASPI
        /* estado del juego (solo PC) */
        int frogChosen;         //rana elegida (0 a 5)
        int facing;             //hacia donde mira la rana (enum DIRECTIONS)
        unsigned int tick;      //pasos de simulacion transcurridos
        int time_left;          //pasos que quedan para llegar a un nenufar
        int best_row;           //fila mas avanzada de la rana actual
        int dying_ticks;        //pasos que faltan de la animacion de muerte (0 = viva)
        int death_cause;        //enum DEATHS
        int hop_ticks;          //pasos que faltan del salto (solo visual)
        int hop_dx, hop_dy;     //direccion del salto en curso
        int banner_ticks;       //pasos que faltan del cartel "Next level"
        int fly_lily;           //nenufar donde esta la mosca (-1 = no hay)
        int fly_ticks;          //pasos hasta que la mosca aparezca o se vaya
        int menu_option;        //opcion seleccionada en el menu actual
        char nickName[NICK_LEN + 1];

        /* allegro stuff */
        ALLEGRO_DISPLAY *display;
        ALLEGRO_TIMER *timer;
        ALLEGRO_EVENT_QUEUE* event_queue;
        ALLEGRO_SAMPLE* sound_effects[5];
        ALLEGRO_AUDIO_STREAM* music;
        ALLEGRO_FONT* font;
        ALLEGRO_FONT* font2; 

        /* imagenes: se cargan una sola vez al iniciar (ver load_images) */
        ALLEGRO_BITMAP* menu_bitmaps[PAUSE_MENU + 1];
        ALLEGRO_BITMAP* img_frogs[CANT_FROGS][2];   //[rana][0: vertical, 1: de costado]
        ALLEGRO_BITMAP* img_cars[CANT_CARS];
        ALLEGRO_BITMAP* img_buses[CANT_BUSES];
        ALLEGRO_BITMAP* img_turtle;
        ALLEGRO_BITMAP* img_log;
        ALLEGRO_BITMAP* img_lilyfrog;
        ALLEGRO_BITMAP* img_croc;
        ALLEGRO_BITMAP* img_fly;
        ALLEGRO_BITMAP* img_splat;
        ALLEGRO_BITMAP* img_splash;
#endif     

    object_t objetos[OBJ_MAX];

    }world_t;

#endif /* SIM_H */

