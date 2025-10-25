#include <stdio.h>
#include "region.h"




tImage RegionDetection(tImage Im, unsigned char Seuil) 
{
    tImage Im_resultat; //on cree l image qu on va renvoyer
    tMatrice niveau_gris_Im, niveau_gris_Im_resultat;  //on les cree pour stocker les niveaux de gris et faire le changement de pixel
   

    niveau_gris_Im=ImNivGris(Im); //on recupere la matrice de niveau de gris de Im
    
    Im_resultat=ImAllouer(ImNbLig(Im),ImNbCol(Im)); //on alloue une image pour l'image qu'on va renvoyer
    
    if (Im_resultat==NULL) //on verifie que l'allocation c'est bien passé
    {
        printf("erreur RegionDetection ImAllouer Im_resultat");
        return NULL;
    }

    niveau_gris_Im_resultat=ImNivGris(Im_resultat); //on recupere la matrice de niveau de gris de Im_resultat
    
    for (int i=0;i<ImNbLig(Im);i++) //on va verifier si les pixels sont sup ou inf au seuil et mettre en consequence 0 ou 255 dans la nouvelle image
    {
        for (int j=0;j<ImNbCol(Im);j++)
        {
            if (niveau_gris_Im[i][j]<Seuil)
            {
                niveau_gris_Im_resultat[i][j]=0; //pixels du fond (=0) sont ceux dont le niveau de gris dans l’image initiale Im est strictement inférieur à Seuil
            }
            else 
            {
                niveau_gris_Im_resultat[i][j]=255; //les autres sont ceux qui appartiennent aux objets et qui sont superieurs aux Seuil (donc =255) 
            }

        }
    }
    return Im_resultat;//on retourne la nouvelle image avec les pixels egaux a 0 ou 255
}

unsigned char RegionAjoutEtiquette(unsigned char Equivalence[], int *pNbEtiquettes)
{
    int nb_etiquettes=*pNbEtiquettes; //va permettre de renvoyer la nouvelle etiquette ajoute
    Equivalence[nb_etiquettes]=nb_etiquettes; //on la rajouter dans le tableau a son indice
    *pNbEtiquettes=*pNbEtiquettes+1; //le nombre d'etiquette augmente de 1 car on en a rajouter une
    return nb_etiquettes; // on retourne l'etiquette qu'on vient d'ajouter
}

unsigned char RegionEtiquetteReference(unsigned char Etiquette,unsigned char Equivalence[])
{
    while (Equivalence[Etiquette]!=Etiquette) //va parcourir toutes les etiquettes jusqu'a trouver celle "identique" a son indice
    {
        Etiquette=Equivalence[Etiquette];
    }
    return Equivalence[Etiquette]; //retourne la reference de l'etiquette trouve
}

void RegionEtiquettesEquivalentes(unsigned char Etiquette1, unsigned char Etiquette2, unsigned char Equivalence[])
{
    int Ref1, Ref2;
    Ref1=RegionEtiquetteReference(Etiquette1,Equivalence); //va chercher la reference de Ref1
    Ref2=RegionEtiquetteReference(Etiquette2,Equivalence); //va chercher la reference de Ref2
    Equivalence[Ref2]=Ref1; //donne une nouvelle reference a l'etiquette Ref2
}

tImage RegionEtiquetage(tImage ImRegions)
{
    tMatrice niveau_gris_Im2,niveau_gris_ImRegions;//pour recuperer le niveau de gris et pouvoir y mettre les regions
    tImage Im2; //l'image qu'on va renvoyer
    int Nb_etiquettes=0,reference; //pour compter le nombre d'etiquette et stocker les reference si necessaire
    unsigned char Equivalence[256]={0}; //pour pouvoir rajouter les etiquettes

    Im2=ImAllouer(ImNbLig(ImRegions),ImNbCol(ImRegions));
    

    if (Im2==NULL) //on verifie que l'allocation c'est bien passé
    {
        printf("erreur RegionEtiquetage Im2 ImAllouer");
        return NULL;
    }

    niveau_gris_ImRegions=ImNivGris(ImRegions); //on recupere les niveaux de gris pour pouvoir faire le changement
    niveau_gris_Im2=ImNivGris(Im2);

    RegionAjoutEtiquette( Equivalence, &Nb_etiquettes);

    //premiers parcours pour donner la première image
    for (int i=0;i<ImNbLig(ImRegions);i++)
    {
        for (int j=0;j<ImNbCol(ImRegions);j++)
        {
            if (niveau_gris_ImRegions[i][j]!=0)
            {
                
                if (niveau_gris_ImRegions[i-1][j]!=0) //on regarde si le voisin du dessus a une etiquette
                {
                    reference=RegionEtiquetteReference(niveau_gris_Im2[i-1][j], Equivalence);
                    niveau_gris_Im2[i][j]=reference; //affectation a ce pixel
                }
                else if (niveau_gris_ImRegions[i][j-1]!=0) //on regarde si le voisin de gauche a une etiquette;
                {
                    reference=RegionEtiquetteReference(niveau_gris_Im2[i][j-1], Equivalence);
                    niveau_gris_Im2[i][j]=reference; //affectation a ce pixel

                }
                else if (niveau_gris_ImRegions[i-1][j]==0 && niveau_gris_ImRegions[i][j-1]==0) //si le pixel courant n a pas de voisin deja etiquete, creer une nouvelle etiquette et l’affecter a ce pixel
                {
                    
                    reference=RegionAjoutEtiquette( Equivalence, &Nb_etiquettes); //creer une nouvelle etiquette
                    niveau_gris_Im2[i][j]=reference; //affectation a ce pixel
                }
            }
            else
            {
                niveau_gris_Im2[i][j]=0;//on initialise les  pixels à zero si le pixel dans ImRegions est egal a 0
            }
        }

    }
        
    int boucle=0; //va servir de compteur pour la boucle while
    //on fait un deuxieme parcours pou la deuxieme image
    while(boucle<(ImNbLig(ImRegions)-1)*(ImNbCol(ImRegions)-1))
    {
        for (int i=1;i<ImNbLig(ImRegions);i++) //on va aller cree les premieres etiquettes et regarder si elles ont ou non des voisins
        {
            for (int j=1;j<ImNbCol(ImRegions);j++)
            {
            
                if (niveau_gris_Im2[i][j]!=0) //si il y a une etiquette
                {
                    if (niveau_gris_Im2[i-1][j]!=0 && niveau_gris_Im2[i-1][j]!=niveau_gris_Im2[i][j])//si le voisin du dessus a une etiquette et qu elle est differente de celle a la position i,j
                    {
                        RegionEtiquettesEquivalentes(niveau_gris_Im2[i-1][j],niveau_gris_Im2[i][j],  Equivalence);//l etiquette du dessu est forcement plus petit que celle de la position i j donc l etiquette de la position i j prend la reference de l etiquette au dessu d elle
                        reference=RegionEtiquetteReference(niveau_gris_Im2[i-1][j], Equivalence);
                        niveau_gris_Im2[i][j]=reference; 
                    }
                    else if (niveau_gris_Im2[i][j-1]!=0 && niveau_gris_Im2[i][j-1]!=niveau_gris_Im2[i][j]) //si le voisin a gauche a une etiquette et qu elle est differente de celle a la position i,j
                    {
        
                        RegionEtiquettesEquivalentes(niveau_gris_Im2[i][j],niveau_gris_Im2[i][j-1], Equivalence); //l etiquette de reference est celle de la position i, j
                        reference=RegionEtiquetteReference(niveau_gris_Im2[i][j], Equivalence);
                        niveau_gris_Im2[i][j-1]=reference; 
                        //niveau_gris_Im2[i][j]=reference;    ca donne la mmee chose c est utile?
                    }
                    
                }
                else
                {
                    boucle++; //si la boucle n est pas superieur a (ImNbLig(ImRegions)-1)*(ImNbCol(ImRegions)-1) alors c est qu il y a eu une modification dans les etiquettes donc il faut encore faire un passage pour verifier que toutes les etiquettes d une regions ont la meme etiquette
                }
                
            
            }
        }
    }
    return Im2;// on retourne la nouvelle image avec les regions bien etiquete
}
