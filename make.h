#ifndef MAKE_H
#define MAKE_H

    #include "sim.h"

	/**********************************************************************************************
	*	int allegro_init(world_t* sim):	
	*	Funcion encargada de inicializar todas las librerias de allegro. De no ser posible, 
	*	devuelve un 1 
	**********************************************************************************************/
    int allegro_init(world_t* sim);
    
	/**********************************************************************************************
	*	void destroy_allegro(world_t* sim):	
	*	Funcion encargada de liberar los recursos por allegro inicializados en allegro_init
	**********************************************************************************************/
    void destroy_allegro(world_t* sim);

	/**********************************************************************************************
	*	void destruir_bitmaps(world_t* sim, int flag):	
	*	Funcion encargada de liberar los recursos por allegro en los bitmaps de cada objeto
	**********************************************************************************************/    
    void destruir_bitmaps(world_t* sim, int flag);  
    
	/**********************************************************************************************
	*	void destruir_bitmaps(world_t* sim, int flag):	
	*	Funcion encargada de asignar un nuevo bitmap a los objetos del juego
	**********************************************************************************************/ 
    void resetBitmaps(world_t *sim);
    

#endif
