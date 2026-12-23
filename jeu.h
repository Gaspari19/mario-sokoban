#ifndef JEU
#define JEU
void jouer (SDL_Surface *ecran);
void deplacercaisse(int *premierecase, int *deuxiemecase);
void deplacerJoueur(int carte[][NBBLOCSHAUTEUR],SDL_Rect *POSITION,int direction);
#endif
