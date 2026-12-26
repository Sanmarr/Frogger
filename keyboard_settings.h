/* 
 * File:   keyboard_settings.h
 * Author: Ignacio Sammartino
 *
 * Created on March 25, 2023, 11:59 AM
 */

#ifndef KEYBOARD_SETTINGS_H
#define KEYBOARD_SETTINGS_H

    #include "sim.h" 

	/**********************************************************************************************
	*	void* keyboard(void* simPtrPtr):	
	*	Thread encargada de manejar inputs y eventos entre ellos, el teclado. 
	**********************************************************************************************/
    void* keyboard(void* simPtrPtr);

    
	/**********************************************************************************************
	*	Datos Globales extraidos de display.c. Tienen como funcion permitir saber en que posicion 
	* 	se encuentra el rectangulo de seleccion
	**********************************************************************************************/
    extern selection_t SELECT_RETURN_TO_GAME ;
    extern selection_t SELECT_PLAY;
    extern selection_t SELECT_EXIT;
    extern selection_t SELECT_LEADERBOARDS;
    extern selection_t SELECT_SETTINGS;
    extern selection_t SELECT_RETURN;
    extern selection_t SELECT_NICKNAME;
    extern selection_t SELECT_VOLUME;
    extern selection_t SELECT_FROG1;
    

#endif /* KEYBOARD_SETTINGS_H */

