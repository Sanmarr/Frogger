/*
 * File:   Text.c
 * Ranking de puntajes (HallOfFame.txt).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Text.h"
#include "display_settings.h"

#define SCORES_FILE "HallOfFame.txt"
#define DEFAULT_NICK "anon"

static score_t top[TOP_SCORES];
static int cant_top = 0;

int writeNick(world_t* sim)
{
    FILE *file = fopen(SCORES_FILE, "a");
    if (file == NULL) 
    {
        fprintf(stderr, "No pude guardar el puntaje en %s\n", SCORES_FILE);
        return 1;
    }
    fprintf(file, "%s - %d\n", sim->nickName[0] ? sim->nickName : DEFAULT_NICK, sim->points);
    fclose(file);
    return 0;
}

//Interpreta una linea "nombre - puntos". El nombre puede faltar. Devuelve 0 si no es valida.
static int parse_line(const char* line, score_t* score)
{
    const char* dash = strrchr(line, '-');
    char name[NICK_LEN + 1] = "";

    if (dash == NULL || sscanf(dash + 1, "%d", &score->points) != 1)
    {
        return 0;
    }
    if (line + strspn(line, " ") < dash)
    {
        sscanf(line, "%4s", name);      //4 = NICK_LEN
    }
    strcpy(score->nickname, name[0] ? name : DEFAULT_NICK);
    return 1;
}

int loadScores(void)
{
    char line[100];
    score_t score;
    FILE *file = fopen(SCORES_FILE, "r");

    cant_top = 0;
    if (file == NULL)       //todavia no jugo nadie
    {
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL) 
    {
        if (!parse_line(line, &score))
        {
            continue;
        }
        //Se inserta en su lugar, corriendo a los de menos puntos
        int i = cant_top < TOP_SCORES ? cant_top++ : TOP_SCORES;
        while (i > 0 && top[i - 1].points < score.points)
        {
            if (i < TOP_SCORES)
            {
                top[i] = top[i - 1];
            }
            i--;
        }
        if (i < TOP_SCORES)
        {
            top[i] = score;
        }
    }
    fclose(file);
    return cant_top;
}

void drawScores(world_t* sim)
{
    float x = 3.25*CUADRADITO_SIZE;
    int i;
    for (i = 0; i < cant_top; i++)
    {
        al_draw_textf(sim->font2, al_map_rgb(255, 255, 255), x, (7.25 + i)*CUADRADITO_SIZE, ALLEGRO_ALIGN_LEFT,
                      "%s - %d", top[i].nickname, top[i].points);
    }
}
