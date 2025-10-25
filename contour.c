#include <stdio.h>
#include "polygone.h"
#include "contour.h"



int ContourEtiquettes(char NomFichEtiquettes[], unsigned char Etiquettes[]) 
{
    tImage Im;
    tMatrice niveau_gris;
    int index,nb_regions=0;
    unsigned char Etiquettes_remplacant[256]={0};//tableau qui va permettre d enregistrer la presence des etiquettes

    
    Im=ImLire(NomFichEtiquettes);//on recupere l image du fichier texte
    if (Im==NULL) //on verifie qu elle a bien ete recuperer
    {
        return 0;
    }

    niveau_gris=ImNivGris(Im);//on recupere le niveau de gris

    for(int i=0;i<ImNbLig(Im);i++) //enregistre dans le tableau le nombre de fois que l'on rencontre une etiquette differente de 0
    {
        for(int j = 0; j<ImNbCol(Im); j++)
        {
            if (niveau_gris[i][j]!=0)
            {
                index=niveau_gris[i][j]; //recupere la valeur de l etiquette rencontre
                Etiquettes_remplacant[index]++; //on ajoute plus 1 au tableau de l indice de le etiquette
            }
        }
    }

    for(int i=1;i<256;i++) //recherche dans le tableau Etiquettes_remplacant toutes les etiquettes trouvées et les mets dans le tableau Etiquettes et compte leur nombre avec nb_regions
    {
        if (Etiquettes_remplacant[i]!=0)
        {
            
            Etiquettes[nb_regions++]=i;
            
        }
    }
    ImLiberer(&Im);//on libere l image
    return nb_regions;//nb_regions a donc le nombre de fois qu on a ajoutee une etiquette
}

tPolygone ContourSuivi(tImage Im, unsigned char Etiquette)
{
    tPolygone Poly=PolygoneCreer();
    tMatrice niveau_gris=ImNivGris(Im);
    int loop=0, depart_x, depart_y, ligne,colonne, x1, x2, y1, y2;
    
    //Gauche vers Droite (GD), Droite vers Gauche(DG), Haut vers Bas(HB), Bas vers Haut(BH)
    enum edirection{ GD, DG, HB, BH }; 
    enum edirection direction;
    
    depart_x=-1; //pour enregistre les coordonnées de la premières etiquettes qu'on vient de trouver
    depart_y=-1;
       
    
    for (int i=0;i<ImNbLig(Im);i++) //pour chercher la première couleur
    {
        for (int j=0;j<ImNbCol(Im);j++)
        {
            if (niveau_gris[i][j]==Etiquette)//presence de etiquette 
            {
               
                PolygoneAjouterSommetEnDebut( j,i,  Poly); //on ajouter ses coordonnées dans le polygone
                depart_x=i; //on enregistre les coordonnées de la premières etiquettes qu'on vient de trouver
                depart_y=j;
                
                i=ImNbLig(Im); //on stoppe la bocle for
                j=ImNbCol(Im);
                direction=BH; //c est la direction qui va etre effectue car quand on vient de trouver une etiquette on tourne vers la gauche
            }
        }
    }

    if (depart_x==-1) //si on a trouve aucune etiquette
    {
        return NULL;
    }

    ligne=depart_x;
    colonne=depart_y;//on stocke les coordonnées de depart pour pouvoir se deplacer

    while (loop==0)
    {
        /*
        ancienne | HB      |    BH    |   GD      |  DG
        position |
        ------------------------------------------------------
        action   | Ligne++ | Ligne -- | colonne++ |colonne --
        -----------------------------------------------------
        etiquette| GD      | DG       |  BH       |HB
        présente |         |          |           |
        ------------------------------------------------------
        etiquette| DG      | GD       | HB        |BH
        absente  |         |          |           |
        -----------------------------------------------------
        
        
        */

        if (direction == GD)// ici on va effectuer les changements de direction selon si il y avait une etiquette presente ou non sur la case
        {
            colonne++;
        }
        else if (direction == DG)
        {
            colonne--;
        }
        else if (direction == BH)
        {
            ligne--;
        }
        else if (direction == HB )
        {
            ligne++;
        }

        if (ligne==depart_x && colonne==depart_y) //on verifie que l on est pas arrive a la case de depart
        {
            loop=1;
        }
        

        else if (niveau_gris[ligne][colonne]==Etiquette) //si il y a une etiquette
        {
            PolygoneAjouterSommetEnFin( colonne, ligne,  Poly); //on vient de trouver une nouvelle etiquette donc on la sauvegarde

            if (direction == GD)// ici on va donner la nouvelle direction selon l'ancienne 
            {
                direction = BH;
            }
            else if (direction == DG)
            {
                direction = HB;
            }
            else  if (direction == BH)
            {
                direction = DG;
            }
            else if (direction == HB )
            {
                direction = GD;
            }

        }

        else //si il n'y  a pas l'etiquette qu'on cherche, les mouvements vont etre different que si on venait de la trouver
        {
            if (direction == GD)// ici on va donner la nouvelle direction selon l'ancienne
            {
                direction = HB;
            }
            else if (direction == DG)
            {
                direction = BH;
            }
            else if (direction == BH)
            {
                direction = GD;
            }
            else if (direction == HB )
            {
                direction = DG;
            }   
        }
    }

    //on va suprimer tous les doublons du polygone
    for (int i=0;i<PolygoneNbSommets(Poly)-1;i++)
    {
        PolygoneSommetIeme(Poly, i, &x1, &y1);
        PolygoneSommetIeme(Poly, i+1, &x2, &y2); //on recupere les coordonnees

        if (x1==x2) //on verifie que les x sont differents
        {
            if (y1==y2) //on verifie que les y sont differents
            {
                PolygoneSommetSupprimerIeme(i,Poly);
            }
        }
    }

    return Poly;
}

void ContourExtraire(char NomFichEtiquettes[], unsigned char Etiquette[],int NbRegions, char NomFichContours[])
{
    FILE *f_ecriture;
    tPolygone Poly;
    tImage Im;

    
    Im=ImLire(NomFichEtiquettes);//on stocke l image du fichier qui va etre copier
    if (Im==NULL) //on verifie que la lecture c est bien passe
    {
        return;
    }

    f_ecriture=fopen(NomFichContours,"wt");//on ouvre le fichier dans lequel on doit ecrire

    if (f_ecriture == NULL)//on verifie que l ouverture c est bien passe
    {
        printf("problème d'ouverture de fichier dans ContourExtraire\n");
        return;
    }

    fprintf(f_ecriture,"%d \n",NbRegions); //met le nombre region dans le fichier

    for (int i=0;i<NbRegions;i++)
    {
        Poly=ContourSuivi(Im,Etiquette[i]);//effctue le contour d une region d etiquette de l image Im et renvoie sous forme d epolygone
        if (Poly==NULL)//verifie qu un polygone a bien etait renvoyer
        {
            printf("probleme ContourExtrait creation ContourSuivis\n");
            return;
        }

        PolygoneEcriref(Poly, f_ecriture);//ecrit les coordonnees du polygone qui a ete renvoyer par Poly dans  dans le fichier texte  
        PolygoneLiberer(Poly); //liberation du polygone
    }
    ImLiberer(&Im);//on libere l image
    fclose(f_ecriture);//on ferme le fichier texte
}

void ContourEcrireSurImageSvg(char NomFichContours[], char NomFichImage[],int NbCol, int NbLig, tStyle *pStyle, char NomFichSVG[])
{
    FILE *f_svg,*f_lecture;
    int Nb_region;
    tPolygone Poly;

    f_svg=SvgCreer(NomFichSVG,NbCol,NbLig);//on creer un fichier svg
    if (f_svg==NULL) //on verifie qu il a bien ete creer
    {
        printf("Probleme SvgCreer ContourEcrireSurImageSvg");
        return;
    }

    SvgEcrireImage(f_svg, NomFichImage, NbCol, NbLig);//ecrit l image dans le fichier svg qu on a creer
    
    f_lecture=fopen(NomFichContours,"rt");//on ouvre le fichier en mode lecture
    if (f_lecture==NULL)//on verifie que l'ouverture a bien fonctionner
    {
        printf("Probleme fopen ContourEcrireSurImageSvg");
        return;
    }

    fscanf(f_lecture,"%d",&Nb_region); //on stocke dans Nb_regions le nombres de regions du fichier texte

    for (int i=0;i<Nb_region;i++)
    {
        Poly=PolygoneLiref(f_lecture); //on lit chaque polygone qu il  y a dans le fichier 
        PolygoneEcrireSvg(Poly,pStyle,f_svg); //on ecrit le polygone dans le fichier svg
        PolygoneLiberer(Poly);//on libere le polygone
    }

    fclose(f_lecture); //on ferme le fichier texte
    SvgFermer(f_svg); //on ferme le fichier svg
}