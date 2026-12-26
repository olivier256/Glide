/*
 * bench2.c - Effacement et copie d'un ecran, avec memset et memcpy.
 * DOS seulement : ecrit directement dans la memoire video.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOURS 200
#define TAILLE 64000u

extern void setVideoMode(unsigned char mode); /* Definie dans video.asm */

static double ms(clock_t duree) {
	return duree * 1000.0 / CLK_TCK / TOURS;
}

int main(void) {
	unsigned char *video = (unsigned char *) 0xA0000000L;
	unsigned char *ram = malloc(TAILLE);
	clock_t t0, t1, t2, t3;
	int n;
	
	if (ram == NULL) {
		printf("Pas assez de memoire\n");
		return 1;
	}
	
	setVideoMode(0x13);
	t0 = clock();
	for (n = 0 ; n < TOURS ; n++)
		memset(video, 0, TAILLE);
	t1 = clock();
	for (n = 0 ; n < TOURS ; n++)
		memset(ram, 0, TAILLE);
	t2 = clock();
	for (n = 0 ; n < TOURS ; n++)
		memcpy(video, ram, TAILLE);
	t3 = clock();
	setVideoMode(0x03);
	
	printf("Effacer l'ecran : %.2f ms\n", ms(t1 - t0));
	printf("Effacer la RAM : %.2f ms\n", ms(t2 - t1));
	printf("Copier RAM -> VGA : %.2f ms\n", ms(t3 - t2));
	
	return 0;
}
