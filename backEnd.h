/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   backEnd.h
 * Author: sanmar
 *
 * Created on April 29, 2023, 3:42 PM
 */

#ifndef BACKEND_H
#define BACKEND_H

    #include "sim.h"

    #define MIN_SEP_CAR 2       //separacion minima que deben tener los coches entre si
    #define MIN_SEP_TRUCK 3     //separacion minima que deben tener los camiones entre si
    #define MIN_SEP_BOAT 5      //separacion minima que deben tener los botes entre si

	/********************************************************************************************
 	* Liberación de memoria dinámica solicitada, para las coordeanadas en x
	* flag: indica si se desea liberar la memoria de la rana o no (se termina el juego o no)
	********************************************************************************************/
    void free_memory(world_t *sim, int flag);

	/***********************************************************************************************************************************
	*  initialize_objects: otorga valores iniciales a los objetos(coordenadas, velocidades, cantidad de apariciones en pantalla, etc.).
	*  Realiza una asignación de dificultad moderada en el nivel inicial, pero con coordenadas generadas de manera aleatoria.
	*  En niveles avanzados se realiza una asignación aleatoria de mayores parámetros, se incrementa la velocidad gradualmente, se
	*  aumenta/disminuye cantidad de apariciones en pantalla, separaciones y otros valores. Inicializa otros parametros importantes como
	*  los lilypads, puntos, vidas. 
	*  ## ALLEGRO ## en allegro se suma la inicialización con imagenes aleatorias  para cada objeto en cada nivel, ¡incluyendo el inicial!
	*  
	*  NOTA: para decidir aleatoriamente la cantidad de repeticiones de un objeto en pantalla, se solicita memoria dinámica, esta debe
	*  ser liberada al terminar el programa. Ver free_memory();
	*
	*  Parametros:
	*  world_t* sim: puntero a un tipo world_t donde se halla toda la información necesaria.
	*
	*	  Return value: void.
	*********************************************************************************************************************/
    void initialize_objects(world_t* sim);

	/***************************************************************************************************************************
	*  Mover objetos: función encargada de realizar la modificación de coordenadas x e y de los objetos para simular movimiento.
	*  Analiza si el jugador pasa de nivel, y se encarga de reposicionar a las ranas o terminar el juego en caso de muerte
	*
	*  Nota: realiza un llamado a collide en el medio para evaluar si hay colisiones y asi decidir si muere o la colisión es con
	*  un bote y por lo tanto sigue viva.
	*
	*  Parametros:
	*  world_t* sim: puntero a un tipo world_t donde se halla toda la información necesaria.
	*
	*  Return value: void.
	*********************************************************************************************************************/
    void move_objects(world_t* sim);

	/*******************************************************************************************************************
	*  Evaluación de separación: elimina superposición de vehiculos visuales. Si ve que en la asignación aleatoria de posiciones
	*  dos vehículos/botes se quedan sueprpuestos, realiza una asignación arbitraria con separación homogenea entre vehículos
	*  Parametros:
	*  world_t* sim: puntero a un tipo world_t donde se halla toda la información necesaria.
	*  macro_type: número que contiene el indice del objeto en el arreglo de objetos posicionado en sim. 
	*  Este número posee una macro asociada
	*
	*  Return value: void.
	*********************************************************************************************************************/
    void evaluate_sep(world_t* sim, int macro_type);

	/*******************************************************************************************************************
	*  Collide: Evalúa si hay colisión entre el jugador y algun objeto. Cuenta cantidad de choques que hay ( 1 o 0)
	*  
	*  Parametros:
	*  world_t* sim: puntero a un tipo world_t donde se halla toda la información necesaria.
	*
	*  Return value: cantidad de choques por renglón (1 o 0).
	*********************************************************************************************************************/
    int collide(world_t* sim);

	/*******************************************************************************************************************
	*  REDONDEO CONDICIONAL: Redondea el número al entero superior ó inferior, sí y solo sí este se encuentra entre:
	*  
	*  # ( min{0,5 ; parte_entera(n)}, máx{0,5 ; parte_entera(n)} ) si speed < 0.     
	*  # ( min{0,5 ; parte_entera(n + 1)}, máx{0,5 ; parte_entera(n + 1)} ) si speed > 0.
	*  # CUALQUIER OTRO CASO: devuelve el número sin redondear.
	*
	*  Resulta práctico cuando tenes un objeto cuya cordenada se encuentra en el medio de dos celdas y querés asociar
	*  su posición hacia una sola celda. 
	*  El condicional es porque dependiendo la velocidad, querrás que el redondeo sea hacia la izquierda o derecha 
	*  (siendo coherente con el movimiento).
	*
	*  Parametros:
	*  n: número a redondear
	*  speed: variable cuyo signo indica si redondear al entero proximo mayor o menor (en nuestros fines es la velocidad)
	*
	*  Return value: el número (redondeado o no).
	*********************************************************************************************************************/
    float round_if(float n, float speed);

	
    void resetPositions(world_t* sim);



#endif /* BACKEND_H */

