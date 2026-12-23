# Mario Sokoban

Jeu de réflexion 2D en C avec la bibliothèque SDL 1.2. Le personnage, un petit robot, doit pousser chaque caisse sur un objectif ; quand tous les objectifs sont couverts, le niveau suivant se charge.

Projet personnel réalisé en mars 2022 par Gaspari Mekogtso Labissinie. Le sujet vient de l'énoncé du TP « Mario Sokoban » d'OpenClassrooms ; le code a été entièrement écrit par Gaspari.

| Menu | Niveau 3 | Niveau 12 |
|---|---|---|
| ![Menu](captures/menu.png) | ![Niveau 3](captures/niveau-03.png) | ![Niveau 12](captures/niveau-12.png) |

## Fonctionnalités

- 25 niveaux enchaînés automatiquement, lus dans un fichier texte
- Déplacement du robot dans quatre directions, avec une image par direction
- Caisse qui change d'apparence une fois sur un objectif
- Redémarrage du niveau en cours
- Éditeur de niveau à la souris (inachevé)

## Commandes

| Où | Touche | Action |
|---|---|---|
| Menu | `1` ou `2` du pavé numérique | Jouer ou ouvrir l'éditeur |
| Jeu | Flèches | Se déplacer et pousser |
| Jeu | `R` | Recommencer le niveau |
| Éditeur | `1` à `4` du pavé numérique | Choisir mur, caisse, objectif ou personnage |
| Éditeur | Clic gauche maintenu | Dessiner |
| Éditeur | Clic droit | Effacer une case |
| Éditeur | `S` et `C` | Sauvegarder et charger |
| Partout | `Échap` | Quitter ou revenir au menu |

## Organisation du code

| Fichier | Rôle |
|---|---|
| `main.c` | Fenêtre et menu |
| `jeu.c` | Boucle de jeu, déplacements, collisions, victoire |
| `editeur.c` | Éditeur de niveau |
| `fichier.c` | Lecture et écriture des niveaux |
| `constante.h` | Taille de la grille et types de cases |

### Règles de déplacement

La carte est une grille de 12 × 12 cases. Avant chaque pas, le jeu regarde les deux cases situées devant le personnage :

- un mur bloque le personnage ;
- une caisse avance seulement si la case suivante est libre ou est un objectif ;
- une caisse ne peut pas en pousser une autre, et le personnage ne peut pas tirer.

### Format des niveaux

`niveau.txt` contient les niveaux à la suite, sur une seule ligne. Chaque niveau occupe 144 caractères, un par case. Le programme se place donc directement au niveau *n* avec `fseek(fichier, 144 * n, SEEK_SET)`.

| Code | Case |
|---|---|
| `0` | Vide |
| `1` | Mur |
| `2` | Caisse |
| `3` | Objectif |
| `4` | Personnage |
| `5` | Caisse déjà sur un objectif |

## Compiler

Le projet d'origine s'ouvre dans Code::Blocks sous Windows (`TP MARIO SOKOBAN.cbp`), avec SDL 1.2 et SDL_image. Les images et `niveau.txt` doivent se trouver dans le dossier d'exécution.

## Correction apportée en décembre 2026

Le code `5` (caisse déjà sur un objectif) n'était pas lu par `chargerniveau`, ce qui rendait le niveau 22 impossible à finir. Il est maintenant pris en charge, et les niveaux 15 et 22 à 25 se chargent correctement.

## Limites connues

- **L'éditeur remplace tous les niveaux.** Sauvegarder écrit un seul niveau dans `niveau.txt` et efface les 25 existants. Lignes et colonnes sont aussi inversées au rechargement.
- **Pas d'écran de fin** après le dernier niveau.

## Crédits

- Énoncé du projet : cours de C d'OpenClassrooms.
- Code : Gaspari Mekogtso Labissinie.
- Images : dessins originaux faits pour ce projet.
- Le nom du projet vient de l'énoncé. Mario est une marque de Nintendo ; ce projet éducatif n'a aucun lien avec Nintendo.
