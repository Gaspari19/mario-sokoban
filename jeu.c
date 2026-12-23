#include "constante.h"
#include <stdlib.h>
#include <stdio.h>
#include <SDL.h>
#include <SDL_image.h>
#include "jeu.h"

void jouer (SDL_Surface *ecran)
{
    SDL_Surface *mario[4]={NULL};

    SDL_Surface *marioactuel=NULL,*caisse=NULL,*caisseok=NULL,*mur=NULL,*objectif=NULL;
    SDL_Rect position,positionjoueur;
    SDL_Event EVENT;

    int continuer=1,objectifrestant=0,i=0,j=0,level=0;
    int carte[NBBLOCSLARGEUR][NBBLOCSHAUTEUR]={0};

     mur=IMG_Load("mur.png");
     caisse=IMG_Load("caisse.png");
     objectif =IMG_Load("objectif.PNG");
     caisseok =IMG_Load("caisse_ok.png");
     mario[BAS]=IMG_Load("mario_bas.GIF");                  //Chargement des surfaces du jeu
     mario[HAUT]=IMG_Load("mario_haut.GIF");
     mario[GAUCHE]=IMG_Load("mario_gauche.GIF");
     mario[DROITE]=IMG_Load("mario_droite.GIF");

     marioactuel=mario[BAS];                        //on initialise mario vers le bas

    if(!chargerniveau(carte,level))                     //si le chargement de niveau echoue,on arrete le programme
    {
        exit(EXIT_FAILURE);
    }


     for(i=0;i<NBBLOCSLARGEUR;i++)      //on recherche la position de depart de mario dan la carte
     {
         for(j=0;j<NBBLOCSHAUTEUR;j++)
         {
             if(carte[i][j]==MARIO)         //si on rencotre mario,
             {
                 positionjoueur.x=i;
                 positionjoueur.y=j;        //on recupere les coordonnees de mario
                 carte[i][j]=VIDE;              //on efface ensuite cette case pour qu'elle soit considere comme vide
             }
         }
     }

 SDL_EnableKeyRepeat(100,100);      //on active la repetition des touches

while(continuer)            //boucle infini :phase de jeu
{
     SDL_WaitEvent(&EVENT);     //on attend un evenement

         switch(EVENT.type)
         {
             case SDL_QUIT:     //si le joueur clique sur la croix, le jeu s'arrete et on revient au menu
             continuer=0;
             break;
             case SDL_KEYDOWN:
                switch(EVENT.key.keysym.sym)
                {
                    case SDLK_ESCAPE :  //si le joueur appuis sur echappe, le jeu s'arrete et on revient au menu
                    continuer=0;
                    break;
                    case SDLK_UP:       //si le joueur appuis sur le bouton haut
                    marioactuel=mario[HAUT];        //on charge l'image de mario vers le haut
                    deplacerJoueur(carte,&positionjoueur,HAUT); //et on le deplace vers le haut si possible
                    break;
                    case SDLK_DOWN:     //IDEM
                    marioactuel=mario[BAS];
                    deplacerJoueur(carte,&positionjoueur,BAS);
                    break;
                    case SDLK_LEFT:         //IDEM
                    marioactuel=mario[GAUCHE];
                     deplacerJoueur(carte,&positionjoueur,GAUCHE);
                    break;
                    case SDLK_RIGHT:        //IDEM
                    marioactuel=mario[DROITE];
                    deplacerJoueur(carte,&positionjoueur,DROITE);
                    break;
                    case SDLK_r:        //SI LE JOUEUR APPUI SUR R ,ON RECOMMENCE LA PARTIE EN COURS
                    chargerniveau(carte,level);
                    break;
                }
            break;
         }

         SDL_FillRect(ecran,NULL,SDL_MapRGB(ecran->format,255,255,255)); //ON EFFACE L'ECRAN

         objectifrestant=0;

         for(i=0;i<NBBLOCSLARGEUR;i++)      //ON COLLE LES IMAGES SUR L'ECRAN
         {
             for(j=0;j<NBBLOCSHAUTEUR;j++)
             {
                 position.x=i*TAILLEBLOC;
                 position.y=j*TAILLEBLOC;

                 switch(carte[i][j])
                 {
                     case MUR:
                     SDL_BlitSurface(mur,NULL,ecran,&position);
                     break;
                     case CAISSE:
                     SDL_BlitSurface(caisse,NULL,ecran,&position);
                     break;
                     case CAISSEOK:
                     SDL_BlitSurface(caisseok,NULL,ecran,&position);
                     break;
                     case OBJECTIF:
                     SDL_BlitSurface(objectif,NULL,ecran,&position);
                     objectifrestant=1;     //SI ON RENCONTRE UN OBJECTIF C'EST QU'ILEN RESTE ENCORE
                     break;

                 }
             }
         }
        if(!objectifrestant)        //Lorsqu'il n'y'a plus d'objectifs,
        {
            level++;        //on passe au niveau suivan
        chargerniveau(carte,level);
            //continuer=0;
        }


     for(i=0;i<NBBLOCSLARGEUR;i++)
     {
         for(j=0;j<NBBLOCSHAUTEUR;j++)
         {
             if(carte[i][j]==MARIO)
             {
                 positionjoueur.x=i;        //on recherche la nouvelle position de  mario
                 positionjoueur.y=j;
                 carte[i][j]=VIDE;
             }
         }
     }
         position.x=positionjoueur.x*TAILLEBLOC;
         position.y=positionjoueur.y*TAILLEBLOC;        // on positionne mario a l'ecran
         SDL_BlitSurface(marioactuel,NULL,ecran,&position);



            SDL_Flip(ecran);//on actualise l'ecran

}

        SDL_EnableKeyRepeat(0,0);

        SDL_FreeSurface(mur);
        SDL_FreeSurface(caisse);
        SDL_FreeSurface(caisseok);
        SDL_FreeSurface(objectif);

        for (i=0;i<4;i++)
        {
            SDL_FreeSurface(mario[i]);
        }

}

void deplacerJoueur(int carte[][NBBLOCSHAUTEUR],SDL_Rect *POSITION,int direction)   //foncion deplacement joueur si le joueur appuis sur une touche directionnelle
{
    switch(direction)                  // vers quelle direction le joueur veut-il aller?
    {
        case HAUT:                       //vers le haut(est ce possible?)
            if(POSITION->y-1<0)         // si le joueur est deja tout en haut, on ne fait rien
            break;
            if(carte[POSITION->x][POSITION->y-1]==MUR)  //s'il y'a un mur en haut du joueur, on ne fait rien
            break;
            if((carte[POSITION->x][POSITION->y-1]==CAISSE || carte[POSITION->x][POSITION->y-1]==CAISSEOK )&&(POSITION->y-2<0 || carte[POSITION->x][POSITION->y-2]==MUR || carte[POSITION->x][POSITION->y-2]==CAISSE || carte[POSITION->x][POSITION->y-2]==CAISSEOK))
            break;                       //s'il y'a une caisse devant le joueur et qu'il y'a un l'ecran apres ou un mur ou bien une autre caisse, on ne fait rien
            deplacercaisse(&carte[POSITION->x][POSITION->y-1] ,&carte[POSITION->x][POSITION->y-2]); //si les conditions ci dessus ne sont pas realise, on peut deplacer le joueur ves le haut
            POSITION->y--;          //on modifie la position du joueur VERS LE HAUT
        break;
        case BAS:
            if(POSITION->y+1<0)
            break;
            if(carte[POSITION->x][POSITION->y+1]==MUR)                          //IDEM
            break;
            if((carte[POSITION->x][POSITION->y+1]==CAISSE || carte[POSITION->x][POSITION->y+1]==CAISSEOK )&&(POSITION->y+2<0 || carte[POSITION->x][POSITION->y+2]==MUR || carte[POSITION->x][POSITION->y+2]==CAISSE || carte[POSITION->x][POSITION->y+2]==CAISSEOK))
            break;
            deplacercaisse(&carte[POSITION->x][POSITION->y+1] ,&carte[POSITION->x][POSITION->y+2]);
            POSITION->y++;
        break;
        case GAUCHE:
            if(POSITION->x-1<0)
            break;
            if(carte[POSITION->x-1][POSITION->y]==MUR)                          //IDEM
            break;
            if((carte[POSITION->x-1][POSITION->y]==CAISSE || carte[POSITION->x-1][POSITION->y]==CAISSEOK )&&(POSITION->x-2<0 || carte[POSITION->x-2][POSITION->y]==MUR || carte[POSITION->x-2][POSITION->y]==CAISSE || carte[POSITION->x-2][POSITION->y]==CAISSEOK))
            break;
            deplacercaisse(&carte[POSITION->x-1][POSITION->y] ,&carte[POSITION->x-2][POSITION->y]);
            POSITION->x--;
        break;
        case DROITE:
            if(POSITION->x+1<0)
            break;
            if(carte[POSITION->x+1][POSITION->y]==MUR)                          //IDEM
            break;
            if((carte[POSITION->x+1][POSITION->y]==CAISSE || carte[POSITION->x+1][POSITION->y]==CAISSEOK )&&(POSITION->x+2<0 || carte[POSITION->x+2][POSITION->y]==MUR || carte[POSITION->x+2][POSITION->y]==CAISSE || carte[POSITION->x+2][POSITION->y]==CAISSEOK))
            break;
            deplacercaisse(&carte[POSITION->x+1][POSITION->y] ,&carte[POSITION->x+2][POSITION->y]);
            POSITION->x++;
        break;
    }

}

void deplacercaisse(int *premierecase, int *deuxiemecase) // fonction deplacement de caisse (ssi fonction deplacer joueur==ok)
{
    if(*premierecase==CAISSE || *premierecase==CAISSEOK) //si mario de deplace et devant lui se trouve un caisse...
    {
        if(*deuxiemecase==OBJECTIF)                     //si apres cette caisse se trouve un objectif
        *deuxiemecase=CAISSEOK;                        // alors a cette position on place une caisse ok
        else                                                        //sinon
        *deuxiemecase=CAISSE;                         //a cette position on place une caisse
        if(*premierecase==CAISSEOK)                   //si devans mario se trouve une caiise ok
        *premierecase=OBJECTIF;                         //alors remplacer cette caisse par un onjectif
        else                                                        //sinon
        *premierecase=VIDE;                             //la remplacer par un vide
    }
}
