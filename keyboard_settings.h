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
	*	void handle_key(world_t* sim, int key):	
	*	Procesa una tecla segun la pantalla en la que se encuentra el usuario.
	**********************************************************************************************/
    void handle_key(world_t* sim, int key);

	/**********************************************************************************************
	*	selection_t get_selection(const world_t* sim):	
	*	Devuelve el rectangulo (en cuadraditos) de la opcion seleccionada en el menu actual.
	**********************************************************************************************/
    selection_t get_selection(const world_t* sim);

#endif /* KEYBOARD_SETTINGS_H */
