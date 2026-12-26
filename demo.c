/*
 * demo.c - Un triangle a tourner au clavier.
 *
 *   gauche, droite   tourner d'un petit pas
 *   haut, bas        tourner d'un grand pas
 *   espace           ecrire l'angle et les sommets
 *   Echap            quitter
 */
#include <conio.h>
#include <stdio.h>
#include "glide.h"

#define ESC 27
#define SPACE ' '

/* Une fleche envoie deux codes : 0, puis l'un de ceux-ci */
#define KEY_UP 72
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_DOWN 80

#define SMALL_STEP 0.01		/* en radians */
#define BIG_STEP 0.1

#define BLACK 0
#define BLUE 1
#define GREEN 2
#define RED 4
#define WHITE 15

extern void gotoxy(int, int);

/* Sous DOS, ecrit par-dessus l'image. Sur Mac, dans le Terminal. */
static void printState(float theta, const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	gotoxy(1, 1);
	printf("theta %f\n", theta);
	vertexPrint("", a);
	vertexPrint("", b);
	vertexPrint("", c);
}

int main(void) {
	/* Les sommets d'origine, jamais modifies */
	GrVertex a0 = {160, 10, RED};
	GrVertex b0 = {200, 150, RED};
	GrVertex c0 = {120, 100, RED};
	GrVertex o = {160, 100, BLACK};
	GrVertex a, b, c;
	/* float theta = 4.990026F;	*/
	float theta = 0.F;
	int key;
	int done = 0;

	grSstWinOpen(GR_RESOLUTION_320x200);
	grGlideInit();
	while (!done) {
		a = a0;
		b = b0;
		c = c0;
		vertexRotate(&a, &o, theta);
		vertexRotate(&b, &o, theta);
		vertexRotate(&c, &o, theta);

		grBufferClear(BLACK);
		grDrawTriangle(&a, &b, &c);
		grBufferSwap(1);

		/* L'image ne change plus jusqu'a la prochaine touche */
		key = getch();
		while (key == SPACE) {
			printState(theta, &a, &b, &c);
			key = getch();
		}

		if (key == ESC) {
			done = 1;
		} else if (key == 0) {
			switch (getch()) {
			case KEY_LEFT:	theta -= SMALL_STEP; break;
			case KEY_RIGHT:	theta += SMALL_STEP; break;
			case KEY_UP:	theta -= BIG_STEP; break;
			case KEY_DOWN:	theta += BIG_STEP; break;
			}
		}
	}
	grGlideShutdown();
	return 0;
}
