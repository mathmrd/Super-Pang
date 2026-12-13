#ifndef JEU_H
#define JEU_H

#include <allegro.h>
#include <SDL2/SDL_mixer.h>
#include "main.h"
#include "boss.h"

typedef struct {
    float x;
    float y;
    float dy;
    int active;
} Munition;

typedef struct {
    float x;
    float y;
    float dx;
    float dy;
    int tx;
    int ty;
    int etat;
    int active;
} Balle;

typedef struct {
    int tx;
    int ty;
    int x;
    int y;
    int dx;
    int imgcourante;
    int cptdx;            
    int tmpdx;            
    int cptimg;           
    int tmpimg;           
    int inverser;
} Joueur;

void lancement_jeu(Datajeu *data_jeu, Mix_Music *musiquepartie, int menu);
int jeu_entier(Datajeu *data_jeu);

#endif
