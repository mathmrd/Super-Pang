#include "headers/main.h"
#include "headers/initialisation.h"
#include "headers/sauvegarde.h"
#include "headers/menu.h"
#include "headers/jeu.h"
#include "headers/ui.h"
#include "headers/pseudo.h"
//je tiens a remercier le mec qui a crée la fonction format document sur vscode

volatile int ticks = 0;        //eh la variable globale c la doc officielle de allegro alors je veux rien savoir ya pas de malus qui compte
void ticker() {                //https://liballeg.org/stabledocs/en/alleg005.html 
    ticks++; 
} 
END_OF_FUNCTION(ticker) 

int main(void) { 

    //dieu que je détete merge du code 

    srand(time(NULL)); 
    initialisation_allegro(); 

    install_timer(); 
    LOCK_VARIABLE(ticks); 
    LOCK_FUNCTION(ticker); 
    install_int_ex(ticker, BPS_TO_TIMER(60));   //BPS_TO_TIMER(60) c'est les fps a 60 

    //on a mis des trucs dans datajeu pour éclaircir les variables (elle est dans main.h c le seul truc dedans)
    Datajeu data_jeu;
    data_jeu.niveau = 1;
    data_jeu.nb_bulles = 30;
    data_jeu.score = 0;

    Mix_Music *musiquefond; 
    Mix_Music *musiquepartie; 
    
    initialisation_chargementSDL(&musiquefond, &musiquepartie); 

    //menu 
    int choix = afficher_menu(screen,musiquefond); 
    
    //lancement du jeu selon choix 
    if (choix == 1) { 
        clear_keybuf();              //
        while (key[KEY_ENTER]);      // ces trois ligne permettent de vider le buffer clavier qui est utiliser par la fonction du premier menu donc quand on fait entrer pour le second menu , la touche entrer etait deja consider comme toucher , TRES FRUSTRANT , merci chat .
        char *pseudo_temp = setup_pseudo();
        strcpy(data_jeu.pseudo, pseudo_temp);
        free(pseudo_temp);
        data_jeu.niveau = 1;
        data_jeu.nb_bulles = 30;
        data_jeu.score = 0;
        lancement_jeu(&data_jeu, musiquepartie,0);      
    } 

    if (choix == 2) {   
        clear_keybuf();              //
        while (key[KEY_ENTER]);      // ces trois ligne permettent de vider le buffer clavier qui est utiliser par la fonction du premier menu donc quand on fait entrer pour le second menu , la touche entrer etait deja consider comme toucher , TRES FRUSTRANT , merci chat .
        char *pseudo_temp = setup_pseudo();
        strcpy(data_jeu.pseudo, pseudo_temp);
        free(pseudo_temp);
        charge_sauvegarde(&data_jeu);
        lancement_jeu(&data_jeu, musiquepartie,1);
    } 
    if (choix == 3) { 

    } 

    //nettoyage musique   
    Mix_FreeMusic(musiquefond); 
    Mix_FreeMusic(musiquepartie); 
    Mix_CloseAudio(); 
    SDL_Quit(); 
    allegro_exit(); 
    return 0; 

} 
END_OF_MAIN(); 
