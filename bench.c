/*
 * bench.c - Mesure la duree de grBufferClear
 */
#include <stdio.h>
#include <time.h>
#include "glide.h"

int main(void) {
	clock_t debut, duree;
	long tours = 0;

	grSstWinOpen(GR_RESOLUTION_320x200);
	grGlideInit();
	/* Une seconde de mesure, que la machine soit lente ou rapide */
	debut = clock();
	do {
		grBufferClear(0);
		tours++;
		duree = clock() - debut;
	} while (duree < CLOCKS_PER_SEC);
	grGlideShutdown();

	printf("%.4f ms par effacement\n", duree * 1000.0 / CLOCKS_PER_SEC / tours);
	return 0;
}
