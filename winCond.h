/* 
 * File:   winCond.h
 * Author: sanmar
 *
 * Created on April 29, 2023, 11:06 AM
 */

#ifndef WINCOND_H
#define WINCOND_H

    #define CANT_DE_VIDAS 3

    #include "sim.h" 

    //Devuelve la rana al punto de partida
    void rePositionFrog(world_t* sim);

    //Devuelve la rana al punto de partida y reinicia vidas y puntos
    void resetFrog(world_t* sim);

    //Resta una vida. En PC arranca la animacion de muerte (cause: enum DEATHS)
    void killFrog(world_t* sim, int cause);

    //Despues de una muerte: la rana vuelve a empezar o termina la partida
    void finishDeath(world_t* sim);

    //Termina la partida: guarda el puntaje y prepara una nueva
    void gameOver(world_t* sim);

#endif /* WINCOND_H */
