#include <mem.h>
#include <stdio.h>
#include <stdlib.h>
#include "glide.h"

extern unsigned char far * const video_buffer; /* Defini dans DOS.C */
static unsigned char * frameBuffer;

/**
 * @brief	initialize the Glide library
 *
 * `grGlideInit` initializes the Glide library, performing tasks such as
 * finding any installed Voodoo Graphics subsystems, allocating memory,
 * and initializing state variables. `grGlideInit` must be called
 * before any other Glide routines are called.
 */
void grGlideInit(void) {
	frameBuffer = malloc((unsigned int) WIDTH*HEIGHT);
	if (frameBuffer == NULL) {
		printf("Could not allocate frameBuffer\n");
		return;
	}
	grGlideInit_hook();
}

/**
 * @brief	draw a point
 *
 * Renders a single point. All current Glide attribute will affect the
 * appearance of the point. If many points need to be rendered to the
 * screen, e.g. a sprite, use linear frame buffer writes instead.
 */
void grDrawPoint(const GrVertex *a) {
	unsigned int x = (unsigned int) a->x;
	unsigned int y = (unsigned int) a->y;
	frameBuffer[WIDTH * y + x] = a->color;
}

/**
 * @brief	clear the current frame buffer to the specified value
 */
void grBufferClear(unsigned char color) {
	memset(frameBuffer, color, (unsigned int) WIDTH*HEIGHT);
}

/**
 * @brief	exchange front and back buffers
 *
 * `grBufferSwap` exchanges the front and back buffers in the graphics
 * subsystem after *swap_interval* vertical retraces. If the
 * *swap_interval* is 0, then the buffer swap does not wait for vertical
 * retrace. Otherwise, the buffers are swapped after *swap_interval*
 * vertical retraces. For example, if the monitor frequency is 60Hz,
 * a *swap_interval* of 3 results in a maximum frame rate of 20 Hz.
 *
 * @param swap_interval	The number of vertical retraces to wait before
 						swapping the front and back buffers.
 */
void grBufferSwap(int swap_interval) {
	int i;
	for (i = 0 ; i < swap_interval ; i++) {
		/* Wait for VRetrace */
		while (grSstVRetraceOn()) ;
		while (!grSstVRetraceOn()) ;
	}

	memcpy(video_buffer, frameBuffer, (unsigned int) WIDTH * HEIGHT);
}

/**
 * @brief	draw a triangle
 */
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	GrVertex wAB, wAC;
	float stepAB = (b->x - a->x) / (b->y - a->y);
	float stepAC = (c->x - a->x) / (c->y - a->y);
	int n,step;
	unsigned int offset;
	wAB.x = a->x;
	wAB.y = a->y;
	wAB.color = a->color;
	wAC.x = a->x;
	wAC.y = a->y;
	wAC.color = a->color;
	for (step = 0; step < b->y - a->y ; step++) {
		offset = (unsigned int) (wAB.y*WIDTH+wAB.x);
		n = (unsigned int) wAC.x -(unsigned int) wAB.x;
		memset(frameBuffer + offset, wAB.color, n);
		wAB.x += stepAB;
		wAB.y++;
		wAC.x += stepAC;
		wAC.y++;
	}
}
