#ifndef DISPLAY_SETTINGS_H
#define DISPLAY_SETTINGS_H

    #include "sim.h"
    #include "backEnd.h"

    #define FPS TICKS_PER_SEC

	// Size del display. Para mas precision usar multiplos de 16 (ej: 800, 960).
    #ifndef SIZE_DISPLAY
        #define SIZE_DISPLAY 960 
    #endif
    #define SIZE_W SIZE_DISPLAY
    #define SIZE_H SIZE_DISPLAY

    #define CUADRADITO_SIZE (SIZE_DISPLAY / 16) 

	/**********************************************************************************************
	*	void update_game(world_t* ):	
	*	Avanza el juego un paso (se llama TICKS_PER_SEC veces por segundo). En los menus no hace 
	*	nada, y mientras se ve el cartel de nuevo nivel el juego queda detenido.
	**********************************************************************************************/
    void update_game(world_t* );

	/**********************************************************************************************
	*	void draw_screen(world_t* ):	
	*	Dibuja la pantalla actual, segun menu_status. No modifica el estado del juego.
	**********************************************************************************************/
    void draw_screen(world_t* );

#endif
