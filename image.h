#ifndef IMAGE_H
#define IMAGE_H
#include "matrice.h"

typedef struct sImage *tImage;


/*
Cette fonction alloue et initialise l’espace mémoire nécessaire pour stocker une image conte-
nant une matrice de NbLignes lignes et NbColonnes colonnes niveaux de gris. Vous n’initiali-
serez pas les valeurs des niveaux de gris de l’image
*/
extern tImage ImAllouer(int NbLignes, int NbColonnes);

/*
Cette fonction libère tout l’espace mémoire occupé par l’image d’adresse pIm (la matrice des
niveaux de gris et la structure sImage ). Cette fonction doit aussi affecter la valeur NULL à
l’image libérée (ceci permet d’éviter les erreurs à l’exécution si on essaie de libérer plusieurs
fois la même image)
*/
extern void ImLiberer(tImage *pIm);

/*
lit l’image contenue dans le fichier de nom NomFichier au format pgm-ascii et retourne
cette image ou NULL en cas de problème.
*/
extern tImage ImLire(char NomFichier[]);

/*
écrit l’image Im dans le fichier de nom NomFichier au format pgm-ascii. La valeur du niveau de gris maximal à écrire est 255 .
*/

extern void ImEcrire(tImage Im, char NomFichier[]);

/*
Cette fonction retourne le nombre de lignes de l’image Im .
*/
extern int ImNbLig(tImage Im);

/*
Cette fonction retourne le nombre de colonnes de l’image Im .
*/
extern int ImNbCol(tImage Im);

/*
Cette fonction retourne la matrice des niveaux de gris de l’image Im .
*/
extern tMatrice ImNivGris(tImage Im);

/*
écrit l’image Im dans le fichier de nom NomFichier au format pgm-binaire. Pour cela, après
avoir écrit l’en-tête dans le fichier ouvert en mode texte, fermez le fichier et rouvrez-le en mode
binaire avec écriture en fin de fichier pour écrire les niveaux de gris, ligne par ligne, avec la
fonction fwrite.
*/
extern void ImEcrireBin(tImage Im, char NomFichier[]);
#endif