#include <conio.h>
#include "GLIDE.H"

#define ESC 27
#define BLACK 0
#define CGA_RED 4
#define WHITE 15


int main(void) {
	GrVertex a = {0, 0, WHITE};
	int done = 0;
	
	grGlideInit();
	while (!done) {
		grBufferClear(BLACK);
		
		grDrawPoint(&a);
		a.x++;
		if (a.x >= WIDTH) {
			a.x = 0;
			a.y++;
			if (a.y >= HEIGHT) {
				a.y = 0;
			}
		}

		grBufferSwap(1);

		if (kbhit() && getch() == ESC) {
			done = 1;
		}
	}
	grGlideShutdown();
	return 0;
}
