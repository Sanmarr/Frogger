#include <stdio.h>
#include <stdlib.h>

#include "display_settings.h"
#include "sim.h"
#include "make.h"

static int fail(const char* what)
{
    fprintf(stderr, "No pude inicializar: %s\n", what);
    return 1;
}

int allegro_init(world_t *sim)
{
    if(!al_init())                      return fail("Allegro");
    if(!al_init_primitives_addon())     return fail("primitives");
    if(!al_init_font_addon())           return fail("fonts");
    if(!al_init_ttf_addon())            return fail("fonts ttf");
    if(!al_init_image_addon())          return fail("image");
    if(!al_install_keyboard())          return fail("keyboard");

    //Sin audio se puede jugar igual
    if(!al_install_audio() || !al_init_acodec_addon() || !al_reserve_samples(6))
    {
        fprintf(stderr, "No hay audio disponible: se juega sin sonido.\n");
        al_uninstall_audio();
    }

    sim->font = al_load_ttf_font("fonts/arcade1.ttf", CUADRADITO_SIZE, 0);
    sim->font2 = al_load_ttf_font("fonts/arcade2.ttf", CUADRADITO_SIZE, 0);
    if(!sim->font || !sim->font2)       return fail("carpeta fonts (¿lo ejecutaste desde la carpeta del juego?)");

    sim->event_queue = al_create_event_queue();
    if(!sim->event_queue)               return fail("cola de eventos");

    sim->timer = al_create_timer(1.0 / FPS);
    if(!sim->timer)                     return fail("timer");

    sim->display = al_create_display(SIZE_W, SIZE_H);
    if(!sim->display)                   return fail("display");
    al_set_window_title(sim->display, "RaspiFroggy");

    return 0;
}

static ALLEGRO_BITMAP* load(const char* path, int* errors)
{
    ALLEGRO_BITMAP* image = al_load_bitmap(path);
    if(!image)
    {
        fprintf(stderr, "No pude cargar la imagen %s\n", path);
        (*errors)++;
    }
    return image;
}

int load_images(world_t* sim)
{
    char path[64];
    int i, errors = 0;

    sim->menu_bitmaps[GAME] =               load("images/niveles/nivel 0/10.png", &errors);
    sim->menu_bitmaps[MAIN_MENU] =          load("images/menus/1play.png", &errors);
    sim->menu_bitmaps[NICKNAME_MENU] =      load("images/menus/2nickname.png", &errors);
    sim->menu_bitmaps[HALL_OF_FAME_MENU] =  load("images/menus/3hall.png", &errors);
    sim->menu_bitmaps[CHOOSE_FROG_MENU] =   load("images/menus/4frog.png", &errors);
    sim->menu_bitmaps[PAUSE_MENU] =         load("images/menus/5pause.png", &errors);

    for(i = 0; i < CANT_FROGS; i++)
    {
        snprintf(path, sizeof(path), "images/frogs/frog%d.png", i);
        sim->img_frogs[i][0] = load(path, &errors);
        snprintf(path, sizeof(path), "images/frogs/frog%d%d.png", i, i);
        sim->img_frogs[i][1] = load(path, &errors);
    }
    for(i = 0; i < CANT_CARS; i++)
    {
        snprintf(path, sizeof(path), "images/cars/car%d.png", i);
        sim->img_cars[i] = load(path, &errors);
    }
    for(i = 0; i < CANT_BUSES; i++)
    {
        snprintf(path, sizeof(path), "images/buses/bus%d.png", i);
        sim->img_buses[i] = load(path, &errors);
    }

    sim->img_turtle =   load("images/turtles/turtle.png", &errors);
    sim->img_log =      load("images/troncos/size3/tronco3.png", &errors);
    sim->img_lilyfrog = load("images/lilyfrog.png", &errors);
    sim->img_croc =     load("images/croc.png", &errors);
    sim->img_fly =      load("images/fly.png", &errors);
    sim->img_splat =    load("images/effects/splat.png", &errors);
    sim->img_splash =   load("images/effects/splash.png", &errors);

    return errors != 0;
}

void assign_images(world_t* sim)
{
    int i;
    for(i = CAR1; i <= CAR4; i++)
    {
        sim->objetos[i].image = sim->img_cars[rand() % CANT_CARS];
    }
    sim->objetos[TRUCK].image = sim->img_buses[rand() % CANT_BUSES];
    sim->objetos[TORTU1].image = sim->objetos[TORTU2].image = sim->img_turtle;
    sim->objetos[TRONCO1].image = sim->objetos[TRONCO2].image = sim->img_log;
}

//al_destroy_bitmap acepta NULL, asi que sirve aunque la carga haya quedado a medias
static void destroy_images(world_t* sim)
{
    int i;
    for(i = GAME; i <= PAUSE_MENU; i++)
    {
        al_destroy_bitmap(sim->menu_bitmaps[i]);
    }
    for(i = 0; i < CANT_FROGS; i++)
    {
        al_destroy_bitmap(sim->img_frogs[i][0]);
        al_destroy_bitmap(sim->img_frogs[i][1]);
    }
    for(i = 0; i < CANT_CARS; i++)
    {
        al_destroy_bitmap(sim->img_cars[i]);
    }
    for(i = 0; i < CANT_BUSES; i++)
    {
        al_destroy_bitmap(sim->img_buses[i]);
    }
    al_destroy_bitmap(sim->img_turtle);
    al_destroy_bitmap(sim->img_log);
    al_destroy_bitmap(sim->img_lilyfrog);
    al_destroy_bitmap(sim->img_croc);
    al_destroy_bitmap(sim->img_fly);
    al_destroy_bitmap(sim->img_splat);
    al_destroy_bitmap(sim->img_splash);
}

void destroy_allegro(world_t* sim)
{
    if(!al_is_system_installed())
    {
        return;
    }
    destroy_images(sim);
    if(sim->font)           al_destroy_font(sim->font);
    if(sim->font2)          al_destroy_font(sim->font2);
    if(sim->timer)          al_destroy_timer(sim->timer);
    if(sim->event_queue)    al_destroy_event_queue(sim->event_queue);
    if(sim->display)        al_destroy_display(sim->display);
    al_uninstall_audio();
    al_uninstall_system();      //tambien apaga los addons y el teclado
}
