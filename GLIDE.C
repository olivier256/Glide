#include <math.h>
#include <memory.h>
#include <stdio.h>
#include <stdlib.h>
#include "glide.h"

#define GR_MAX_LINES_NUMBER 1024

#define DEBUG

extern unsigned char far * const video_buffer; /* Defini dans DOS.C */
static unsigned char * frameBuffer;

static unsigned int _screenWidth, _screenHeight;
static unsigned int _clipMinX, _clipMinY, _clipMaxX, _clipMaxY;

/*
 * opens the graphics display device
 */
void grSstWinOpen(GrScreenResolution_t res) {
	if (res == GR_RESOLUTION_320x200) {
		_screenWidth = 320;
		_screenHeight = 200;
	}
}

unsigned int getScreenWidth(void) {
	return _screenWidth;
}

unsigned int getScreenHeight(void) {
	return _screenHeight;
}

unsigned int getClipMinX(void) {
	return _clipMinX;
}

unsigned int getClipMinY(void) {
	return _clipMinY;
}

unsigned int getClipMaxX(void) {
	return _clipMaxX;
}

unsigned int getClipMaxY(void) {
	return _clipMaxY;
}

/**
 * @brief	initialize the Glide library
 *
 * `grGlideInit` initializes the Glide library, performing tasks such as
 * finding any installed Voodoo Graphics subsystems, allocating memory,
 * and initializing state variables. `grGlideInit` must be called
 * before any other Glide routines are called.
 */
void grGlideInit(void) {
	frameBuffer = malloc(getScreenWidth() * getScreenHeight());
	if (frameBuffer == NULL) {
		printf("Could not allocate frameBuffer\n");
		return;
	}
	grClipWindow(0, 0, getScreenWidth(), getScreenHeight());
	grGlideInit_hook();
}

/**
 * set the size and location of the hardware clipping window
 */
void grClipWindow(unsigned int minx, unsigned int miny, unsigned int maxx, unsigned int maxy) {
	_clipMinX = minx;
	_clipMinY = miny;
	_clipMaxX = maxx;
	_clipMaxY = maxy;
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
	frameBuffer[getScreenWidth() * y + x] = a->color;
}

/**
 * @brief	clear the current frame buffer to the specified value
 */
void grBufferClear(unsigned char color) {
	memset(frameBuffer, color, getScreenWidth() * getScreenHeight());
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

	memcpy(video_buffer, frameBuffer, getScreenWidth() * getScreenHeight());
}

/**
 * copy vertex into *dst from *src
 */
static void vertexCopy(GrVertex *dst, const GrVertex *src) {
		dst->x = src->x;
		dst->y = src->y;
		dst->color = src->color;
}

/**
 * rotates the vertex `v` around `o` for `theta` radians
 */
void vertexRotate(GrVertex *v, GrVertex *o, float theta) {
	float cosT = cos(theta);
	float sinT = sin(theta);

	float dx = v->x - o->x;
	float dy = v->y - o->y;
	
	v->x = o->x + (dx * cosT) - (dy * sinT);
	v->y = o->y + (dx * sinT) + (dy * cosT);
}

void vertexPrint(char * prefix, const GrVertex *v) {
	printf("%s%f\t%f\t%u\n", prefix, v->x, v->y, v->color);
}

/**
 * limit the value `v` to a range between `lo` and `hi `
 */
float clampF(float v, float lo, float hi) {
	if (v < lo)	return lo;
	if (v > hi) return hi;
	return v;
}

/**
 * clips the vertex `*v0` into `*v1`
 */
void vertexClip(const GrVertex *src, GrVertex *dst) {
	dst->x = clampF(src->x, _clipMinX, _clipMaxX);
	dst->y = clampF(src->y, _clipMinY, _clipMaxY);
	dst->color = src->color;
}

/* Dessine un triangle */
static void _drawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	GrVertex wAB, wAC, nAB, nAC, nBC;
	float stepAB = (b->x - a->x) / (b->y - a->y);
	float stepAC = (c->x - a->x) / (c->y - a->y);

	vertexCopy(&wAB, a);
	vertexCopy(&wAC, a);
	do {
		vertexClip(&wAB, &nAB);
		vertexClip(&wAC, &nAC);
#ifdef DEBUG
		vertexPrint("a= ", a);
		vertexPrint("b= ", b);
		vertexPrint("c= ", c);
		printf("stepAB=%f\n", stepAB);
		printf("stepAC=%f\n", stepAC);
		vertexPrint("wAB= ", &wAB);
		vertexPrint("wAC= ", &wAC);
		vertexPrint("nAB= ", &nAB);
		vertexPrint("nAC= ", &nAC);
#endif
		vertexCopy(&nBC, &nAB);
		do {
#ifdef DEBUG
			vertexPrint("\tnBC= ", &nBC);
#endif
			grDrawPoint(&nBC);
			nBC.x++;
		} while (nBC.x < nAC.x);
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
		vertexClip(&wAB, &nAB);
		vertexClip(&wAC, &nAC);
#ifdef DEBUG
		vertexPrint("a= ", a);
		vertexPrint("b= ", b);
		vertexPrint("c= ", c);
		printf("stepAB=%f\n", stepAB);
		printf("stepAC=%f\n", stepAC);
		vertexPrint("wAB= ", &wAB);
		vertexPrint("wAC= ", &wAC);
		vertexPrint("nAB= ", &nAB);
		vertexPrint("nAC= ", &nAC);
#endif
		vertexCopy(&nBC, &nAB);
		do {
#ifdef DEBUG
			vertexPrint("\tnBC= ", &nBC);
#endif
			grDrawPoint(&nBC);
			nBC.x++;
		} while (nBC.x < nAC.x);
		wAB.x += stepAB;
		wAB.y++;
		wAC.x += stepAC;
		wAC.y++;
	} while (wAB.y < c->y || wAC.y < b->y);
#ifdef DEBUG
	printf("Fin du triangle\n\n");
#endif
}

static float drawUpperTriangle(
	const GrVertex *a,
	const GrVertex *b,
	const GrVertex *c,
	const GrVertex *d)
{
	GrVertex wLeft, wRight, nLeft, nRight, nLR;
	float stepLeft = (b->x - a->x) / (b->y - a->y);
	float stepAC = (c->x - a->x) / (c->y - a->y);

	if ((b->y - a->y) < 1.0) {
		vertexCopy(d, a);
		return (c->x - a->x) / (c->y - a->y);
	}
	if ((c->y - a->y) < 1.0) {
		vertexCopy(d, a);
		return (b->x - a->x) / (b->y - a->y);
	}

	vertexCopy(&wLeft, a);
	vertexCopy(&wRight, a);
	do {
		vertexClip(&wLeft, &nLeft);
		vertexClip(&wRight, &nRight);
		vertexCopy(&nLR, &nLeft);
		do {
			grDrawPoint(&nLR);
			nLR.x++;
		} while (nLR.x < nRight.x);
		wLeft.x += stepLeft;
		wLeft.y++;
		wRight.x += stepAC;
		wRight.y++;
	} while (wLeft.y < b->y && wRight.y < c->y);
	if (c->y < b->y) {
		vertexCopy(d, &wRight);
		return stepLeft;
	} else {
		vertexCopy(d, &wLeft);
		return stepAC;
	}
}

static void drawLowerTriangle(
	const GrVertex *d,
	const GrVertex *e,
	const GrVertex *c,
	float step)
{
}

/**
 * Dessine un triangle complet, avec sa partie haute, et sa partie basse.
 * Ecarte les triangles counter-clockwise, qui tournent le dos … la cam‚ra.
 */
static void drawFullTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	GrVertex d;
	float stepAC, stepAB;
	if (c->x < b->x) {
		if (c->y < b->y) {
			stepAB = drawUpperTriangle(a, b, c, &d);
			drawLowerTriangle(c, &d, b, stepAB);
		} else {
			stepAC = drawUpperTriangle(a, b, c, &d);
			drawLowerTriangle(&d, b, c, stepAC);
		}
	}
}

/**
 * @brief draw a triangle
 *
 * Trie les vertices A en haut, B … gauche et C … droite. Le triangle
 * doit ˆtre clockwise.
 */
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	if (b->y < a->y) {
		if (c->y < b->y) {
			drawFullTriangle(c, b, a);
			if (b->x < a->x) {
				_drawTriangle(c, b, a);	
			} else {
				_drawTriangle(c, a, b);
			}
		} else {
			if (a->x < c->x) {
				_drawTriangle(b, a, c);	
			} else {
				_drawTriangle(b, c, a);
			}
		}
	} else {
		if (c->y < a->y) {
			if (b->x < a->x) {
				_drawTriangle(c, b, a);	
			} else {
				_drawTriangle(c, a, b);
			}
		} else {
			if (b->x < c->x) {
				_drawTriangle(a, b, c);			
			} else {
				_drawTriangle(a, c, b);
			}
		}
	}
}
