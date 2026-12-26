#ifndef DISPLAY_SETTINGS_H
#define DISPLAY_SETTINGS_H

    #include "sim.h"
    #define FPS 60

	// Size del display. Para mas precision usar multiplos de 16 (ej: 800, 960).
    #define SIZE_DISPLAY 960 
        #define SIZE_W SIZE_DISPLAY
        #define SIZE_H SIZE_DISPLAY

    #define CUADRADITO_SIZE (SIZE_DISPLAY / 16) 

	/**********************************************************************************************
	*	void* display(void* simPtrPtr):	
	*	Thread encargada de correr en loop el display del programa. El thread llama a 
	*	goToMenus que es donde se desarrolla el programa y determina si se sale del thread.
	**********************************************************************************************/
    void* display(void* );

	/**********************************************************************************************
	*	int goToMenus(world_t* ):	
	*	Thread encargada de evaluar en todo momento en que instancia del programa se encuentra el
	*	usuario. Estos siendo: GAME, MAIN_MENU, NICKNAME_MENU, HALL_OF_FAME_MENU, 
	*	CHOOSE_FROG_MENU, PAUSE_MENU. Devuelve un ON(1) si el programa debe seguir corriendo y
	*	un OFF(0) si el programa debe terminar 
	**********************************************************************************************/
    int goToMenus(world_t* );

	/**********************************************************************************************
	*	int load_image(world_t* sim, int , int ):	
	*	Funcion encargada de cargar imagenes a la estructura de simulacion(world_t sim). El 
	*	segundo parametro corresponde al numero de la rana, y el tercer parametro a que objeto es.
	*	De no ser FROG el objeto del tercer parametro, el segundo parametro no importa. De ser 
	*	FROG el el tercer parametro, el segundo parametro determina que rana se elige del 0 al 5
	**********************************************************************************************/
    int load_image(world_t* , int , int );

#endif
