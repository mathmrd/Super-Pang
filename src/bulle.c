
#include <math.h>
#include "headers/bulle.h"

void deplacement_bulle(Balle *b){

    if (b->active == 0) return; //bulle eclater 

    float gravite = 0.2; 
    float hauteur_max = 200.0; 
    float sol = SCREEN_H - b->ty - 25; 

    b->dy = b->dy + gravite; 

    if((b->x < 25 && b->dx < 0) || (b->x + b->tx + 25 > SCREEN_W && b->dx > 0)){ 
        b->dx = -(b->dx); 
    }

    if(b->y >= sol && b->dy > 0){ 
        b->y = sol; 
        float distance = sol - hauteur_max; 
        b->dy = -sqrt(2.0 * gravite * distance);// relation donner par IA C:
    }

    b->x = b->x + b->dx; 
    b->y = b->y + b->dy; 
}

void diviser_bulle(Balle tab_bulles[30],int index, BITMAP *img_bulle[3][4], int niveau){

    if (tab_bulles[index].etat == 3) { 
        tab_bulles[index].active = 0; 
        return; 
    }

    int n_index = -1; 
    for (int j = 0; j < 30; j++) { //30 est mon max de mon tableau 
        if (tab_bulles[j].active == 0) { 
            n_index = j; 
            break; //break m'a ete indiquer par l'ia 
        }
    }

    if (n_index != -1) { 

        tab_bulles[index].etat += 1; 
        tab_bulles[index].tx = img_bulle[niveau - 1][tab_bulles[index].etat]->w * 3; 
        tab_bulles[index].ty = img_bulle[niveau - 1][tab_bulles[index].etat]->h * 3; 

        //vers la gauche 
        tab_bulles[index].dx = -3.0; 
        tab_bulles[index].dy = -5.0; 

        //on lui donne les bonne dimension 
        tab_bulles[n_index].x = tab_bulles[index].x; 
        tab_bulles[n_index].y = tab_bulles[index].y; 
        tab_bulles[n_index].tx = tab_bulles[index].tx; 
        tab_bulles[n_index].ty = tab_bulles[index].ty; 
        tab_bulles[n_index].etat = tab_bulles[index].etat; 

        //vers la droite 
        tab_bulles[n_index].dx = 3.0; 
        tab_bulles[n_index].dy = -5.0; 

        tab_bulles[n_index].active = 1; 
    }
}





// programme eclair


void deplacement_eclair(eclair *e){
    if (e->active == 0) return;
        e->y += e->dy;

        e->compteur++;
        if (e->compteur >= 10) { //tous les 3frames on change d'image
            e->compteur = 0;
            e->frame_anim++;
            if (e->frame_anim >= 10) {
                e->frame_anim = 0;
            }
        }


        if (e->y > SCREEN_H) {
            e->active = 0;
        }
}

void initialiser_eclair(BITMAP *img_eclair[10], BITMAP *img_eclair_flip[10]){
    char nomfichier[50];

    for(int i = 0; i < 10; i++){
        sprintf(nomfichier,"assets/sprites_jeu/eclair_%d.bmp",i + 1);
        img_eclair[i] = load_bitmap(nomfichier,NULL);
        if (!img_eclair[i]){
            allegro_message("pas pu trouver %s",nomfichier);
            exit(EXIT_FAILURE);
        }
        img_eclair_flip[i] = create_bitmap(img_eclair[i]->w, img_eclair[i]->h);

        clear_to_color(img_eclair_flip[i],makecol(255,0,255));

        draw_sprite_v_flip(img_eclair_flip[i], img_eclair[i], 0, 0);//nous permet d'avoir un eclair deja flip pour augmenter sa taille apres
    }
}






