/* ****fichier: editer.c(non termine)
le 07 mars 2022
*/
#include "constante.h"
#include <stdlib.h>
#include <stdio.h>
#include <SDL.h>
#include <SDL_image.h>
#include "fichier.h"
#include "editeur.h"

void editeur(SDL_Surface *ecran)            //fonction permettant au joueur d'editer son propre niveau
{
    SDL_Surface *mur=NULL,*caisse=NULL,*objectif=NULL,*mario=NULL;
    SDL_Rect position;
    SDL_Event EVENT;

    int continuer=1,objetactuel=MUR,i=0,j=0,clicgaucheencours=0,clicdroitencours=0,level=0;
    int carte[NBBLOCSLARGEUR][NBBLOCSHAUTEUR]={0};

     mur=IMG_Load("mur.png");
     caisse=IMG_Load("caisse.png");
     objectif =IMG_Load("objectif.PNG");
     mario=IMG_Load("mario_bas.GIF");

    if(!chargerniveau(carte,level))
    {
        exit(EXIT_FAILURE);
    }
SDL_FillRect(ecran,NULL,SDL_MapRGB(ecran->format,255,255,255));

while(continuer)
{
     SDL_WaitEvent(&EVENT);

        switch(EVENT.type)
        {
            case SDL_QUIT:
            continuer=0;
            break;

            case SDL_MOUSEBUTTONDOWN:
                if(EVENT.button.button==SDL_BUTTON_LEFT)
                {
                    clicgaucheencours=1;
                }
                else if(EVENT.button.button==SDL_BUTTON_RIGHT)
                        {
                            carte[EVENT.button.x/TAILLEBLOC][EVENT.button.y/TAILLEBLOC]=VIDE;
                            clicdroitencours=1;
                        }
            break;

            case SDL_MOUSEBUTTONUP:
            if(EVENT.button.button==SDL_BUTTON_LEFT)
               clicgaucheencours=0;
            else if(EVENT.button.button==SDL_BUTTON_RIGHT)
              clicdroitencours=0;
            break;

            case SDL_MOUSEMOTION:
                if(clicgaucheencours)
                {
                    carte[EVENT.button.x/TAILLEBLOC][EVENT.button.y/TAILLEBLOC]=objetactuel;
                    position.x=(EVENT.button.x/TAILLEBLOC)*TAILLEBLOC;
                    position.y=(EVENT.button.y/TAILLEBLOC)*TAILLEBLOC;
                     switch(objetactuel)
                   {
                       case MUR:
                       SDL_BlitSurface(mur, NULL, ecran, &position);
                       break;
                       case CAISSE:
                       SDL_BlitSurface(caisse, NULL, ecran, &position);
                       break;
                       case OBJECTIF:
                       SDL_BlitSurface(objectif, NULL, ecran, &position);
                       break;
                       case MARIO:
                       SDL_BlitSurface(mario, NULL, ecran, &position);
                       break;
                   }
                }
                else if(clicgaucheencours)
                        carte[EVENT.button.x/TAILLEBLOC][EVENT.button.y/TAILLEBLOC]=VIDE;
            break;

            case SDL_KEYDOWN:
                switch(EVENT.key.keysym.sym)
                {
                    case SDLK_ESCAPE:
                    continuer=0;
                    break;
                    case SDLK_s:
                    sauvegarderniveau(carte);
                    break;
                    case SDLK_c:
                    chargerniveau(carte,level);
                    break;
                    case SDLK_KP1:
                    objetactuel=MUR;
                    break;
                    case SDLK_KP2:
                    objetactuel=CAISSE;
                    break;
                    case SDLK_KP3:
                    objetactuel=OBJECTIF;
                    break;
                    case SDLK_KP4:
                    objetactuel=MARIO;
                    break;
                }
            break;
        }

        SDL_Flip(ecran);
}
    SDL_FreeSurface(mur);
    SDL_FreeSurface(caisse);            //on libere la memoire utilise par les surfaces
    SDL_FreeSurface(objectif);
    SDL_FreeSurface(mario);

}
