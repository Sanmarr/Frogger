/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   Text.h
 * Author: sanmar
 *
 * Created on April 28, 2023, 9:20 PM
 */

#ifndef TEXT_H
#define TEXT_H

    #include "sim.h"

	typedef struct 
	{
    char nickname[50];
    int points;
	} score_t;

	/**********************************************************************************************
	*	int writeNick(world_t* sim):	
	*	Funcion encargada de escribir el nombre del usuario
	**********************************************************************************************/
    int writeNick(world_t*);
    
	/**********************************************************************************************
	*	int writeNick(world_t* sim):	
	*	Funcion encargada de leer el el archivo HallOfFame.txt y mostrar en pantalla de mayor a
	*	menor los puntajes.
	**********************************************************************************************/
    int readNick(world_t*);

	/**********************************************************************************************
	*	int compareScores(const void* a, const void* b):	
	*	Funcion hecha para el quicksort donde comparar puntajes y ordena de mayor a menor. Es 
	*	llamada por readNick
	**********************************************************************************************/
	int compareScores(const void* a, const void* b);

#endif /* TEXT_H */

