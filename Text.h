/* 
 * File:   Text.h
 * Author: sanmar
 *
 * Created on April 28, 2023, 9:20 PM
 */

#ifndef TEXT_H
#define TEXT_H

    #include "sim.h"

    #define TOP_SCORES 6

	typedef struct 
	{
        char nickname[NICK_LEN + 1];
        int points;
	} score_t;

	/**********************************************************************************************
	*	int writeNick(world_t* sim):	
	*	Agrega el nombre y los puntos del usuario a HallOfFame.txt ("anon" si no puso nombre).
	*	Devuelve 1 si no se pudo escribir.
	**********************************************************************************************/
    int writeNick(world_t*);
    
	/**********************************************************************************************
	*	int loadScores(void):	
	*	Lee HallOfFame.txt y deja en memoria los mejores puntajes, de mayor a menor. No modifica
	*	el archivo. Devuelve cuantos hay.
	**********************************************************************************************/
    int loadScores(void);

	/**********************************************************************************************
	*	void drawScores(world_t* sim):	
	*	Dibuja los puntajes leidos por loadScores.
	**********************************************************************************************/
    void drawScores(world_t*);

#endif /* TEXT_H */
