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
 * copy vertex into *dst from *src
 */
static void vertexCopy(const GrVertex *dst, const GrVertex *src) {
		dst->x = src->x;
		dst->y = src->y;
		dst->color = src->color;
}

static void vertexSwap(GrVertex *arg0, GrVertex *arg1) {
	GrVertex tmp;
	vertexCopy(&tmp, arg0);
	vertexCopy(arg0, arg1);
	vertexCopy(arg1, &tmp);
}

static void vertexPrint(const GrVertex *v) {
	printf("%f %f %u\n", v->x, v->y, v->color);
}

/* Dessine un triangle dont la base est en bas */
static void drawUpperTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	GrVertex wAB, wAC;
	float stepAB = (b->x - a->x) / (b->y - a->y);
	float stepAC = (c->x - a->x) / (c->y - a->y);
	int n,step;
	unsigned int offset;

	vertexCopy(&wAB, a);
	vertexCopy(&wAC, a);
	do {
		offset = (unsigned int) (wAB.y*WIDTH+wAB.x);
		n = (unsigned int) wAC.x -(unsigned int) wAB.x;
#ifdef DEBUG
	vertexPrint(&wAB);
	vertexPrint(&wAC);
	printf("\n");
#endif
		memset(frameBuffer + offset, wAB.color, n);
		wAB.x += stepAB;
		wAB.y++;
		wAC.x += stepAC;
		wAC.y++;
	} while (wAB.y < b->y && wAC.y < c->y);
	
#ifdef DEBUG
	printf("Partie basse\n");
#endif
	
	if (b->y > c->y) {
		stepAC = (c->x - b->x) / (c->y - b->y);
	} else {
		stepAB = (b->x - c->x) / (b->y - c->y);
	}
	do {
		offset = (unsigned int) (wAB.y*WIDTH+wAB.x);
		n = (unsigned int) wAC.x -(unsigned int) wAB.x;
#ifdef DEBUG
	vertexPrint(&wAB);
	vertexPrint(&wAC);
	printf("\n");
#endif
		memset(frameBuffer + offset, 1, n);
		wAB.x += stepAB;
		wAB.y++;
		wAC.x += stepAC;
		wAC.y++;
	} while (wAB.y < c->y || wAC.y < b->y);
}

/**
 * @brief	draw a triangle
 */
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	if (b->y < a->y) {
		if (c->y < b->y) {
			if (b->x < a->x) {
				drawUpperTriangle(c, b, a);	
			} else {
				drawUpperTriangle(c, a, b);
			}
		} else {
			if (a->x < c->x) {
				drawUpperTriangle(b, a, c);	
			} else {
				drawUpperTriangle(b, c, a);
			}
		}
	} else {
		if (c->y < a->y) {
			if (b->x < a->x) {
				drawUpperTriangle(c, b, a);	
			} else {
				drawUpperTriangle(c, a, b);
			}
		} else {
			if (b->x < c->x) {
				drawUpperTriangle(a, b, c);			
			} else {
				drawUpperTriangle(a, c, b);
			}
		}
	}
}
