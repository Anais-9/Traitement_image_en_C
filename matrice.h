#ifndef MATRICE_H
#define MATRICE_H

typedef unsigned char **tMatrice;


/*
alloue et initialise l’espace mémoire nécessaire pour stocker une matrice contenant NbLig lignes et NbCol colonnes.
*/
extern tMatrice MatAllouer(int NbLig, int NbCol);

/*
creer, remplit et retourne une matrice avec les informations donnes par l utilisateur
*/
extern tMatrice MatLire(int *pNbLig, int *pNbCol);

/*
affiche à l’écran le contenu de la matrice passée en paramètre
*/
extern void MatAfficher(tMatrice Mat, int NbLig, int NbCol);

/*
réalise une copie de la matrice Mat de taille NbLig × NbCol .
*/
extern tMatrice MatCopier(tMatrice Mat, int NbLig, int NbCol);

/*
libère tout l’espace mémoire occupé par la matrice d’adresse pMat
*/
extern void MatLiberer(tMatrice *pMat, int nbLig,int nbCol);
#endif