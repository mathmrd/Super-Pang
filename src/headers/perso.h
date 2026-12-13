#ifndef PERSO_H
#define PERSO_H

#include <allegro.h>
#include "jeu.h"

void deplacement(int *x, int tx, int *inverser, int *cptimg);
void gerer_tir(Munition tab_bullets[], int max_bullets, int x_joueur, int tx_joueur);

#endif