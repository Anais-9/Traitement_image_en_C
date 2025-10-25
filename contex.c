#include <stdio.h>
#include "svg.h"
#include "contour.h"

void testContext()
{
	int NbRegions;
	char NomFichEtiquettes[] = "im2.pgm";
	char fichierSVG[] = "contour.svg";
	unsigned char Etiquettes[256];
	tPolygone Poly;
	tStyle Style = { "blue",0.125,1,"none",0,"red",0.125 };
	

	NbRegions = ContourEtiquettes(NomFichEtiquettes, Etiquettes);//va stocker le nombre de regions du fichier
	if (NbRegions == 0)//on verifie que ContourEtiquettes a bien fonctionne
		return;

	tImage Im = ImLire(NomFichEtiquettes); // va stocker l image
	if (Im == NULL) //on verifie que la lecture a bien fonctionne
		return;

	int Hauteur = ImNbLig(Im);
	int Largeur = ImNbCol(Im);

	Poly = ContourSuivi(Im, 255); // va sauvegarder les coordonnees des pixels du contour de la region
	if (Poly == NULL) //on verifie que le contour du poly a bien fonctionne a bien fonctionne
		return;

	
	ImLiberer(&Im);//on libere l image

	FILE *fSvg = SvgCreer(fichierSVG, Largeur, Hauteur);//on creer un fichier svg

	if (fSvg == NULL)//on verifie que la creation du fichier svg a bien fonctionne
	{
		printf("Main testContex: Erreur dans la fonction SvgCreer");
		return;
	}


	PolygoneEcrireSvg(Poly, &Style, fSvg);//on ecrit les coordonnees des pixels du contour de la region dans le fichier svg
	SvgFermer(fSvg);//on ferme le fichier svg
	PolygoneLiberer(Poly);//on lobere le polygone
}

void testContext1()
{
	int NbRegions;
	char NomFichEtiquettes[] = "im2.pgm";
	char NomFichContours[] = "res2.ct";
	char NomFichSVG[] = "res2.svg";
	char NomFichImage[] = "im2.png";
	tStyle Style = { "blue",0.125,1,"none",0,"red",0.125 };
	int NbCol = 18;
	int NbLig = 10;
	
	unsigned char Etiquettes[256];

	NbRegions = ContourEtiquettes(NomFichEtiquettes, Etiquettes); //va stocker le nombre de regions du fichier
	if (NbRegions == 0)//on verifie que ContourEtiquettes a bien fonctionne
		return;

	
	ContourExtraire(NomFichEtiquettes, Etiquettes, NbRegions, NomFichContours);//ecrit les coordonnees des contours des regions  dont les NbRegions étiquettes sont stockées dans le tableau Etiquette de NomFichEtiquettes dans le fichier NomFichContours
	ContourEcrireSurImageSvg(NomFichContours, NomFichImage, NbCol, NbLig, &Style, NomFichSVG);//ecrit les contours stockees dans NomFichContours dans le fichier NomFichSVG qui est au format svg
}

int main(int argc, char** argv)
{
	//testContext();
	//testContext1();


	// un test
	if (argc != 5)//on verifie que tous les arguments sont la
	{
		//            argc   1      2        3      4       5
		//                 argv[0]                         argv[4]
		printf("erreur : ./contex im2.pgm im2.png res2.ct res2.svg");
		return 1;
	}

	int NbRegions;
	unsigned char Etiquettes[256];
	tStyle Style = { "blue",0.125,1,"none",0,"red",0.125 };
	//montre a quoi correspond chaque argument, lorsque l on appelle NomFichEtiquettes par exemple on met agrv[1]
	//char NomFichEtiquettes[] = "im2.pgm"; argv[1]
	//char NomFichContours[] = "res2.ct"; argv[3]
	//char NomFichSVG[] = "res2.svg"; argv[4]
	//char NomFichImage[] = "im2.png"; argv[2]


	tImage Im;
	Im=ImLire(argv[1]);//va lire l image im2.pgm
	
	if (Im == NULL)//verifie que la mecture c est bien effectue
		return -1;

	int NbCol = ImNbCol(Im);
	int NbLig = ImNbLig(Im);

	NbRegions = ContourEtiquettes(argv[1], Etiquettes);//va stocker le nombre de regions du fichier
	if (NbRegions == 0)//verifie que ContourEtiquettes a bien fonctionnne
		return 1;


	ContourExtraire(argv[1], Etiquettes, NbRegions, argv[3]);//ecrit les coordonnees des contours des regions  dont les NbRegions étiquettes sont stockées dans le tableau Etiquette de NomFichEtiquettes dans le fichier NomFichContours
	ContourEcrireSurImageSvg(argv[3], argv[2], NbCol, NbLig, &Style, argv[4]);//ecrit les contours stockees dans NomFichContours dans le fichier NomFichSVG qui est au format svg
	ImLiberer(&Im);//on libere l image
	return 0;
}