#ifndef BOSS_H
#define BOSS_H

#include <allegro.h>

#include "main.h"
#include "jeu.h"
typedef struct Boss {
    float x;
    float y;
    float dx;
    float dy;
    float cible_x;    //x de où il veut rush
    float cible_y;    //y de où il veut rush
    int active;
    int frame;              // frame actuelle
    int compteur_anim;      //compteur pr les anims
    int etat;               //1=spawn un truc 2=prépare rush 3=en train de rush 4=attaque de rush 5=remonte d'un rush 0=patrouille
    int timer_freeze;       //compteur de frames pour le freez
    int type_summon;          //ce qu'il faut summon (1=bulle 2=bulle/eclair)
    int do_summon;        //1 si un truc a summon 0 sinon
    int vie ; //arthur si tu vois ca cest haroun qui a ajouter
    int toucher ; //si le boss est toucher
    int timer_toucher ;
} Boss;

// On ajoute la position Y du joueur
int deplacement_boss(Boss *b, float joueur_x, float joueur_y);

void afficher_boss(BITMAP *page, Boss *b, BITMAP *img_boss[10] , int collision);
#endif
