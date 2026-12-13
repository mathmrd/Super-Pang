#ifndef COLLISION_H
#define COLLISION_H

#include <allegro.h>
#include "jeu.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "jeu.h"
#include "initialisation.h"
#include "sauvegarde.h"
#include "ui.h"
#include "perso.h"
#include "bulle.h"
#include "pause.h"
#include "boss.h"
#include "collision.h"

int collision_boss(Boss *boss, Munition *balle);
int collision_joueur_boss(Boss *boss , Joueur *joueur);
int collision_ellipse(Balle *bulle, Munition *munition, BITMAP *img_bullet);
int collision_eclaire(Joueur *joueur, eclair *e, BITMAP *img_eclair);
int collision_joueur(Balle *bulle, Joueur *joueur);



#endif