/*
****PAR GASPARI MEKOGTSO LABISSINIE*****

FICHIER: main.c

********TP MARIO SOKOBAN : JEU 2D **********

LE 7 MARS 2022

SOURCE :OPEN CLASSROOM
*/
#include <stdlib.h>
#include <stdio.h>
#include <SDL.h>                         //bibliotheque de gestion de la sdl
#include <SDL_image.h>                  //bibliotheque de gestion des images en sdl
#include "constante.h"
#include "jeu.h"
#include "editeur.h"                            //inclusion des prototypes de fonction
#include "fichier.h"

int main ( int argc, char** argv )
{
    SDL_Surface *ecran=NULL,*menu=NULL,*select=NULL; //declaration des surfaces
    SDL_Event EVENT;                                //creation d'une vraible de type evenement
    SDL_Rect POSITIONmenu,positionselect;           //declaration des position
    int CONTINUER=1;                                //variable de la boucle infini

    POSITIONmenu.x=0;
    POSITIONmenu.y=0;                               //initialisaion de la position de la surface
    positionselect.x=144;
    positionselect.y=332;

    SDL_Init(SDL_INIT_VIDEO);                      //initialisation de la sdl
    SDL_WM_SetIcon(IMG_Load("caisse.Png "),NULL);    // chargement de l'icone de la fenetre

    ecran=SDL_SetVideoMode(HAUTEURFENETRE,LARGEURFENETRE,32,SDL_HWSURFACE | SDL_DOUBLEBUF); //ouverture de la fenetre en mode double buffering
    SDL_WM_SetCaption("MARIO SOKOBAN BY GASPARI",NULL);                     //nom de la fenetre

    menu=IMG_Load("MENU.PNG");
    select=IMG_Load("select.png");                          //chargement des surfaces

    while(CONTINUER)                                //boucle infini(on met sur pause)
    {
        SDL_WaitEvent(&EVENT);                       //on attend un evenement de type sdl

        switch(EVENT.type)
        {
            case SDL_QUIT :
            CONTINUER=0;                            //On ferme la fenetre si on clique sur la croix
            break;
            case SDL_KEYDOWN :
                switch(EVENT.key.keysym.sym)
                {
                    case SDLK_ESCAPE :
                    CONTINUER=0;
                    break;
                    case SDLK_KP1 :
                    jouer(ecran);                 //On lance le jeu si le joueur appui sur 1
                    break;
                    case SDLK_KP2 :
                    editeur(ecran);                 //on lance l'editeur de niveau si le joueur appui sur 2
                    break;
                }
            break;
        }

        SDL_FillRect(ecran,NULL,SDL_MapRGB(ecran->format,255,255,255));     //on efface l'ecran
        SDL_BlitSurface(menu,NULL,ecran,&POSITIONmenu);                      //on fixe le menu sur l'ecran
        SDL_BlitSurface(select,NULL,menu,&positionselect);

        SDL_Flip(ecran);                                        //on actualise l'ecran
    }

    SDL_FreeSurface(menu);
     SDL_FreeSurface(select);                                 //on libere la memoire
    SDL_Quit();

    return EXIT_SUCCESS;

}
