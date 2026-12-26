/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
#include "stdlib.h"
#include "stdio.h"

#include "Text.h"
#include "display_settings.h"


/**********************************************************************************************
*	static void sortHallOfFame(void):	
*	Funcion encargada de leer el el archivo HallOfFame.txt y ordenarlo de menor a mayor.
*	Tiene un limite de 300 entradas
**********************************************************************************************/
static void sortHallOfFame(void);


int writeNick(world_t* sim)
{
    FILE *file = fopen("HallOfFame.txt", "a");
    
    if (file == NULL) 
    {
        return 1;
    }
    
    sim->nickName[4] = '\0';
    fprintf(file, "%s - %d\n", sim->nickName, sim->points);
    fclose(file);
    return 0;
}

int compareScores(const void* a, const void* b) 
{
    const score_t* scoreA = (const score_t*)a;
    const score_t* scoreB = (const score_t*)b;
    return scoreB->points - scoreA->points;
}

static void sortHallOfFame(void)
{
    FILE* file = fopen("HallOfFame.txt", "r");
    if (file == NULL)
 	{
        printf("Error opening file.\n");
        return;
    }

	//no creo que se juege mas de 300 veces
    int maxScores = 300; 
    score_t* scores = (score_t*)malloc(maxScores * sizeof(score_t));
    int numScores = 0;

    char nickname[5];
    int points;
    while (fscanf(file, "%s - %d", nickname, &points) == 2) {
        if (numScores == maxScores) {
            maxScores *= 2; 
            scores = (score_t*)realloc(scores, maxScores * sizeof(score_t));
        }
        strcpy(scores[numScores].nickname, nickname);
        scores[numScores].points = points;
        numScores++;
    }

    fclose(file);

	//Ordena de mayor a menor la lista
    qsort(scores, numScores, sizeof(score_t), compareScores);

    file = fopen("HallOfFame.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        free(scores);
        return;
    }

    for (int i = 0; i < numScores; i++) {
        fprintf(file, "%s - %d\n", scores[i].nickname, scores[i].points);
    }

    fclose(file);
    free(scores);
}

int readNick(world_t* sim)
{
	sortHallOfFame();
    FILE *file = fopen("HallOfFame.txt", "r");
    if (file == NULL) 
    {
        return 1;
    }

    char fullText[100];
    score_t scores[6]; 

    int i = 0;
    while (fgets(fullText, sizeof(fullText), file) != NULL && i < 6) 
    {
        sscanf(fullText, "%[^-] - %d", scores[i].nickname, &scores[i].points);
        i++;
    }

    int xCoord =  3*CUADRADITO_SIZE + CUADRADITO_SIZE/4;
    int yCoord =  7*CUADRADITO_SIZE + CUADRADITO_SIZE/4;

    for (int j = 0; j < i; j++) {
        sprintf(fullText, "%s - %d", scores[j].nickname, scores[j].points);
        al_draw_text(sim->font2, al_map_rgb(255, 255, 255), xCoord, yCoord, ALLEGRO_ALIGN_LEFT, fullText);
        yCoord += CUADRADITO_SIZE;
    }
    
    fclose(file);
    return 0;
}


