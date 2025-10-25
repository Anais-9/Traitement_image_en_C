#include <stdio.h>
#include <stdlib.h>
#include "matrice.h"



tMatrice MatAllouer(int NbLig, int NbCol)
{
    // alloue un pointeur pour chaque ligne 
    tMatrice mat = (tMatrice)malloc( NbLig * sizeof( unsigned char *));
    if (mat == NULL)//on verifie que l allocation c est bien effectue
        return NULL;

    // pour chaque ligne alloue un nombre de colonne
    for (int i = 0; i < NbLig; i++)
    {
        mat[i] = (unsigned char*)malloc(NbCol * sizeof(unsigned char)); // alloue un nombre de colonne
        if (mat[i] == NULL) //on verifie que l allocation c est bien effectue
            return NULL;
    }

    return mat; //on retourne la matrice
}


tMatrice MatLire(int *pNbLig, int *pNbCol)
{
    printf("nb de lignes:\n"); //demande a l utilisateur de rentrer un nombre de ligne
    scanf("%d",pNbLig); //recupere la valeur rentrer et la stocke dans pNblig
    printf("nb de colonnes:\n"); //demande a l utilisateur de rentrer un nombre de colonne
    scanf("%d",pNbCol); //recupere la valeur rentrer et la stocke dans pNblig
    tMatrice matrice=MatAllouer(*pNbLig,*pNbCol); //alloue une matrice de NbLig ligne et NbCol colonne
    for (int i=0;i<*pNbLig;i++) //on fait une boucle pour renrter les valeurs donner par l'utilisateur une par une
    {
        for (int j=0;j<*pNbCol;j++)
        {
            printf("rentrer une valeur:\n");//demande a l utilisateur de rentrer une valeur
            scanf("%hhu",&matrice[i][j]);//recupere et stocke la valeur dans matrice[i][j]
        }
    }
    printf("il y a %d lignes et %d colonnes.\n",*pNbLig,*pNbCol);
    if (matrice==NULL) return NULL; //verifie que la matrice n'es pas vide
    return matrice; //retourne la matrice remplit
}

void MatAfficher(tMatrice Mat, int NbLig, int NbCol)
{
    for (int i=0;i<NbLig;i++)
    {
        for (int j=0;j<NbCol;j++)
        {
            printf("%d ",Mat[i][j]); //affiche les valeurs de la matrice une a une

        }
        printf("\n");
    }
    printf("\n");
}


tMatrice MatCopier(tMatrice Mat, int NbLig, int NbCol)
{
    tMatrice copiemat = (tMatrice)malloc( NbLig * sizeof( unsigned char *)); //alloue les lignes une matrice qui va recevoir la copie de Mat et qui va etre renvoyer
    for (int i = 0; i < NbLig; i++)
    {
        copiemat[i] = (unsigned char*)malloc(NbCol * sizeof(unsigned char)); //pour chaque ligne on alloue un nombre de colonne
        if (copiemat[i] == NULL) //on verifie que l allocation a marcher
            return NULL;
    }
    for (int i=0;i<NbLig;i++)
    {
        for (int j=0;j<NbCol;j++)
        {
            copiemat[i][j]=Mat[i][j]; //on effectue la copie

        }
    }
    return copiemat; // on retourne la matrice qui a recu la copie
}


void MatLiberer(tMatrice *pMat, int nbLig,int nbCol)
{

    if (*pMat != NULL) {
        // pour chaque ligne, on libere la ligne 
        for (int i=0;i<nbLig;i++)
        {
            free((*pMat)[i]);
        }
    
        // et maintenant on libere la memoire allouee pour les pointeurs de colonne
        free(*pMat);
        *pMat=NULL;
    }
}