/* *****FICHIER: fichier.c
le 7 mars 2022
*/
#include "constante.h"
#include <stdlib.h>
#include <stdio.h>
#include "fichier.h"
#include <SDL.h>

int chargerniveau(int carte[][NBBLOCSHAUTEUR],int level)        //fonctions permettant de carger un niveau dans la carte
{
    FILE* fichier=NULL;
    char lignefichier[NBBLOCSLARGEUR*NBBLOCSHAUTEUR+1]={0};
    int i=0,j=0;
     SDL_Rect positionjoueur;

    fichier=fopen("niveau.txt","r");                    //on ouvre le fichier en mode lecture
    if(fichier==NULL)
    return 0;

     fseek(fichier,144*level,SEEK_SET);                   //on positionne le curseur dans le fichier pour choisir un niveau

    fgets(lignefichier,NBBLOCSLARGEUR*NBBLOCSHAUTEUR+1,fichier);  //on lit le fichier contenant les different niveaux et on recupere un niveau

    for(i=0;i<NBBLOCSLARGEUR;i++)
    {
        for(j=0;j<NBBLOCSHAUTEUR;j++)
        {
           switch(lignefichier[(i*NBBLOCSLARGEUR)+j])
           {

               case '0':
                carte[j][i] = 0;
                break;
               case '1':
               carte[j][i]=1;
               break;                               //on charge le niveau recuperer dans la carte a l'aide d'une double boucle
               case '2':
               carte[j][i]=2;
               break;
               case '3':
               carte[j][i]=3;
               break;
               case '4':
               carte[j][i]=4;
               break;
               case '5':
               carte[j][i]=5;                       //caisse deja placee sur un objectif
               break;
           }
        }
    }

    fclose(fichier);                    //o ferme le fichier

    return 1;
}

int sauvegarderniveau (int carte[][NBBLOCSHAUTEUR])         //fonction permettant de sauvegarder un niveau editer par le joueur
{
    FILE* fichier=NULL;
    int i=0,j=0;

    fichier=fopen("niveau.txt","w");
    if(fichier==NULL)
    return 0;

      for(i=0;i<NBBLOCSLARGEUR;i++)
    {
        for(j=0;j<NBBLOCSHAUTEUR;j++)
        {
          fprintf(fichier,"%d",carte[i][j]);        //on inscrit le contenu de la carte dans le fichier niveau pour le sauvegarder
        }
    }
    fclose(fichier);

    return 1;

}
