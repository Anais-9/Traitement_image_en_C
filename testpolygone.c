#include <stdio.h>
#include <stdlib.h>
#include "svg.h"
#include "polygone.h"


void testPolygone()
{
	tPolygone polyTest; //polygone qui va nous servir de test
	FILE * fi, * fo;
	int x; //coordonne x
	int y; //coordonne y

	printf("test testPolygone\n\n");
	printf("test PolygoneCreer\n");
	polyTest = PolygoneCreer(); //on creer un polygone vide
	printf("test PolygoneLiberer\n");
	PolygoneLiberer(polyTest); //on verifie que la liberation est correcte

	polyTest = PolygoneCreer(); //on creer un nouveau polygone vide
	printf("test PolygoneAjouterSommetEnDebut\n");
	x = 1;
	y = 11;
	PolygoneAjouterSommetEnDebut(x, y, polyTest); //va ajouter au debut du poylgone les coordonnees 1 et 11
	x = 2;
	y = 22;
	PolygoneAjouterSommetEnFin(x, y, polyTest); //va ajouter en fin du poylgone les coordonnees 2 et 22
	x = 3;
	y = 33;
	PolygoneAjouterSommetEnFin(x, y, polyTest); //va ajouter en fin du poylgone les coordonnees 3 et 33

	printf("test PolygoneAfficher\n");
	PolygoneAfficher(polyTest); //on regarde si l affichage marche et si les somtes on ete ajoutees au bon endroit

	printf("test PolygoneEcriref fichier poly.txt\n");
	fo = fopen("poly.txt", "wt"); //on ouvre un fichier texte en mode ecriture
	if (fo == NULL) //on verifie que ca c est bien ouvert
	{
		printf("erreur ecriture fichier poly.txt\n");
		return;
	}

	PolygoneEcriref(polyTest, fo);//va ecrire le polygone qu on vien de creer et d ajouter les sommtes dans le fichier texte poly.txt
	fclose(fo); //on fermer le fichier

	printf("PolygoneLiberer\n");
	PolygoneLiberer(polyTest);//on libere le polygone de test

	printf("test PolygoneLiref\n");
	fi = fopen("poly.txt", "rt"); //on ouvre le fichier texte en mode lecture
	if (fi == NULL) //on verifie que ca c est bien ouvert
	{
		printf("erreur ecriture fichier poly.txt\n" );
		return;
	}
	polyTest = PolygoneLiref(fi); //va lire dans le fichier texte poly.txt les coordonnées des sommets du polygone qui a ete ecrit dedans et va les renvoyer dans polyTest
	fclose(fi); //on ferme le fichier

	if (polyTest == NULL) //on verifie polyTest
	{
		printf("Erreur dans la fonction PolygoneLiref\n");
		return;
	}
	printf("PolygoneAfficher\n");
	PolygoneAfficher(polyTest); //on l affiche pour voir si il a bien recuperer les sommets du polygone et que les deux fonctions Ecrire et Lire ont bienn focntionnees

	
	printf("test PolygoneSommetIeme x,y  2eme sommet\n");
	PolygoneSommetIeme(polyTest, 1, &x, &y); // stock les coordonnees x et y  du 2eme sommet dans x et y
	printf("px=%d py=%d\n", x, y); // affiche le x,y  2eme sommet

	
	printf("test PolygoneSommetSupprimerIeme supprime 2eme sommet\n");
	PolygoneSommetSupprimerIeme(1, polyTest); // supprime le 2eme sommet x=2 y=22
	PolygoneAfficher(polyTest); //on verifie que la suppression a bien fonctionner

	
	printf("test PolygoneAjouterSommetEnIeme remet le 2eme sommet\n");
	x = 2;
	y = 22;
	PolygoneAjouterSommetEnIeme(x, y, 1, polyTest); // remet le 2eme sommet x=2 y=22 a la 2ème position
	PolygoneAfficher(polyTest);//on l affiche pour verifier que l ajout a bien eu lieu

	printf("test appelle 4 fois PolygoneSommetSupprimerIeme supprime 1eme sommet\n");
	PolygoneSommetSupprimerIeme(0, polyTest);//supprime le premier sommet
	PolygoneSommetSupprimerIeme(0, polyTest);
	PolygoneSommetSupprimerIeme(0, polyTest);
	PolygoneSommetSupprimerIeme(0, polyTest); //test de la bonne gestion de l effacement et que ca ne libere pas quelque chose qui n existe plus

	printf("test termine PolygoneLiberer\n");
	PolygoneLiberer(polyTest); //on libere le polygone
}

void testSvg()
{
	tPolygone polyTest;
	FILE* fi, * fSvg;
	int Largeur;
	int Hauteur;
	char fichierSVG[] = "poly.svg";
	tStyle Style = { "blue",1.5,1,"none",0,"red",2.5 }; 

	printf("test testSvg\n\n");


	fi = fopen("poly.txt", "rt");//ouverture du fichier texte poly.txt en lecture
	if (fi == NULL)//verification de la bonne ouverture du fichier
		return;
	
	polyTest = PolygoneLiref(fi); //va lire dans le fichier texte poly.txt les coordonnées des sommets du polygone qui a ete ecrit dedans et va les renvoyer dans polyTest
	fclose(fi);//fermeture du fichier

	if (polyTest == NULL)//verification de polytest
	{
		printf("Erreur dans la fonction PolygoneLiref");
		return;
	}

	PolygoneAfficher(polyTest); //affichage du polygone

	printf("test SvgCreer, nom: %s\n", fichierSVG);
	Largeur = 100;
	Hauteur = 100;
	fSvg = SvgCreer(fichierSVG, Largeur, Hauteur); //creation du fichier svg
	if (fSvg == NULL)
	{
		printf("Erreur dans la fonction SvgCreer");
		return;
	}
	printf("test SvgEcrireImage\n");
	SvgEcrireImage(fSvg, fichierSVG, Largeur, Hauteur); //ecriture du fichier svg fichierSVG dans le fichier fSvg

	printf("test PolygoneEcrireSvg\n");
	PolygoneEcrireSvg(polyTest, &Style, fSvg); //va ecrire le polygone polyTest avec le style Style dans le fichier svg Fsvg

	printf("test SvgFermer\n");
	SvgFermer(fSvg); //on ferme le fichier svg
	PolygoneLiberer(polyTest); //on libere le polygone

}

int main()
{
	testPolygone();
	testSvg();

	return 0;
}