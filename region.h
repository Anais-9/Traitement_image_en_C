#ifndef REG_H
#define REG_H
#include "image.h"

/*: retourne une nouvelle image résultat (ou NULL en cas de problème) dans laquelle les pixels du fond ont le niveau de gris 0 et les
pixels des objets ont le niveau de gris 255. Les pixels du fond sont ceux dont le niveau de gris dans l’image initiale Im est
strictement inférieur à Seuil et les autres sont ceux qui appartiennent aux objets.*/
extern tImage RegionDetection(tImage Im, unsigned char Seuil) ;


/* ajoute une nouvelle étiquette dans le tableau Equivalence et retourne cette nouvelle étiquette,
pNbEtiquettes est l’adresse du nombre d’éléments dans le tableau. Par exemple, si le tableau des équivalences
contient 2 éléments {0,1} , alors l’appel à cette fonction retourne 2 et le tableau contient maintenant 3 éléments:
{0,1,2} .*/
extern unsigned char RegionAjoutEtiquette(unsigned char Equivalence[], int *pNbEtiquettes);



/*recherche, dans le tableau d’équivalences Equivalence , et retourne l’étiquette de référence associée à l’étiquette
Etiquette . Une étiquette est une étiquette de référence si Equivalence[i] == i . Par exemple, si l’étiquette 1 est équivalente
à l’étiquette 0, si l’étiquette 2 est équivalente à l’étiquette 1 et si l’étiquette 4 est équivalente à l’étiquette 1, le tableau
d’équivalences vaut :
0   0
1   0
2   1
3   3
4   1

L’étiquette de référence de l’étiquette 4 est 0 car :
◦ Est-ce que Equivalence[4] == 4 ? Non.
◦ Alors on examine Equivalence[Equivalence[4]] qui vaut Equivalence[1] .
◦ Est-ce que Equivalence[1] == 1 ? Non.
◦ Alors on examine Equivalence[Equivalence[1]] qui vaut Equivalence[0] .
◦ Est-ce que Equivalence[0] == 0 ? Oui.
◦ Alors 0 est l’étiquette de référence.
De même, l’étiquette de référence des étiquettes 4,2,1 et 0, est l’étiquette 0.La recherche de l’étiquette de référence d’une
étiquette e peut se résumer ainsi :
Tant que Equivalence[e] != e Faire
e ← Equivalence[e]
*/
extern unsigned char RegionEtiquetteReference(unsigned char Etiquette, unsigned char Equivalence[]);
 

/*
prend en compte, dans le tableau Equivalence , l’équivalence entre les étiquettes Etiquette1 et Etiquette2 .Pour cela, il faut :
◦ Rechercher Ref1 , l’étiquette de référence de l’étiquette Etiquette1 .
◦ Rechercher Ref2 , l’étiquette de référence de l’étiquette Etiquette2 .
◦ Indiquer que l’étiquette Ref2 est équivalente à l’étiquette Ref1 .
Avec l’exemple précédent, pour indiquer que l’étiquette 3 est équivalente à l’étiquette 4 :
◦ L’étiquette de référence de l’étiquette 3 est l’étiquette 3 .
◦ L’étiquette de référence de l’étiquette 4 est l’étiquette 0 .
◦ L’étiquette 0 est équivalente à l’étiquette 3 : Equivalence[0] ← 3 . Le tableau mis à jour vaut:
0   3
1   0
2   1
3   3
4   1
Maintenant, l’étiquette de référence de l’étiquette 4 est l’étiquette 3.
*/
extern void RegionEtiquettesEquivalentes(unsigned char Etiquette1, unsigned char Etiquette2,
unsigned char Equivalence[]);


/*effectue l’étiquetage des régions de l’image des régions ImRegions dans laquelle les pixels du fond valent 0 et les pixels
des objets valent 255. La première ligne et la première colonne de ImRegions sont supposées faire partie du fond. Cette
fonction doit retourner une nouvelle image résultat contenant des étiquettes : 0 pour le fond et des entiers compris entre 1 et 255
pour les régions correspondant aux différents objets ou NULL en cas de problème.*/
extern tImage RegionEtiquetage(tImage ImRegions);


#endif