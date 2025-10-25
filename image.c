#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "image.h"


struct sImage
{
    int NbLig ; // Nombre de lignes de l image
    int NbCol ; // Nombre de colonnes de l image
    tMatrice NivGris ; // Matrice des niveaux de gris de l image
} ;



tImage ImAllouer(int NbLignes, int NbColonnes)
{
    tImage image; //image doit prendre comme valeur le nb de colonnes, de lignes et le niveau de gris
  
    image = (tImage)malloc(sizeof(struct sImage)); 
    if (image==NULL) //verifiaction de l allocation
    {
        return NULL;
    }
    
    image->NbCol = NbColonnes; //on associe le nombre de colonne
    image->NbLig = NbLignes; //on associe le nombre de ligne
    image->NivGris = MatAllouer(NbLignes, NbColonnes); //on alloue une matrice de NbLignes lignes et NbColonnes Colonnes pour le niveau de gris

    return image; //on retourne l image qu on vient de creer
}

void ImLiberer(tImage *pIm)
{
    tImage pIm1 = *pIm;
    tMatrice pMat = ImNivGris(pIm1);

    MatLiberer(&pMat, ImNbLig( pIm1),ImNbCol( pIm1));//on libere d abord la matrice qui stocke le niveau de gris
   
    free(pIm1);//on libere l image
    *pIm = 0;

}

int ImNbLig(tImage Im)
{
    return Im->NbLig;
}

int ImNbCol(tImage Im)
{
    return Im->NbCol;
}

tMatrice ImNivGris(tImage Im)
{
    return Im->NivGris;
}

tImage ImLire(char NomFichier[]) 
{
    int nb_ligne=0,nb_colonnes=0,niv_gris,val;
    char p[3];
    tImage Image_niveau_gris;
    FILE *id_fich;

    id_fich=fopen(NomFichier,"rt"); //on ouvre le fichier texte en mode lecture

    if ( id_fich==NULL)//on verifie que l ouverture a bien fonctionne
        return NULL;

    fscanf(id_fich,"%2s",p);//on recupere le type de pgm de l image

    if ((p[0]!='P') && (p[1]!='2')) //on verifie que c est bien le type de pgm que l on attend
    {
        if (p[1]!='5')
        {
            return NULL;
        }
    }

    fscanf(id_fich,"%d",&nb_colonnes);//on recupere du fichier texte le nombre de colonne et on le stocke 
    fscanf(id_fich,"%d",&nb_ligne); //on recupere du fichier texte le nombre de ligne et on le stocke 
    fscanf(id_fich,"%d",&niv_gris); //on recupere du fichier texte le niveau de gris et on le stocke 
    Image_niveau_gris = ImAllouer(nb_ligne,nb_colonnes); //on alloue une image

    long position;
    
    if (p[1]=='5') //si c est un fichier binaire
    {
        position=ftell(id_fich);//Mémorisation de la position courante
        
        fclose(id_fich);
        id_fich=fopen(NomFichier,"rb"); //on le re ouvre en mode lecture de fichier binaire
        fseek(id_fich,position+1,SEEK_SET); //Retour à la position mémorisée , il y a un +1 pour pas prendre le retour à la ligne

        for (int i=0;i<nb_ligne;i++)//on parcours toute les lignes
        {
            fread(Image_niveau_gris->NivGris[i], sizeof(unsigned char), nb_colonnes, id_fich); //on lit ligne par ligne le fichier et on le stocke dans la matrice  de niveau de gris   
        }
    }

    else if (p[1]=='2')//si c est un fichier pgm texte
    {
        for (int i=0;i<nb_ligne;i++) //on va chercher les valeurs une a une
        {
            for (int j=0;j<nb_colonnes;j++) 
            {
                fscanf(id_fich,"%d",&val);//on recupere la valeur
                val = round(255.0*val/niv_gris); //on fait le calcul pour la mettre sur 255
                Image_niveau_gris->NivGris[i][j]=val; //et on la stocke dans la matrice du niveau de gris
            }
        }
    }

    fclose(id_fich);
    return Image_niveau_gris;
}

void ImEcrire(tImage Im, char NomFichier[])
{
    FILE *id_fich;
    int nb_colonnes,nb_lignes;

    nb_lignes=ImNbLig(Im); //récupère le nombre de ligne de l'image de base pour mettre le même nombre dans nomfichier
    nb_colonnes=ImNbCol(Im); //pareil que nb_lignes mais avec les colonnes
    id_fich=fopen(NomFichier,"wt"); //ouvre le fichier en mode écriture

    fputs("P2 \n",id_fich); //met P2 et un séparateur de texte (\n) dans le fichier texte

    fprintf(id_fich,"%d",nb_colonnes); //met le nombre de colonnes dans le fichier texte
    fputc(' ',id_fich); //met un séparateur de texte
    fprintf(id_fich,"%d",nb_lignes); //met le nombre de lignes dans le fichier texte
    fputc('\n',id_fich); //met un séparateur de texte


    fprintf(id_fich,"%d\n",255); //va mettre le niveau de gris dans le fichier texte

    for (int i=0;i<nb_lignes;i++)
    {
        for (int j=0;j<nb_colonnes;j++)
        {
            fprintf(id_fich,"%d",Im->NivGris[i][j]); //on insere les valeurs une a une fans le fichier texte
            if (j!=nb_colonnes-1)
            {
                fprintf(id_fich," ");
            }
        }
        fprintf(id_fich,"\n");//met un retour a la ligne
    }

    fclose(id_fich);
}

void ImEcrireBin(tImage Im, char NomFichier[])
{
    FILE *id_fich;
    int nb_colonnes,nb_lignes;

    nb_lignes=ImNbLig(Im); //récupère le nombre de ligne de l image de base pour mettre le meme nombre dans le fichier texte
    nb_colonnes=ImNbCol(Im); //pareil que nb_lignes mais avec les colonnes
    id_fich=fopen(NomFichier,"wt"); //ouvre le fichier texte en mode écriture
    if (id_fich==NULL)//on verifie que l ouverture du fichier a bien fonctionner
    {
        printf("ImEcrireBin id_fich fopen erreur");
        return;
    }

    fputs("P5 \n",id_fich); //met P5 et un séparateur de texte 

    fprintf(id_fich,"%d",nb_colonnes); //met le nombre de colonnes dans le fichier texte
    fputc(' ',id_fich); //met un séparateur de texte
    fprintf(id_fich,"%d",nb_lignes); //met le nombre de lignes dans le fichier texte
    fputc('\n',id_fich); //met un séparateur de texte
    fprintf(id_fich,"%d\n",255); //va mettre le niveau de gris dans le fichier texte
    
    fclose(id_fich); //c est un fichier binaire donc il faut le fermer pour l ouvrir en mode binaire
    id_fich=fopen(NomFichier,"ab"); //pour mettre les informatios en fin du fichier

    for (int i=0;i<nb_lignes;i++)
    {
       
        fwrite(Im->NivGris[i],sizeof(unsigned char),nb_colonnes,id_fich); //ecris ligne par ligne les informations et les range dans le fichier
        
    }

    
    fclose(id_fich);//fermeture du fichier
}