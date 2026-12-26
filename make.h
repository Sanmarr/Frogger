#ifndef MAKE_H
#define MAKE_H

    #include "sim.h"

	/**********************************************************************************************
	*	int allegro_init(world_t* sim):	
	*	Inicializa las librerias de allegro. De no ser posible, devuelve un 1. Si no hay un 
	*	dispositivo de audio, el juego funciona sin sonido.
	**********************************************************************************************/
    int allegro_init(world_t* sim);

	/**********************************************************************************************
	*	int load_images(world_t* sim):	
	*	Carga todas las imagenes del juego. Se llama una sola vez. Devuelve 1 si falta alguna.
	**********************************************************************************************/
    int load_images(world_t* sim);

	/**********************************************************************************************
	*	void assign_images(world_t* sim):	
	*	Asigna a cada objeto una de las imagenes ya cargadas (autos y camiones, al azar).
	**********************************************************************************************/
    void assign_images(world_t* sim);
    
	/**********************************************************************************************
	*	void destroy_allegro(world_t* sim):	
	*	Libera todo lo reservado por allegro_init y load_images, aunque hayan fallado a la mitad.
	**********************************************************************************************/
    void destroy_allegro(world_t* sim);

#endif
