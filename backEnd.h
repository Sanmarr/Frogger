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

    #define MIN_SEP_CAR 2       //espacio libre minimo entre coches
    #define MIN_SEP_TRUCK 2     //espacio libre minimo entre camiones
    #define MIN_SEP_BOAT 1      //espacio libre minimo entre botes

    #define ROW_LILY 3          //fila de los nenufares
    #define ROW_START 14        //fila de salida

    #define TICKS_PER_SEC 60    //pasos de simulacion por segundo (PC)
    #define TIME_LIMIT (40 * TICKS_PER_SEC)     //tiempo para llevar cada rana a un nenufar
    #define DEATH_TICKS 50      //duracion de la animacion de muerte
    #define HOP_TICKS 8         //duracion del salto
    #define BANNER_TICKS 90     //duracion del cartel de nuevo nivel

    #define POINTS_LILY 20
    #define POINTS_FLY 50
    #define POINTS_LEVEL 100

    enum TURTLE_STATE {TURTLE_UP = 0, TURTLE_WARNING, TURTLE_UNDER};

	/***********************************************************************************************************************************
	*  initialize_objects: otorga valores iniciales a los objetos(coordenadas, velocidades, cantidad de apariciones en pantalla, etc.).
	*  Realiza una asignación de dificultad moderada en el nivel inicial, pero con coordenadas generadas de manera aleatoria.
	*  En niveles avanzados se realiza una asignación aleatoria de mayores parámetros, se incrementa la velocidad gradualmente, se
	*  aumenta/disminuye cantidad de apariciones en pantalla, separaciones y otros valores. Inicializa otros parametros importantes como
	*  los lilypads, puntos, vidas. 
	*  ## ALLEGRO ## en allegro se suma la inicialización con imagenes aleatorias  para cada objeto en cada nivel, ¡incluyendo el inicial!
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

	
#ifndef RASPI
	/*******************************************************************************************************************
	*  move_frog: mueve la rana un casillero, si es posible. Suma un punto por cada fila nueva alcanzada.
	*  Return value: 1 si se movió, 0 si no.
	*********************************************************************************************************************/
    int move_frog(world_t* sim, int dx, int dy);

	/*******************************************************************************************************************
	*  turtle_state: indica si el grupo k de tortugas está a flote, por hundirse o hundido (enum TURTLE_STATE).
	*********************************************************************************************************************/
    int turtle_state(const world_t* sim, int macro_type, int k);

	/*******************************************************************************************************************
	*  is_croc: indica si el tronco k es en realidad un cocodrilo (a partir del segundo nivel).
	*********************************************************************************************************************/
    int is_croc(const world_t* sim, int macro_type, int k);
#endif



#endif /* BACKEND_H */

