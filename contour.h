#ifndef CONTOUR_H
#define CONTOUR_H
#include "polygone.h"
#include "image.h"


/*extrait les étiquettes des régions d’une image d’étiquettes stockée dans un fichier au format PGM de nom NomFichEtiquettes,
les stocke dans le tableau Etiquettes et retourne le nombre d’étiquettes trouvées (l’étiquette 0 du fond de l’image n’est pas
considérée ici) ; par exemple, pour le fichier im2.pgm de l’exemple ci-dessus, cette fonction doit mettre les valeurs 255 et 127
dans le tableau des étiquettes et retourner 2.*/
extern int ContourEtiquettes(char NomFichEtiquettes[], unsigned char Etiquettes[]) ;

/*effectue, dans l’image d’étiquettes Im, le suivi du contour d’une région d’étiquette Etiquette et retourne les pixels du
contour de la région sous la forme d’un polygone ; ce suivi doit être réalisé par l’algorithme de la tortue de Papert qui consiste,
pour la tortue qui se déplace sur le plan de l’image, à:
-commencer avec le premier pixel de la région recherchée rencontré lors d’un parcours de l’image ligne par ligne (balayage TV) ;
-si le pixel courant est dans la région (son niveau de gris vaut l’étiquette considérée), marquer ce pixel comme faisant partie du 
contour et se déplacer d’un pixel vers la gauche ;
-si le pixel courant est à l’extérieur de la région, se déplacer d’un pixel vers la droite ;
- s’arrêter si le pixel courant est celui du départ ;
- parcourir la liste des coordonnées des pixels trouvés et éliminer les répétitions (doublons) dues aux boucles dans le parcours. */
extern tPolygone ContourSuivi(tImage Im, unsigned char Etiquette);


/*localise les contours des régions, dont les NbRegions étiquettes sont stockées dans le tableau Etiquette, dans l’image d’étiquettes stockée 
dans le fichier au format PGM NomFichEtiquettes et écrit leurs coordonnées dans le fichier de texte NomFichContours . Le format du fichier
résultat doit être le suivant :
NbRegions
NbSommetsRegion1
x1␣y1
x2␣y2
...
NbSommetsRegion2
x1␣y1
x2␣y2
...*/
extern void ContourExtraire(char NomFichEtiquettes[], unsigned char Etiquette[], int NbRegions, char NomFichContours[]);


/*écrit un ensemble de contours stocké dans le fichier NomFichContours sur une image stockée au format PNG dans le fichier NomFichImage,
de largeur NbCol et de hauteur NbLig , avec le style d’adresse pStyle, dans le fichier au format SVG NomFichSVG .*/
extern void ContourEcrireSurImageSvg(char NomFichContours[], char NomFichImage[],int NbCol, int NbLig, tStyle *pStyle, char NomFichSVG[]);


#endif 