#ifndef POLY_H
#define POLY_H
#include "svg.h"

/*typedef struct sSommet*/
typedef struct sPolygone * tPolygone ;


/*crée un polygone vide */
extern tPolygone PolygoneCreer(void); 

/*retourne le nombre de sommets de Poly */
extern int PolygoneNbSommets(tPolygone Poly); 

/*ajoute un sommet de coordonnées ( x , y ) à la fin de Poly */
extern void PolygoneAjouterSommetEnFin(int x, int y, tPolygone Poly); 

/*ajoute un sommet de coordonnées ( x , y ) au début de Poly */
extern void PolygoneAjouterSommetEnDebut(int x, int y, tPolygone Poly); 

/*ajoute un sommet de coordonnées ( x , y ) à la i e position de Poly (la position d’insertion est comprise entre 0 et le nombre de
sommets du polygone, 0 signifiant un ajout au début et le nombre de sommets signifiant un ajout à la fin) */
extern void PolygoneAjouterSommetEnIeme(int x, int y, int i, tPolygone Poly);

/*affiche à l’écran les coordonnées des sommets du polygone à n sommets Poly sous la forme :
n
x1␣y1
x2␣y2
...
xn␣yn
Dans le cas du triangle de l’exemple précédent, l’affichage obtenu doit être :
3
1␣1
2␣1
1␣2*/
extern void PolygoneAfficher(tPolygone Poly); 

/*délivre en sortie (par l’intermédiaire de px et de py ) les coordonnées du sommet qui se trouve à la i e position de Poly (la
position est comprise entre 0 et le nombre de sommets moins un)*/
extern void PolygoneSommetIeme(tPolygone Poly, int i, int *px, int *py); 

/*supprime le sommet qui se trouve à la i e position de Poly (la position est comprise entre 0 et le nombre de sommets moins un) */
extern void PolygoneSommetSupprimerIeme(int i, tPolygone Poly);

/*libère la mémoire occupée par le polygone Poly ;*/
extern void PolygoneLiberer(tPolygone Poly); 

/*lit dans le fichier de texte d’identificateur f les coordonnées des sommets d’un polygone et retourne le polygone, cette fonction
suppose que le polygone est décrit dans le fichier selon le même format que celui de la fonction PolygoneAfficher*/
extern tPolygone PolygoneLiref(FILE *f); 

/*: écrit dans le fichier de texte d’identificateur f les coordonnées des sommets du polygone Poly sous le même format que celui de la
fonction PolygoneAfficher*/
extern void PolygoneEcriref(tPolygone Poly, FILE *f); 

/*écrit le polygone Poly dans le fichier au format SVG d’identificateur IdFichSVG avec le style d’adresse pStyle (cf. les explications
dans le fichier svg.h ainsi que dans la section 2.2.2 ci-dessous) attention, dans la fonction SvgEcrirePolygone , le paramètre x
correspond aux indices des colonnes et le paramètre y aux indices des lignes.*/
extern void PolygoneEcrireSvg(tPolygone Poly, tStyle *pStyle, FILE *IdFichSVG);


#endif 