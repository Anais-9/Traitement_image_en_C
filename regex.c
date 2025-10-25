#include <stdio.h>
#include <stdlib.h>
#include "region.h"

void test1() //test de la fonction RegionDetection
{
	tImage Im1 , Im2; 

	char postit[] = "postit.pgm";
	char postitReg[] = "postit-reg.pgm";
	unsigned char Seuil = 175;

	Im1 = ImLire(postit);
	Im2 = RegionDetection(Im1, Seuil);

	ImEcrire(Im2, postitReg); //on verifie que la fonction RegionDetection marche

	ImLiberer(&Im1);
	ImLiberer(&Im2);

}
void test2()
{
	unsigned char Equivalence[256];
	int pNbEtiquettes=0;
	

	
	
	for (int i = 0; i < 13; i++)//le tableau d equivalence est vide donc on le remplit avvec les 13 etiquettes
	{
		RegionAjoutEtiquette(Equivalence, &pNbEtiquettes);
	}
	RegionEtiquettesEquivalentes(1, 2, Equivalence);
	RegionEtiquettesEquivalentes(4, 1, Equivalence);
	RegionEtiquettesEquivalentes(10, 11, Equivalence);
	RegionEtiquettesEquivalentes(10, 4, Equivalence);
	RegionEtiquettesEquivalentes(7, 8, Equivalence);
	RegionEtiquettesEquivalentes(6, 7, Equivalence);

	
	printf("etiquettes: \n");
	for (unsigned char i = 0; i < 13; i++) //doit afficher: 0, 10, 10, 3, 10, 5, 6, 6, 6, 9, 10, 10, 12
	{
		printf("%d " , RegionEtiquetteReference( i, Equivalence));
	}
	printf(" \n");
}

void test3()
{
	tImage Im1, Im2; 
	
	// 1er tableau page 9
	char exemple[] = "442_Exemple.pgm"; 
	// Le premier parcours donne l image des etiquettes suivante :
	char parcours[] = "442_parcours.pgm"; // exemple page 9
	
	Im1 = ImLire(exemple);
	if (Im1==NULL)
	{
		printf("erreur ImLire test3 ");
		return;
	}

	
	// cette fonction permet d'obtenir le premier parcours 2eme tableau page 9
	// et en la modifiant  on obtient le parcours final 3eme tableau page 9
	Im2 = RegionEtiquetage(Im1);
	

	ImEcrire(Im2, parcours);//on ecrit l image dans le fichier pgm 

	ImLiberer(&Im1);//on libere
	ImLiberer(&Im2);//on libere

}

int main(int argc, char** argv)
{

    //test1();
    //test2();
	//test3();

	// un test
	if (argc != 5)//on verifie qu il y a bien les 5 arguments
	{
		//         argc     1       2        3        4              5
		//                argv[0]                                argv[4]
		printf("erreur : ./regex postit.pgm 175 postit-reg.pgm postit-et.pmg \n");
		return 1;
	}
	tImage Im1 , Im2;

	//char postit[] = "postit.pgm"; argv[1]  
	//char postitReg[] = "postit-reg.pgm"; argv[3]  fichier contient que des 0 et 255
	//unsigned char Seuil = 175; argv[2]  

	Im1 = ImLire(argv[1]);
	if (Im1==NULL)
	{
		printf("erreur ImLire main ");
		return -1;
	}
	Im2 = RegionDetection(Im1, atoi(argv[2])); //atoi convertir des chaînes de caractères en nombres. Im2 va recevoir l image de Im1 avec le seuil donc seulement avec des 0 et 255
	if (Im2==NULL)
	{
		printf("erreur RegionDetection main ");
		return -1;
	}
	ImEcrire(Im2, argv[3]);//on ecrit l image Im2 dans un fichier pgm

	ImLiberer(&Im1);//on libere

	//char parcours[] = "442_parcours.pgm"; argv[4]
	
	
	Im1 = RegionEtiquetage(Im2);//maintenant on utilise Im2 qui a des 255 et 0 pour effectuer l'etiquetage des regions
	if (Im1==NULL)
	{
		printf("erreur RegionEtiquetage main ");
		return -1;
	}

	ImEcrire(Im1, argv[4]); //et on ecrit Im1 qui a des regions avec les etiquettes dans un fichier pgm 

	//on les libere
	ImLiberer(&Im1);
	ImLiberer(&Im2);

    return 0;
}