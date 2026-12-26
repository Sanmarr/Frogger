#include <stdio.h>
#include <stddef.h>

#include "display_settings.h"
#include "sim.h"
#include "make.h"



void destruir_bitmaps(world_t* sim,int flag)         
{
    int i;
    for(i = 0; i <= OBJ_MAX ; i++)
    {
        al_destroy_bitmap(sim->objetos[i].image);
        printf("Se Destruyo el objetos[%d].image\n",i);
    }
    
    if(flag)
    {
        for(i = GAME; i <= (PAUSE_MENU) ; i++)
        {
            al_destroy_bitmap(sim->menu_bitmaps[i]);      
            printf("Se Destruyo el menu_bitmaps[%d].image\n",i);
        }
    }
    al_destroy_bitmap(sim->imagenLily); 
    printf("Se destruyo imagenLily\n");
}

int allegro_init(world_t *sim)
{
    if(!al_init())
    {
        printf("No pude iniciar Allegro.\n");
        return 1;
    }
    fprintf(stderr, "Inicializa al_init\n");
    
    if (!al_init_primitives_addon()) 
    {
        al_uninstall_system();
        fprintf(stderr, "failed to initialize primitives!\n");

        return 1;
    }
    fprintf(stderr, "Inicializa al_init_primitives_addon\n");
    
    if (!al_init_font_addon()) 
    {
        al_shutdown_primitives_addon();
        al_uninstall_system();
        fprintf(stderr, "failed to initialize Fonts!\n");

        return 1;
    }
    fprintf(stderr, "Inicializa al_init_font_addon\n");
    
    if (!al_init_ttf_addon()) 
    {
        fprintf(stderr, "failed to initialize Fonts ttf!\n");
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa al_init_ttf_addon\n");
    
    sim->font = al_load_ttf_font("fonts/arcade1.ttf", CUADRADITO_SIZE, 0);
    if (!sim->font) {
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        fprintf(stderr, "Could not load 'font'.\n");
        return 1;
    }
    fprintf(stderr, "Inicializa el font: ARCADE_I.ttf\n");
    
    sim->font2 = al_load_ttf_font("fonts/arcade2.ttf", CUADRADITO_SIZE, 0);
    if (!sim->font2) {
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        fprintf(stderr, "Could not load 'font2'.\n");
        return 1;
    }
    fprintf(stderr, "Inicializa el font: ARCADE_N.ttf\n");
    
    sim->font3 = al_load_ttf_font("fonts/arcade3.ttf", CUADRADITO_SIZE, 0);
    if (!sim->font) {
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        fprintf(stderr, "Could not load 'font3'.\n");
        return 1;
    }
    fprintf(stderr, "Inicializa el font: ARCADE_F.TTF\n");
    
    if(!al_install_mouse())
    {
        printf("No pude instalar el Mouse\n");
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa al_install_mouse\n");
    
    (sim->event_queue) = al_create_event_queue();
    if (!(sim->event_queue) )
    {
        printf("No pude crear la cola.\n");
        al_uninstall_mouse();
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa event_queue\n");
    
    if (!al_install_keyboard()) 
    {
        fprintf(stderr, "failed to initialize the keyboard!\n");
        al_destroy_event_queue(sim->event_queue);
        al_uninstall_mouse();
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa keyboard\n");
    
    (sim->timer) = al_create_timer(1.0 /FPS);
    if(! (sim->timer) )
    {
        printf("No pude crear el timer.\n");
        al_uninstall_keyboard();
        al_destroy_event_queue(sim->event_queue);
        al_uninstall_mouse();
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa timer\n");
    
    if(!al_init_image_addon())
    {
        printf("No pude hacer el addon.\n");
        al_destroy_timer(sim->timer);
        al_uninstall_keyboard();
        al_destroy_event_queue(sim->event_queue);
        al_uninstall_mouse();
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa image_addon\n");
    
    if(!al_install_audio() || !al_init_acodec_addon() || !al_reserve_samples(6) )
    {
        printf("No pude instalar la musica.\n");
        al_shutdown_image_addon();
        al_destroy_timer(sim->timer);
        al_uninstall_keyboard();
        al_destroy_event_queue(sim->event_queue);
        al_uninstall_mouse();
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa audio\n");
    
    (sim->display) = al_create_display(SIZE_W, SIZE_H);    
    if(!(sim->display))
    {
        printf("No pude crear el display.\n");
        al_uninstall_audio();
        al_shutdown_image_addon();
        al_destroy_timer(sim->timer);
        al_uninstall_keyboard();
        al_destroy_event_queue(sim->event_queue);
        al_uninstall_mouse();
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();
        al_uninstall_system();
        return 1;
    }
    fprintf(stderr, "Inicializa display\n");
    
    sim->points = 0;
    memset(sim->nickName, '\0', sizeof(sim->nickName));
    
    printf("Allegro se inicializo correctamente\n");
    return 0;
    
}

void destroy_allegro(world_t* sim)
{
    al_destroy_display(sim->display);
    printf("Se desinstalo allegro display\n");
    al_shutdown_image_addon();
    printf("Se desinstalo allegro image\n");
    al_destroy_timer(sim->timer);
    printf("Se desinstalo allegro timer\n");
    al_uninstall_keyboard();
    printf("Se desinstalo allegro keyboard\n");
    al_destroy_event_queue(sim->event_queue);
    printf("Se desinstalo allegro event queue\n");
    al_uninstall_mouse();
    printf("Se desinstalo allegro mouse\n");
    al_shutdown_font_addon();
    printf("Se desinstalo allegro fonts\n");
    al_shutdown_primitives_addon();
    printf("Se desinstalo allegro primitives\n");
    al_uninstall_audio();
    printf("Se desinstalo allegro audio\n");
    destruir_bitmaps(sim,1);
    printf("Se desinstalaron los bitmaps bitmaps 0\n");
    al_uninstall_system();
    printf("Se desinstalo allegro\n");
    
}

void resetBitmaps(world_t *sim)
{
    int i;
    for(i = 1; i < OBJ_MAX; i++)
    {
    
        if(load_image(sim, 0, i))
        {
            printf("Fallé reseteando el bitmap del objeto[ %d ] en el nivel\n", i);
        }
    
    }
}

