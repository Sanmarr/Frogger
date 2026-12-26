#ifndef OBJECT_H
#define OBJECT_H

#ifndef RASPI
    /*  Librerias de allegro  */
        #include <allegro5/allegro.h>
    #include <allegro5/allegro_image.h>
    #include <allegro5/allegro_primitives.h>
    #include <allegro5/allegro_color.h>
    #include <allegro5/allegro_audio.h>
    #include <allegro5/allegro_acodec.h>
    #include <allegro5/allegro_font.h> 
    #include <allegro5/allegro_ttf.h>
#endif

    #define MAX_REP 6           //cantidad maxima de copias de un mismo objeto

    typedef struct
    {
        float x[MAX_REP];       //coordenada x de cada copia del objeto en pantalla
        int y;                  //coordenada y
        float speed;            //velocidad (en cada vuelta, el objeto se movera "speed" veces a su derecha, acepta negaativos).
        int screen_rep;         //cantidad maxima de veces que se muestra en pantalla al mismo tiempo
        int cant_squares;       //variable que guarda el valor de la cantidad de cuadrados que ocupa en cada vehiculo
#ifndef RASPI
        ALLEGRO_BITMAP* image;
#endif        
    }object_t;
    
	//estructura para seleccionar opciones [cuadradito amarillo]
    typedef struct          
    {
        float x_start;      //donde comienza coordenada x (en cuadraditos)
        float y_start;      //donde comienza coordenada y
        float x_end;        //donde termina coordenada x
        float y_end;        //donde termina coordenada y
    } selection_t;

    enum ON_OFF {OFF = 0, ON = 1};
    enum MENUS {GAME = 15, MAIN_MENU, NICKNAME_MENU, HALL_OF_FAME_MENU, CHOOSE_FROG_MENU, PAUSE_MENU};
    
	//macros asociadas a los objetos
    #define OBJ_MAX 10      
	enum MYOBJECTS          
    {
        FROG = 0, CAR1, CAR2, CAR3, CAR4, TRUCK, TORTU1, TORTU2, TRONCO1, TRONCO2
    };
   



#endif 
