/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   display.c
 * Author: sanmar
 *
 * Created on March 25, 2023, 11:52 AM
 */


#include <stdio.h>
#include <pthread.h>

#include "display_settings.h"
#include "keyboard_settings.h"
#include "sim.h"
#include "sound.h"
#include "make.h"
#include "backEnd.h"
#include "Text.h"
#include "winCond.h"

selection_t SELECT_RETURN_TO_GAME = {3*CUADRADITO_SIZE, 7*CUADRADITO_SIZE,9*CUADRADITO_SIZE,8*CUADRADITO_SIZE };
selection_t SELECT_PLAY =           {4*CUADRADITO_SIZE, 7*CUADRADITO_SIZE, 8*CUADRADITO_SIZE,9*CUADRADITO_SIZE };
selection_t SELECT_EXIT =           {5*CUADRADITO_SIZE, 14*CUADRADITO_SIZE, 7*CUADRADITO_SIZE, 15*CUADRADITO_SIZE };
selection_t SELECT_LEADERBOARDS =   {3*CUADRADITO_SIZE, 11*CUADRADITO_SIZE,9*CUADRADITO_SIZE,12*CUADRADITO_SIZE };
selection_t SELECT_SETTINGS =       {3*CUADRADITO_SIZE, 11*CUADRADITO_SIZE, 9*CUADRADITO_SIZE, 12*CUADRADITO_SIZE };
selection_t SELECT_RETURN =         {3*CUADRADITO_SIZE,14*CUADRADITO_SIZE, 7*CUADRADITO_SIZE,15*CUADRADITO_SIZE };
selection_t SELECT_NICKNAME =       {3*CUADRADITO_SIZE, 9*CUADRADITO_SIZE, 9*CUADRADITO_SIZE, 10*CUADRADITO_SIZE };
selection_t SELECT_VOLUME =         {4*CUADRADITO_SIZE, 10*CUADRADITO_SIZE,8*CUADRADITO_SIZE, 11*CUADRADITO_SIZE };
selection_t SELECT_FROG1 =          {3*CUADRADITO_SIZE, 8*CUADRADITO_SIZE, 6*CUADRADITO_SIZE, 9*CUADRADITO_SIZE};

/**********************************************************************************************
*	static int draw_level(world_t*):	
*	Funcion encargada de dibujar el juego una vez que comienza.
**********************************************************************************************/
static int draw_level(world_t* sim);

/**********************************************************************************************
*	static float dibujar_objeto(world_t*, int, int):	
*	Funcion encargada de dibujar cada objeto. Es llamada por drawlevel.
**********************************************************************************************/
static float dibujar_objeto(world_t* , int , int );

void* display(void* simPtrPtr)
{
    world_t** simPtr = (world_t**)simPtrPtr;
    world_t *sim = *simPtr;
    
    al_set_target_backbuffer(sim->display);     //este thread toma el contexto grafico
    load_sound_effects(sim, INICIAR);      
    initialize_objects(sim);
    
    selection_t SELECT_PLAY ={4*CUADRADITO_SIZE, 7*CUADRADITO_SIZE, 8*CUADRADITO_SIZE,9*CUADRADITO_SIZE,OFF  };
    sim->select_option = SELECT_PLAY;
    
    
    while(sim->running)
    {
		// Refresh rate determinado por FPS (display_setings.h). 
		// Alterna constantemente entre ON y OFF.
        if (sim->redraw)            
        {   
            sim->redraw = OFF;
      		// Funcion que encierra todas las pantallas posibles. 
			// Si se sale de esta con OFF, se termina el programa.
            if ( goToMenus(sim) == OFF )   
                sim->running = 0;        
        }
        
    }
    
    al_set_target_bitmap(NULL);     //lo suelta para que main pueda destruir el display
    printf("Fin de keyboard thread\n");
    pthread_exit(0);
}

int goToMenus(world_t* sim)
{   
    switch(sim->menu_status)
    {
        case(GAME):
        {
            draw_level(sim); 
            return ON;       
        }
                
        case(MAIN_MENU):
        {    
			//Se selecciona el display (cosa de allegro) y pinta blanco
            al_set_target_bitmap(al_get_backbuffer(sim->display));      
            al_clear_to_color(al_map_rgb(255, 255, 255));               
            
			//Se dibuja el menu principal
            al_draw_scaled_bitmap(sim->menu_bitmaps[MAIN_MENU],         
                0, 0, al_get_bitmap_width(sim->menu_bitmaps[MAIN_MENU]), al_get_bitmap_height(sim->menu_bitmaps[MAIN_MENU]), 
                0, 0, SIZE_DISPLAY, SIZE_DISPLAY, 
                0);
            
			// si se presiono la BARRA o ENTER (boton seleccion)
            if(sim->select_option.pressed == ON)  
            {
				//reset para que no se active el prox menu
                sim->select_option.pressed = OFF;  
                play_sound(sim, MENU_SELECT_SOUND);
                
				//Si se encuentra la seleccion en "PLAY"
                if(sim->select_option.y_start == SELECT_PLAY.y_start)    
                {
                    sim->menu_status = NICKNAME_MENU;
                    sim->select_option = SELECT_NICKNAME;
                    
                }
                else if(sim->select_option.y_start == SELECT_LEADERBOARDS.y_start)    
                {
                    sim->menu_status = HALL_OF_FAME_MENU;
                    sim->select_option = SELECT_RETURN;
                    
                }
                else
                {
					//La opcion "EXIT" fue seleccionada
                    return OFF;   
                }
            }
            else
            {
       			//Seleccion "actual". Al inicio es PLAY
                al_set_target_bitmap(al_get_backbuffer(sim->display));
                al_draw_rectangle(  (int)sim->select_option.x_start, (int)sim->select_option.y_start, 
                                    (int)sim->select_option.x_end , (int)sim->select_option.y_end, 
                                    al_color_name("yellow"), 4.0);  
                al_flip_display();
            }
            return ON;
        }
        
        case(NICKNAME_MENU):
        {    
			//Se selecciona el display (cosa de allegro) y pinta verde
            al_set_target_bitmap(al_get_backbuffer(sim->display));
            al_clear_to_color(al_map_rgb(0, 255, 0));                      
            
			//Se dibuja el menu de nickname
            al_draw_scaled_bitmap(sim->menu_bitmaps[NICKNAME_MENU],
            0, 0, al_get_bitmap_width(sim->menu_bitmaps[NICKNAME_MENU]), al_get_bitmap_height(sim->menu_bitmaps[NICKNAME_MENU]), 
            0, 0, SIZE_DISPLAY, SIZE_DISPLAY, 
            0); 
            
			// si se presiono la BARRA o ENTER (boton seleccion)
            if(sim->select_option.pressed == ON )  
            {
				//reset para que no se active el prox menu
                sim->select_option.pressed = OFF;  
                play_sound(sim, MENU_SELECT_SOUND);
                
                if(sim->select_option.y_start == SELECT_NICKNAME.y_start)
                {
                    sim->menu_status = CHOOSE_FROG_MENU;
                    sim->select_option = SELECT_FROG1;
                }
                else    
                {
					//Se selecciono "RETURN". Seleccion cambia a PLAY
					//Se vuelve al MENU PRINCIPAL
                    sim->select_option = SELECT_PLAY;
                    sim->menu_status = MAIN_MENU;   
                    
                }
            }
            
            else
            {
				//Seleccion actual y se esta escribiendo el nombre
                al_draw_rectangle(  sim->select_option.x_start, sim->select_option.y_start, 
                                    sim->select_option.x_end , sim->select_option.y_end, 
                                    al_color_name("yellow"), 4.0);
                al_draw_text(sim->font, al_map_rgb(0, 255, 0), 4*CUADRADITO_SIZE, 9*CUADRADITO_SIZE , ALLEGRO_ALIGN_LEFT, sim->nickName);
    
                al_flip_display();
            }
            return ON;
        }
        
        case(HALL_OF_FAME_MENU):
        {
			//Se selecciona el display (cosa de allegro) y pinta verde
            al_set_target_bitmap(al_get_backbuffer(sim->display));
            al_clear_to_color(al_map_rgb(255, 255, 255));
            
			//Se dibujan los leaderboards
            al_draw_scaled_bitmap(sim->menu_bitmaps[HALL_OF_FAME_MENU],
            0, 0, al_get_bitmap_width(sim->menu_bitmaps[HALL_OF_FAME_MENU]), al_get_bitmap_height(sim->menu_bitmaps[HALL_OF_FAME_MENU]), 
            0, 0, SIZE_DISPLAY, SIZE_DISPLAY, 
            0); 

			//Funcion que dibuja el top 6
			if(readNick(sim) == 1)
                printf("Error al abrir Hall Of Fame en display\n");        
            
			// si se presiono la BARRA o ENTER (boton seleccion)
            if(sim->select_option.pressed == ON)  
            {
				//reset para que no se active el prox menu
                sim->select_option.pressed = OFF;  
                play_sound(sim, MENU_SELECT_SOUND);
                
				// de "RETURN" al MENU PRINCIPAL
                sim->menu_status = MAIN_MENU;    
                sim-> select_option = SELECT_PLAY;        
            }
            else 
            {
				//Seleccion actual en RETURN.
                al_draw_rectangle(  sim->select_option.x_start , sim->select_option.y_start, 
                                    sim->select_option.x_end, sim->select_option.y_end, 
                                    al_color_name("yellow"), 4.0);  //
                al_flip_display();
            }
            
            return ON;
        }
        
        case(CHOOSE_FROG_MENU):
        {    
			//Se selecciona el display (cosa de allegro) y pinta azul
            al_set_target_bitmap(al_get_backbuffer(sim->display));
            al_clear_to_color(al_map_rgb(0, 0, 255));                    
            
			//Se dibuja el menu de ranas
            al_draw_scaled_bitmap(sim->menu_bitmaps[CHOOSE_FROG_MENU],
            0, 0, al_get_bitmap_width(sim->menu_bitmaps[CHOOSE_FROG_MENU]), al_get_bitmap_height(sim->menu_bitmaps[CHOOSE_FROG_MENU]), 
            0, 0, SIZE_DISPLAY, SIZE_DISPLAY, 
            0); 
            
            // si se presiono la BARRA o ENTER(boton seleccion)
            if(sim->select_option.pressed == ON)  
            {
				//reset para que no se active el prox menu
                sim->select_option.pressed = OFF;  
                play_sound(sim, MENU_SELECT_SOUND);
                
				//Si se encuentra la seleccion en "MENU"
                if(sim->select_option.y_start == SELECT_RETURN.y_start )   
                {
                    sim->menu_status = NICKNAME_MENU;
                    sim->select_option = SELECT_NICKNAME;
                    return ON;   
                }

                //Si se encuentra la seleccion en "FROG 1" o "FROG 4"
                else if(sim->select_option.y_start == (8*CUADRADITO_SIZE))    
                {
					// FROG 1
                    if(sim->select_option.x_start == (3*CUADRADITO_SIZE))    
                    {
                        sim->frogChosen = 0;
                        load_image(sim,0, FROG);
                        load_image(sim,0, FROG2);
                    }
					// FROG 4
                    else if(sim->select_option.x_start == (7*CUADRADITO_SIZE - CUADRADITO_SIZE/2))   
                    {
                        sim->frogChosen = 3;
                        load_image(sim,3, FROG);
                        load_image(sim,3, FROG2);
                    }
                }

                //Si se encuentra la seleccion en "FROG 2" o "FROG 5"
                else if(sim->select_option.y_start == (10*CUADRADITO_SIZE))    
                {
					// FROG 2
                    if(sim->select_option.x_start == (3*CUADRADITO_SIZE))    
                    {
                        printf("Se eligio el FROG 2\n");
                        sim->frogChosen = 1;
                        load_image(sim, 1, FROG);
                        load_image(sim,1, FROG2);
                    }
					// FROG 5
                    else if(sim->select_option.x_start == (7*CUADRADITO_SIZE - CUADRADITO_SIZE/2))   
                    {
                        printf("Se eligio el FROG 5\n");
                        sim->frogChosen = 4;
                        load_image(sim,4, FROG);
                        load_image(sim,4, FROG2);
                    }
                }
                
				//Si se encuentra la seleccion en "FROG 3" o "FROG 6"
                else if(sim->select_option.y_start == (12*CUADRADITO_SIZE))    
                {
					// FROG 3
                    if(sim->select_option.x_start == (3*CUADRADITO_SIZE))    
                    {
                        printf("Se eligio el FROG 3\n");
                        sim->frogChosen = 2;
                        load_image(sim,2, FROG);
                        load_image(sim,2, FROG2);
                    }
					// FROG 6
                    else if(sim->select_option.x_start == (7*CUADRADITO_SIZE - CUADRADITO_SIZE/2))   
                    {
                        printf("Se eligio el FROG 6\n");
                        sim->frogChosen = 5;
                        load_image(sim,5, FROG);
                        load_image(sim,5, FROG2);
                    }
                } 

        	//Una vez que se eligio una rana comienza el juego 
            sim->menu_status = GAME;      
            }
            
            else 
            {
				//Se dibuja el rectangulo de seleccion
                al_draw_rectangle(  sim->select_option.x_start , sim->select_option.y_start, 
                                    sim->select_option.x_end, sim->select_option.y_end, 
                                    al_color_name("yellow"), 4.0);  
                al_flip_display();
            }
            
            return ON;
        }
        
        case(PAUSE_MENU):
        {
			//Se selecciona el display (cosa de allegro) y dibuja el menu de pausa 
            al_set_target_bitmap(al_get_backbuffer(sim->display));   
            al_draw_scaled_bitmap(sim->menu_bitmaps[PAUSE_MENU],         
                0, 0, al_get_bitmap_width(sim->menu_bitmaps[PAUSE_MENU]), al_get_bitmap_height(sim->menu_bitmaps[PAUSE_MENU]), 
                0, 0, SIZE_DISPLAY, SIZE_DISPLAY, 
                0);
            
			al_draw_text(sim->font2, al_map_rgb(255, 255, 255), 6*CUADRADITO_SIZE, 12*CUADRADITO_SIZE , ALLEGRO_ALIGN_CENTER, "Already");
			al_draw_text(sim->font2, al_map_rgb(255, 255, 255), 6*CUADRADITO_SIZE, 13*CUADRADITO_SIZE , ALLEGRO_ALIGN_CENTER, sim->nickName);
			al_draw_text(sim->font2, al_map_rgb(255, 255, 255), 9*CUADRADITO_SIZE, 13*CUADRADITO_SIZE , ALLEGRO_ALIGN_CENTER, "?");
			
			// si se presiono la BARRA o ENTER (boton seleccion)
            if(sim->select_option.pressed == ON )  
            {
                //reset para que no se active el prox menu
                sim->select_option.pressed = OFF;  
                play_sound(sim, MENU_SELECT_SOUND);
                
				//Si se selecciona "RETURN TO GAME"
                if(sim->select_option.y_start == SELECT_RETURN_TO_GAME.y_start)    
                {
					//Vuelve al juego
                    sim->menu_status = GAME;    
                    
                }
				//Si se selecciona "VOLUME"
                else if(sim->select_option.y_start == SELECT_VOLUME.y_start)    
                {
					//Un/Mutes music
                    pause_Music(sim);
                }
				//Si se selecciona "EXIT"
                else
                {
                    sim->menu_status = MAIN_MENU;                 
                    sim->select_option = SELECT_PLAY;
                    gameOver(sim);
                    resetFrog(sim);
                }
            }
            else
            {
				//Se dibuja el rectangulo de seleccion
                al_draw_rectangle(  sim->select_option.x_start, sim->select_option.y_start, 
                                    sim->select_option.x_end , sim->select_option.y_end, 
                                    al_color_name("yellow"), 4.0);  //selection "actual". Al inicio es PLAY
                al_flip_display();
            }
            return ON;
        }
        
    }
	return ON;
}

int load_image(world_t* sim, int numFrog, int macro_type)
{
    int random;
    char image[120];
        
    if(macro_type == FROG)
    {
        sprintf(image, "images/frogs/frog%d.png", numFrog ); 

        sim->imagenLily = al_load_bitmap("images/lilyfrog.png"); 
        if(!(sim->imagenLily))
        {
                printf("No pude cargar la imagen del lilyfrog.\n");
                return -1;
        }
    }
    else if(macro_type == FROG2)
        sprintf(image, "images/frogs/frog%d%d.png", numFrog, numFrog);
    
    else if(macro_type >= CAR1 && macro_type <= CAR4)
    {
        random =(rand()%21);
        sprintf(image, "images/cars/car%d.png", random ); 
    }                                                
    else if (macro_type == TRUCK)
    {
        random =(rand()%10);
        sprintf(image, "images/buses/bus%d.png", random ); 
    }
    else if( macro_type == TORTU1 || macro_type == TORTU2)
        sprintf(image, "images/turtles/turtle.png" );

    else if ( macro_type == TRONCO1 || macro_type == TRONCO2 )
        sprintf(image, "images/troncos/size3/tronco3.png" );
        
    else if (macro_type == GAME)
        sprintf(image, "images/niveles/nivel %d/10.png", 0 );
    
    else if(macro_type == MAIN_MENU)
        sprintf(image, "images/menus/1play.png");
    
    else if(macro_type == NICKNAME_MENU)
        sprintf(image, "images/menus/2nickname.png");
    
    else if(macro_type == HALL_OF_FAME_MENU)
        sprintf(image, "images/menus/3hall.png");
    
    else if(macro_type == CHOOSE_FROG_MENU)
        sprintf(image, "images/menus/4frog.png");
    
    else if(macro_type == PAUSE_MENU)
        sprintf(image, "images/menus/5pause.png");
   
    if(macro_type >= FROG && macro_type <= FROG2)
    {
        sim->objetos[macro_type].image= al_load_bitmap(image);     
        if(!(sim->objetos[macro_type].image))
        {
            if(macro_type == FROG || macro_type == FROG)
            {
                printf("No pude cargar la imagen de la objetos[FROG] en el nivel %d.\n", numFrog);
                return -1;
            }
            printf("No pude cargar la imagen del objeto[%d] en el nivel\n", macro_type);
            return -1;
        }
    }
    
    if(macro_type >= GAME && macro_type <= PAUSE_MENU)
    {
        sim->menu_bitmaps[macro_type] = al_load_bitmap(image);
        if(!(sim->menu_bitmaps[macro_type]))
        {
            printf("No pude cargar la imagen del menu[%d] en el nivel\n", macro_type);
            return -1;
        }
    }
    
    printf("Bitmap macrotype: %d\n", macro_type);
    return 0;
}

static int draw_level(world_t* sim)
{
    char pointsText[50];
	//datos que guardan el estado de vida y nivel anterior
	//por default, Se empieza con 3 vidas y desde el nivel 0
    static int lastLevel = 0;
    static int lastLife = 3;
    if(lastLife != sim->lives && sim->lives != 3)
    {
        lastLife = sim->lives;
        play_sound(sim,DEATH_SOUND);
    }
	//Se evalua cambio de nivel
    if(lastLevel != sim->nivel && sim->nivel != 0) 
    {
        play_sound(sim,WIN_SOUND);
        lastLevel = sim->nivel;
        al_draw_filled_rectangle (0, 6*CUADRADITO_SIZE, 16*CUADRADITO_SIZE, 9*CUADRADITO_SIZE, al_map_rgb(0, 255, 255)); 
        sprintf(pointsText, "Next level: %d", (sim->nivel) + 1);
            al_draw_text(sim->font2, al_map_rgb(0, 0, 0), 7*CUADRADITO_SIZE ,7*CUADRADITO_SIZE , ALLEGRO_ALIGN_CENTER, pointsText);
        al_flip_display();
        al_rest(1.0);
    }
    
    al_set_target_bitmap(al_get_backbuffer(sim->display));   
        al_clear_to_color(al_map_rgb(255, 255, 255));        
    
    al_draw_scaled_bitmap( sim->menu_bitmaps[GAME],
        0, 0, al_get_bitmap_width( sim->menu_bitmaps[GAME] ), al_get_bitmap_height( sim->menu_bitmaps[GAME] ), 
        0, 0, al_get_display_width(sim->display), al_get_display_height(sim->display), 
        0); 
    
	//Se escribe en el borde superior los puntos, vidas restantes y nivel
    //al_draw_text(sim->font2, al_map_rgb(255, 255, 255), 0, 0 , ALLEGRO_ALIGN_LEFT, sim->nickName);
    sprintf(pointsText, "%d", (sim->points));
    al_draw_text(sim->font2, al_map_rgb(255, 255, 255), 12*CUADRADITO_SIZE, 0, ALLEGRO_ALIGN_LEFT, pointsText);

    sprintf(pointsText, "Lives Left: %d", (sim->lives));
    al_draw_text(sim->font2, al_map_rgb(255, 255, 255), 0 ,CUADRADITO_SIZE , ALLEGRO_ALIGN_LEFT, pointsText);
 
    sprintf(pointsText, "Level: %d", (sim->nivel) + 1);
    al_draw_text(sim->font2, al_map_rgb(255, 255, 255), 0 ,0 , ALLEGRO_ALIGN_LEFT, pointsText);
    
	//Se dibujan los objetos 
    int j;
    for(j = TORTU1; j <= TRONCO2; j++)
    {
        move_objects(sim);
                
        int k;	//dibuja el objeto screen_rep veces
        for(k = 0; k < ( sim->objetos[j].screen_rep ); k++)       
        {
			//j es el tipo de objeto, k es el numero de variacion de tal objeto
            dibujar_objeto(sim,j, k);        
        }
        
    }
	//Se dibuja a la rana.
    dibujar_objeto(sim,FROG,0);

	//Se dibujan los autos/camiones despues para dar la impresion que se pisa a la rana        
    for(j = CAR1; j <= TRUCK; j++)
    {
        move_objects(sim);
                
        int k;	//dibuja el objeto screen_rep veces
        for(k = 0; k < ( sim->objetos[j].screen_rep ); k++)       
        {
			//j es el tipo de objeto, k es el numero de variacion de tal objeto
            dibujar_objeto(sim,j, k);        
        }
        
    }
    
	//Se dibujan los lilypad
    int i;
    for(i = 0; i < 6; i++)
    {
        if(sim->lily[i]) 
        {
            al_draw_scaled_bitmap( sim->imagenLily ,    
            0, 0, al_get_bitmap_width(sim->imagenLily), al_get_bitmap_height(sim->imagenLily), 
            2*CUADRADITO_SIZE + (2*i)*CUADRADITO_SIZE, 3*CUADRADITO_SIZE, CUADRADITO_SIZE, CUADRADITO_SIZE, 
            0); 
        }
    }
    al_flip_display(); 
    
    return ON;
}

//devuelve la coordenada X en donde dibujo al objeto
static float dibujar_objeto(world_t* sim, int macro_type, int k) 
{
   	float coor_x = sim->objetos[macro_type].x[k] * CUADRADITO_SIZE;
   	int coor_y = sim->objetos[macro_type].y*CUADRADITO_SIZE;
	float sw,sh; 
	int dw, dh;
   
   	if( macro_type == FROG )   
    {
        sw = al_get_bitmap_width(sim->objetos[macro_type].image);
        sh = al_get_bitmap_height(sim->objetos[macro_type].image);
        dw = CUADRADITO_SIZE; 
        dh = CUADRADITO_SIZE;

        if(sim->key_pressed == ALLEGRO_KEY_RIGHT)
            al_draw_scaled_bitmap( sim->objetos[FROG2].image, 0, 0, sw, sh, coor_x, coor_y, dw, dh, 0);
        
        else if(sim->key_pressed == ALLEGRO_KEY_LEFT)
            al_draw_scaled_bitmap( sim->objetos[FROG2].image, 0, 0, sw, sh, coor_x, coor_y, dw, dh, 1);
        
        else if(sim->key_pressed == ALLEGRO_KEY_DOWN)
            al_draw_scaled_bitmap( sim->objetos[macro_type].image, 0, 0, sw, sh, coor_x, coor_y, dw, dh, 2 );
        
        else if(sim->key_pressed == ALLEGRO_KEY_UP)
            al_draw_scaled_bitmap( sim->objetos[macro_type].image, 0, 0, sw, sh, coor_x, coor_y, dw, dh, 0  );
       
        else
            al_draw_scaled_bitmap( sim->objetos[macro_type].image, 0, 0, sw, sh, coor_x, coor_y, dw, dh, 0  );
        
       
    }   
    
   	else if( ((macro_type >= CAR1) && (macro_type <= CAR4)) )     
    {
		//Se dibuja el objeto invertido
        if((sim->objetos[macro_type].speed) > 0)
            al_draw_scaled_rotated_bitmap( sim->objetos[macro_type].image,     
            16 ,  16 , coor_x, (sim->objetos[macro_type].y) *CUADRADITO_SIZE, 
			(CUADRADITO_SIZE / 16 + 0.7), (CUADRADITO_SIZE / 16 + 0.7), 3.14159265359, 0 );
        
		//Se dibuja el objeto 
		else
            al_draw_scaled_bitmap( sim->objetos[macro_type].image ,    
                0, 0, al_get_bitmap_width(sim->objetos[macro_type].image), al_get_bitmap_height(sim->objetos[macro_type].image), 
                coor_x, coor_y, CUADRADITO_SIZE, CUADRADITO_SIZE, 
                0);
    }
    
	else if( macro_type == TRUCK ) 
    {
		//Se dibuja el objeto invertido
       if((sim->objetos[macro_type].speed) > 0)
       {
           al_draw_scaled_bitmap( sim->objetos[macro_type].image ,
                0, 0, al_get_bitmap_width(sim->objetos[macro_type].image), al_get_bitmap_height(sim->objetos[macro_type].image), 
                coor_x, coor_y, 2*CUADRADITO_SIZE, CUADRADITO_SIZE, 
                ALLEGRO_FLIP_HORIZONTAL);
       }
		//Se dibuja el objeto invertido
       	else
            	al_draw_scaled_bitmap( sim->objetos[macro_type].image ,    
                0, 0, al_get_bitmap_width(sim->objetos[macro_type].image), al_get_bitmap_height(sim->objetos[macro_type].image), 
                coor_x, coor_y, 2*CUADRADITO_SIZE, CUADRADITO_SIZE, 
                0); 
    }
    
    else   
    {
       if( (macro_type == TORTU1) || (macro_type == TORTU2) )
       {
			//Se dibuja el objeto invertido
           	if((sim->objetos[macro_type]. speed) > 0)
            {
				
                al_draw_scaled_bitmap( sim->objetos[macro_type].image ,    
                    0, 0, al_get_bitmap_width(sim->objetos[macro_type].image), al_get_bitmap_height(sim->objetos[macro_type].image), 
                    coor_x, coor_y, 3*CUADRADITO_SIZE, CUADRADITO_SIZE, 
                    ALLEGRO_FLIP_HORIZONTAL);
            }
			//Se dibuja el objeto 
            else
                al_draw_scaled_bitmap( sim->objetos[macro_type].image ,    
                    0, 0, al_get_bitmap_width(sim->objetos[macro_type].image), al_get_bitmap_height(sim->objetos[macro_type].image), 
                    coor_x, coor_y, 3*CUADRADITO_SIZE, CUADRADITO_SIZE, 
                    0);
       }
       
		//Se trata de un tronco
       	else
       	{
        	al_draw_scaled_bitmap( sim->objetos[macro_type].image ,    
                0, 0, al_get_bitmap_width(sim->objetos[macro_type].image) , al_get_bitmap_height(sim->objetos[macro_type].image), 
                coor_x, coor_y, 3*CUADRADITO_SIZE, CUADRADITO_SIZE, 
                0); 
       }
    }
    return coor_x;
}

