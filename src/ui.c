#include <stdio.h>
#include "headers/ui.h"


int afficher_liens(int niveau, int etat){
    char nomfichier[100];
    sprintf(nomfichier,"assets/sprites_jeu/back_%d.bmp", niveau);
    BITMAP *back = load_bitmap(nomfichier, NULL);
    BITMAP *perso = load_bitmap("assets/sprites_jeu/victoire.bmp", NULL);
    BITMAP *buffer = create_bitmap(SCREEN_W, SCREEN_H);

    BITMAP *case1 = load_bitmap("assets/sprites_pause/reprendre_game.bmp", NULL);
    BITMAP *case1a = load_bitmap("assets/sprites_pause/reprendre_game_overview.bmp", NULL);
    BITMAP *case2 = load_bitmap("assets/sprites_pause/quit_save.bmp", NULL);
    BITMAP *case2a = load_bitmap("assets/sprites_pause/quit_save_overview.bmp", NULL);
    int choix = 1;
    int en_pause = 1;

    while(en_pause){
        if (etat==3){
            stretch_blit(back, buffer, 0, 0, back->w, back->h, 0, 0, SCREEN_W, SCREEN_H);
            stretch_sprite(buffer, perso, 550, 500, 200, 200);
            texte_bo(buffer,"Victoire !",500,70,1.1);
            texte_bo(buffer,"Vous avez fini le jeu !",300,190,1.1);
            texte_bo(buffer,"Appuyer sur entrer pour quitter",150,310,1.1);
            if(key[KEY_ENTER]){
                choix = 2;
                en_pause = 0;
            }
        }
        else{
            if (etat==1){
                stretch_blit(back, buffer, 0, 0, back->w, back->h, 0, 0, SCREEN_W, SCREEN_H);
                stretch_sprite(buffer, perso, 550, 500, 200, 200);
                texte_bo(buffer,"Victoire !",500,70,1.1);
            }
            else if(etat==2){
                clear_to_color(buffer, makecol(0,0,0));
                texte_bo(buffer,"GAME OVER",490,100,1.1);
            }

            if(key[KEY_DOWN]){
              choix++;
              if(choix > 2) choix = 1;
              while (key[KEY_DOWN]);
            }
            if(key[KEY_UP]){
              choix--;
              if(choix < 1) choix = 2;
              while (key[KEY_UP]);
            }
            if(key[KEY_ENTER]){
              en_pause = 0;
            }
          
            switch(choix){
              case 1 :
                stretch_sprite(buffer, case1a, 450, 200,400,80);
                stretch_sprite(buffer, case2, 450, 350,400,80);
                break;
              case 2 :
                stretch_sprite(buffer, case1, 450, 200,400,80);
                stretch_sprite(buffer, case2a, 450, 350,400,80);
                break;
            }
        }    
        blit(buffer, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
        rest(10);
    }
    destroy_bitmap(back);
    destroy_bitmap(perso);
    destroy_bitmap(buffer);
    destroy_bitmap(case1);
    destroy_bitmap(case1a);
    destroy_bitmap(case2);
    destroy_bitmap(case2a);
    return choix;

}




void texte_bo(BITMAP *page,char tab[],int x,int y,float taille){
float x_t=5000,y_t=110;
x_t=x_t*taille;
y_t=y_t*taille;
BITMAP *texte = create_bitmap(1280, 20);
clear_to_color(texte, makecol(255, 0, 255));
textout_ex(texte, font, tab, 0, 0, makecol(0, 0, 0), -1);
stretch_sprite(page, texte, x, y, (int)x_t, (int)y_t);
clear_to_color(texte, makecol(255, 0, 255));
textout_ex(texte, font, tab, 0, 0, makecol(255, 255, 255), -1);
stretch_sprite(page, texte, x-4, y-3, (int)x_t, (int)y_t-5);
destroy_bitmap(texte);
}



//decompte
void decompte(BITMAP *page, BITMAP *img_decompte[3], BITMAP *decor, BITMAP *img_attente){

    for (int i = 2; i > -1; i--) {

        stretch_blit(decor, page, 0, 0, decor->w, decor->h, 0, 0, SCREEN_W, SCREEN_H);

        stretch_sprite(page, img_attente, (SCREEN_W/2)-25, 630 - img_attente->h +3, img_attente->w * 3, img_attente->h * 3);

        stretch_sprite(page, img_decompte[i], SCREEN_W / 2 - 60, SCREEN_H / 2 - 100, img_decompte[i]->w * 10, img_decompte[i]->h * 10);

        blit(page, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H);

        rest(1000);
    }
}
void afficher_ui(BITMAP *page, Datajeu *data_jeu, int timer) {
texte_bo(page,"SCORE",910,50,1);
char chaine_score[5];
sprintf(chaine_score, "%d", data_jeu->score);
texte_bo(page,chaine_score,1107,50,1);

texte_bo(page,"TIMER:",450,50,1);
char chaine_timer[5];
sprintf(chaine_timer, "%d", timer);
texte_bo(page,chaine_timer,650,50,1);

//pseudo
texte_bo(page, data_jeu->pseudo, 55, 50,1);
}

void afficher_vies(BITMAP *buffer,int vies){
    BITMAP *vie = load_bitmap("assets/sprites_jeu/vie.bmp", NULL);
    switch(vies){
        case 3 :
            stretch_sprite(buffer, vie, 50, 130,40,40);
            stretch_sprite(buffer, vie, 100, 130,40,40);
            stretch_sprite(buffer, vie, 150, 130,40,40);
            break;
        case 2 :
            stretch_sprite(buffer, vie, 50, 130,40,40);
            stretch_sprite(buffer, vie, 100, 130,40,40);
            break;
        case 1 :
            stretch_sprite(buffer, vie, 50, 130,40,40);
            break;   
    }


    destroy_bitmap(vie);
}




