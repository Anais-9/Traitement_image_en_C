#include <stdio.h>
#include <stdlib.h>

#include "polygone.h"

// Sommet d’un polygone
struct sSommet
{
    int x , y ; // Coordonnées entières du sommet
    struct sSommet * pSuivant ; // Adresse du sommet suivant
};

// Descripteur du polygone pointant vers une liste simplement chaînée de sommets
struct sPolygone
{
    int NbSommets ; // Nombre de sommets
    struct sSommet * PremierSommet ; // Adresse du premier sommet
};


// pour verifier si toute la memoire a bien ete liberee
static int compteurLeak = 0; // +1 pour malloc, -1 pour free


// renvoie l'adresse du sommet de la position demandee
static struct sSommet** cherchePsuivant(tPolygone Poly, int position) //va parcourir tout le polygone jusqu a l adresse de la position choisi
{
    struct sSommet ** pSuivant;//on cree un pointeur de pointeur
    
    if ( position > PolygoneNbSommets(Poly) || position < 0) //verification que la position position existe bien
    {
        printf("Position interdite %d\n", position);
        return NULL;
    }
    
    pSuivant = &(Poly->PremierSommet); //on recuepre la premiere adresse

    for (int i = 0; i != position; i++)//on parcourt les differentes adresses du poly jusqu a l adresse de position
    {
        pSuivant = &((*pSuivant)->pSuivant); 
    }

    return pSuivant; //renvoie l adresse de la position
}




tPolygone PolygoneCreer(void)
{
    tPolygone polygone; //on cree une variable de type tPolygone
    polygone=malloc(sizeof(struct sPolygone)); // on alloue une place memoire de la taille de la structure sPolygone
    if (polygone == NULL) //on verifie que la zone memoire a bien ete alloue
    {
        printf("erreur malloc dans PolygoneCreer\n");
        return NULL;
    }
    compteurLeak++;//+1 car une zone memoire a ete alloue
    polygone->NbSommets=0; //on initialise le nombre de sommet à 0 car on renvoie un polygone vide
    polygone->PremierSommet=NULL; //le premier sommet vaut NULL car il est vide donc il n'y a pas l'adresse du polygone suivant
    return polygone;
}

int PolygoneNbSommets(tPolygone Poly)
{
    return Poly->NbSommets;
}

void PolygoneAjouterSommetEnFin(int x, int y, tPolygone Poly)
{
   PolygoneAjouterSommetEnIeme(x, y, PolygoneNbSommets(Poly), Poly); //on appelle la fonction AjouterSommetEnIeme avec les positions donnee en parametre
}

void PolygoneAjouterSommetEnDebut(int x, int y, tPolygone Poly)
{
   PolygoneAjouterSommetEnIeme(x, y, 0, Poly); //on appelle la fonction AjouterSommetEnIeme avec les positions donnee en parametre
}

void PolygoneAjouterSommetEnIeme(int x, int y, int i, tPolygone Poly)
{
    struct sSommet **pSuivant,*pSauvegarde; //création d'un pointeur pSuivant, de type sSommet afin de parcourir et ajouter le sommet a la Ieme position
    
    pSuivant =  cherchePsuivant( Poly, i); //il stocke l adresse de la position position
    if (pSuivant == NULL) //on verifie que pSuivant a bien recu une adresse
    {
        printf("erreur cherchePsuivant dans PolygoneAjouterSommetEnIeme\n");
        return;
    }

    pSauvegarde=malloc(sizeof(struct sSommet));//on alloue la memoire pour le sommet qui va etre ajouter
    if (pSauvegarde == NULL)
    {
        printf("erreur malloc dans PolygoneAjouterSommetEnIeme\n");
        return;
    }
    compteurLeak++;//compteur plus un car on a fait un malloc


    pSauvegarde->x = x;//on ajoute le sommet x
    pSauvegarde->y = y;//et y
    pSauvegarde->pSuivant = *pSuivant; //on pointe le nouveau sommet vers l'adresse que l ancienne position pointee
    *pSuivant = pSauvegarde; //l adresse  avant le nouveau polygone pointe sur l adresse de ce nouveau polygone
    Poly->NbSommets++; //on vient d'ajouter un sommet donc son nombre augmente
}

void PolygoneAfficher(tPolygone Poly)
{
    int nb_sommets=PolygoneNbSommets(Poly); //nb_sommets corresponds au nombre de sommets du polygone 
    struct sSommet * pSuivant; //création d'un pointeur de type sSommet afin de parcourir les différentes adresses et pouvoir effectuer l affichage
    
    pSuivant = Poly->PremierSommet; //il pointe vers le premier sommet du polygone donner en paramètre
    printf("%d\n",nb_sommets); //affiche le nombre de sommet
    while( pSuivant != NULL)//tant qu on est pas arriver au dernier sommet
    {    
        printf("%d %d \n",pSuivant->x,pSuivant->y); //affiche la coordonné x et la coordonné y
        pSuivant = pSuivant->pSuivant; //va permettre de passer à l'adresse suivante pour afficher les coordonnées de tout les points
    }
}

void PolygoneSommetIeme(tPolygone Poly, int i, int *px, int *py)
{
    struct sSommet ** pSuivant; //création d'un pointeur de type sSommet afin de parcourir les différentes adresses

    
    pSuivant =  cherchePsuivant( Poly, i); //va chercher l'adresse du polygone pour renvoyer ses coordonnees x et y
    if (pSuivant == NULL)//on verifie que pSuivant a bien recu une adresse
    {
        printf("erreur cherchePsuivant dans PolygoneSommetIeme\n");
        return;
    }

    *px=(*pSuivant)->x; // on associe a *px l'adresse de la coordonnee x du polygone poly
    *py=(*pSuivant)->y; // on associe a *py l'adresse de la coordonnee y du polygone poly
}

void PolygoneSommetSupprimerIeme(int i, tPolygone Poly) 
{
    struct sSommet ** pSuivant, *pAsupprimer; //création d'un pointeur de type sSommet afin de parcourir et stocker l adresse du sommet a supprimer et l'autre pour liberer m'adresse de celui qui va être supprimer
    //pAsupprimer va stocker l adresse qui va etre supprimer pour ensuite la liberer

    if (Poly->NbSommets==0)//si absence de sommet rien ne peut etre supprimer
    {
        printf("PolygonneSommetSupprimerIeme, aucun sommet dans le polygonne donne");
        return;
    }
   

    pSuivant =  cherchePsuivant( Poly, i); //contient l'adresse du bloc à supprimer
    if (pSuivant == NULL)
    {
        printf("erreur cherche pSuivant dans PolygonneSommetSupprimerIeme");
        return;
    }

    pAsupprimer = *pSuivant; //sauvegarde de l'adresse à liberer
    *pSuivant = (*pSuivant)->pSuivant; //le pointeur de i-1 va pointer sur le truc x y de i+1 
    Poly->NbSommets--; // car on vient de supprimer un sommet
    free(pAsupprimer); //liberation de l adresse
    compteurLeak--; //on vient de faire un free donc -1
}



void PolygoneLiberer(tPolygone Poly)
{
    struct sSommet ** pSuivant; //creation d'un pointeur de type sSommet afin de parcourir toutes les adressses a supprimer
    for (int i = Poly->NbSommets-1; i>=0; i--)
    {
        pSuivant = cherchePsuivant(Poly, i); //va chercher la derniere adresse des sommets car i vaut le NbSommets-1 
        if (*pSuivant != NULL) //on verifie que l adresse existe
        {
            //printf("free sommet %p\n", *pSuivant);
            free(*pSuivant); //on libere l adresse de la structure sommet
            compteurLeak--; //on vient de faire une liberation donc -1
        }
    }
    free(Poly); //on libere le poly
    compteurLeak--; //on vient de faire une liberation donc -1
}

tPolygone PolygoneLiref(FILE *f)
{
    tPolygone Poly; //on creer le polygone qui va etre retourner
    int nb_sommets, x, y, verification; //verification va servir a verifier qu on recupere le bon nombre d'entier, nb_sommets va stocker le nombre de sommets et x et y vont stocker les coorodonnees x et y


    Poly=PolygoneCreer(); //on creer un polygone vide
    verification = fscanf(f,"%d",&nb_sommets); //on recupere le nombre de sommet

    if (verification != 1)
    {
        printf("Erreur scanf obtenue:%d attendue:1\n", verification);
        return NULL;
    }

    for (int i = 0; i <nb_sommets; i++) //on fait nombre de sommet fois la boucle pour recuperer tout les sommets
    {
        verification = fscanf(f, "%d%d", &x, &y); //on recupere les coordonnees x et y
        if (verification != 2)//on verifie qu on en a bien recuperer 2
        {
            printf("Erreur scanf obtenue:%d attendue:2\n", verification);
            return NULL;
        }
        PolygoneAjouterSommetEnFin(x, y, Poly); //on ajoute les polygones un a un
    }
    return Poly; //on retourne le polygone
}

void PolygoneEcriref(tPolygone Poly, FILE *f)
{
    int nb_sommets,compteur=0; //compteur va servir pour faire la boucle 

    nb_sommets=PolygoneNbSommets(Poly); //recupere le nombre de sommet du polygone
    
    fprintf(f,"%d",nb_sommets); //ecrit le nombre sommet dans le fichier de texte
    fputc('\n',f); //met un retour à la ligne

    struct sSommet * pSuivant; //création d'un pointeur de type sSommet afin de parcourir les differents polygonnes
    
    pSuivant = Poly->PremierSommet; //il pointe vers le premier sommet du polygone donner en parametre
    
    while(compteur<nb_sommets) //on va faire nombre_sommets fois la boucle pour ecrire toutes les coordonnees x et y
    {    
        fprintf(f,"%d ",pSuivant->x); //ecrit la coordonne x dans le fichier texte
        fprintf(f,"%d",pSuivant->y);  //ecrit la coordonne x dans le fichier texte
        fprintf(f,"\n"); //met un retour à la ligne
        pSuivant = pSuivant->pSuivant;// va permettre de passer à l'adresse suivante pour afficher les coordonnées de tout les points
        compteur++; //pour aller de 0 a nombre_sommets-1
    }
    
}

void PolygoneEcrireSvg(tPolygone Poly, tStyle *pStyle, FILE *IdFichSVG)
{
    int x,y; //pour recuperer les sommets x et y
    int Nb_sommets=PolygoneNbSommets(Poly); 

    float *tab_x =  malloc(Nb_sommets*sizeof(float));
    float *tab_y = malloc(Nb_sommets*sizeof(float));

    compteurLeak++;//car on a fait un malloc
    compteurLeak++;//car on a fait un malloc

    for(int i=0;i<Nb_sommets;i++)
    {
        PolygoneSommetIeme(Poly,  i,  &x, &y);
        tab_x[i]=x; //stocke la coordonnee x dans le tableau  
        tab_y[i]=y; //stocke la coordonne y dans le tableau 
    }
    
    SvgEcrirePolygone(IdFichSVG, tab_x, tab_y, Nb_sommets, pStyle); //ecrit les polygones avec leur coordonnees x et y dans le fichier svg avec le style pStyle

    free(tab_x); 
    free(tab_y);
    compteurLeak--; //car on a liberer
    compteurLeak--; //car on a liberer
}