#include <stdio.h>
#include <stdlib.h>
#include "headers/initialisation.h"
#include "headers/boss.h"


void initialiser_img_boss(BITMAP *img_boss[6]){ // <-- Tableau de 6
    img_boss[0] = load_bitmap("assets/sprites_jeu/boss_repos_1.bmp", NULL);
    img_boss[1] = load_bitmap("assets/sprites_jeu/boss_repos_2.bmp", NULL);
    img_boss[2] = load_bitmap("assets/sprites_jeu/boss_summon.bmp", NULL);
    img_boss[3] = load_bitmap("assets/sprites_jeu/boss_rush.bmp", NULL); 
    img_boss[4] = load_bitmap("assets/sprites_jeu/boss_coup_1.bmp", NULL); 
    img_boss[5] = load_bitmap("assets/sprites_jeu/boss_coup_2.bmp", NULL); 
    img_boss[6] = load_bitmap("assets/sprites_jeu/boss_repos_1_toucher.bmp", NULL); 
    img_boss[7] = load_bitmap("assets/sprites_jeu/boss_repos_2_toucher.bmp", NULL);
    img_boss[8] = load_bitmap("assets/sprites_jeu/boss_summon_toucher.bmp", NULL);
    img_boss[9] = load_bitmap("assets/sprites_jeu/boss_rush_toucher.bmp", NULL);
    
    for (int i = 0; i < 6; i++) {
        if (!img_boss[i]) {
            allegro_message("Image boss non trouvée");
            exit(EXIT_FAILURE);
        }
    }
}

void initialiser_boss(Boss *b){
    b->active = 1;
    b->y = 100.0;
    b->x = 640.0;
    b->cible_x = 100 + (rand() % 300);
    b->cible_y = 100.0;
    b->dx = -3.0;
    b->dy = 0.0;
    b->frame = 0;
    b->compteur_anim = 0;
    b->etat = 0;
    b->timer_freeze = 0;
    b->type_summon = 0;
    b->do_summon = 0;
    b->toucher = 0;
    b->timer_toucher = 0;
}

void initialisation_chargementSDL(Mix_Music **musiquefond, Mix_Music **musiquepartie){
    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        printf("Erreur SDL: %s\n", SDL_GetError());
        return ;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Erreur Mixer: %s\n", Mix_GetError());
        return ;
    }

    *musiquefond = Mix_LoadMUS("assets/musiques/fond.mp3");
    if (!*musiquefond) {
        allegro_message("Erreur chargement fond.mp3: %s\n", Mix_GetError());
    }
    
    *musiquepartie = Mix_LoadMUS("assets/musiques/partie.mp3");
    if (!*musiquepartie) {
        allegro_message("Erreur chargement partie.mp3: %s\n", Mix_GetError());
    }
}


void initialiser_bonus(BITMAP **img_bonus){
    *img_bonus = load_bitmap("assets/sprites_jeu/bonus_1.bmp", NULL);
    if (!*img_bonus){
        allegro_message("Erreur : Impossible de charger victoire.bmp");
        exit(EXIT_FAILURE);
    }

}


void initialiser_decor(BITMAP **decor,int niveau){
    char nomfichier[100];
    sprintf(nomfichier,"assets/sprites_jeu/back_%d.bmp",niveau);
    *decor = load_bitmap(nomfichier,NULL);
    if (!*decor) {
        allegro_message("Erreur : Impossible de charger le decor %s", nomfichier);
        exit(EXIT_FAILURE);
    }
}

void initialiser_bulle(BITMAP *img_bulle[4][4], int niveau){
    char nomfichier[100];
    for(int i = 0; i < 4; i++){
        sprintf(nomfichier,"assets/sprites_jeu/ballon_%d_%d.bmp", niveau, i + 1);
        img_bulle[niveau - 1][i] = load_bitmap(nomfichier,NULL);
        if (!img_bulle[niveau - 1][i]){
            allegro_message("Erreur : Impossible de charger %s",nomfichier);
            exit(EXIT_FAILURE);
        }
    }
}

void initialiser_bullet(BITMAP *img_bullet[3]){
    char nomfichier[100];
    for(int i = 0; i < 3; i++){
        sprintf(nomfichier,"assets/sprites_jeu/bullet_%d.bmp", i + 1);
        img_bullet[i] = load_bitmap(nomfichier,NULL);
        if (!img_bullet[i]){
            allegro_message("Erreur : Impossible de charger %s",nomfichier);
            exit(EXIT_FAILURE);
        }
    }
}

void initialiser_decompte(BITMAP *img_decompte[3]){
    char nomfichier[50];

        for(int i = 0; i<3;i++){
            sprintf(nomfichier,"assets/sprites_jeu/nb_%d.bmp",i + 1);

            img_decompte[i] = load_bitmap(nomfichier,NULL);
            if (!img_decompte[i]){
                allegro_message("pas pu trouver %s",nomfichier);
                exit(EXIT_FAILURE);
            }
        }

}



void initialiser_personnage(BITMAP *img_mouv[4],BITMAP **img_victoire, BITMAP **img_attente, BITMAP *img_tire[2], BITMAP *img_mouv_inverse[4]){
    char nomfichier[100], nom_fichier[100];

    for (int i = 0; i < 4; i++){
        sprintf(nomfichier,"assets/sprites_jeu/mouv_%d.bmp", i + 1);
        img_mouv[i] = load_bitmap(nomfichier,NULL);
        if (!img_mouv[i]){
            allegro_message("Erreur : Impossible de charger %s",nomfichier);
            exit(EXIT_FAILURE);
        }
        img_mouv_inverse[i] = create_bitmap(img_mouv[i]->w, img_mouv[i]->h);
        clear_to_color(img_mouv_inverse[i], bitmap_mask_color(screen));
        draw_sprite_h_flip(img_mouv_inverse[i], img_mouv[i], 0, 0);
    }

    *img_victoire = load_bitmap("assets/sprites_jeu/victoire.bmp", NULL);
    if (!*img_victoire){
        allegro_message("Erreur : Impossible de charger victoire.bmp");
        exit(EXIT_FAILURE);
    }
    
    *img_attente = load_bitmap("assets/sprites_jeu/attente.bmp", NULL);
    if (!*img_attente){
        allegro_message("Erreur : Impossible de charger attente.bmp");
        exit(EXIT_FAILURE);
    }

    for(int j = 0; j < 2; j++){
        sprintf(nom_fichier,"assets/sprites_jeu/tire_%d.bmp", j + 1);
        img_tire[j] = load_bitmap(nom_fichier,NULL);
        if (!img_tire[j]){
            allegro_message("Erreur : Impossible de charger %s", nom_fichier);
            exit(EXIT_FAILURE);
        }
    }
}

void initialisation_allegro() {
    allegro_init(); 
    install_keyboard(); 
    install_mouse(); 
    set_color_depth(desktop_color_depth()); 

    if(set_gfx_mode(GFX_AUTODETECT_WINDOWED,1280,720,0,0) != 0) {
        allegro_message("probleme mode graphique");
        allegro_exit();
        exit(EXIT_FAILURE);
    }
}