/*
 * BENCH.C - Mesure la duree de grBufferClear
 */
#include <stdio.h>
#include <time.h>
#include "GLIDE.H"

#define TOURS 100

int main(void) {
	clock_t debut, duree;
	int n;

	grGlideInit();
	debut = clock();
	for (n = 0 ; n < TOURS ; n++) {
		grBufferClear(0);
	}
	duree = clock() - debut;
	grGlideShutdown();
	
	printf("%.2f ms par effacement\n", duree * 1000.0 / CLK_TCK / TOURS);
	return 0;
}
