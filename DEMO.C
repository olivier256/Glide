#include <conio.h>
#include "glide.h"

#define ESC 27
#define BLACK 0
#define CGA_RED 4
#define RED 40
#define WHITE 15


int main(void) {
	GrVertex a = {160, 10, RED};
	GrVertex b = {80, 150, RED};
	GrVertex c = {200, 150, RED};
	int done = 0;
	
	grGlideInit();
	while (!done) {
		grBufferClear(BLACK);

		grDrawTriangle(&a, &b, &c);		

		grBufferSwap(1);

		if (kbhit() && getch() == ESC) {
			done = 1;
		}
	}
	grGlideShutdown();
	return 0;
}
