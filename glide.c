#include <math.h>
#include <memory.h>
#include <stdio.h>
#include <stdlib.h>
#include "glide.h"

/* Sous DOS, ces macros viennent de stdlib.h */
#ifndef max
#define max(a,b)	(((a) > (b)) ? (a) : (b))
#endif
#ifndef min
#define min(a,b)	(((a) < (b)) ? (a) : (b))
#endif

#define DEBUG
#ifndef TRACE
#ifdef DEBUG
#define TRACE(args) printf args
#define TRACE_VERTEX(v) vertexPrint(#v "= ", v)
#else
#define TRACE(args)
#define TRACE_VERTEX(v)
#endif
#endif

static unsigned char * frameBuffer;
static unsigned int _screenWidth, _screenHeight;
static unsigned int _clipMinX, _clipMinY, _clipMaxX, _clipMaxY;

static void drawFullTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c);
static void drawUpperTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c, GrVertex * const d);
static void drawLowerTriangle(const GrVertex *d, const GrVertex *e, const GrVertex *c);
void grClipWindow(unsigned int minx, unsigned int miny, unsigned int maxx, unsigned int maxy);


/** opens the graphics display device */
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
 * initialize the Glide library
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
	if (a->x >= getClipMinX()
		&& a->x < getClipMaxX()
		&& a->y >= getClipMinY()
		&& a->y < getClipMaxY())
	{
		frameBuffer[getScreenWidth() * y + x] = a->color;
	} else {
		TRACE(("Point {%f, %f} was clipped.\n", a->x, a->y));
	}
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

	grBufferSwap_hook(frameBuffer);
}

/** copy into *dst the GrVertex *src */
static void vertexCopy(GrVertex * const dst, const GrVertex *src) {
		dst->x = src->x;
		dst->y = src->y;
		dst->color = src->color;
}

/**
 * rotates the vertex `v` around `o` for `theta` radians
 */
void vertexRotate(GrVertex *v, GrVertex *o, float theta) {
	float dx = v->x - o->x;
	float dy = v->y - o->y;
	float c = (float) cos(theta);
	float s = (float) sin(theta);
	
	v->x = o->x + (dx * c) - (dy * s);
	v->y = o->y + (dx * s) + (dy * c);
}

void vertexPrint(char * prefix, const GrVertex *v) {
	printf("%s{%f, %f, %u}\n", prefix, v->x, v->y, v->color);
}

/**
 * limit the value `v` to a range between `lo` and `hi `
 */
float clampF(float v, float lo, float hi) {
	if (v < lo)	return lo;
	if (v > hi) return hi;
	return v;
}

/** clips into `*v0` the GrVertex `*v1` */
void vertexClip(GrVertex *dst, const GrVertex *src) {
	dst->x = clampF(src->x, _clipMinX, _clipMaxX);
	dst->y = clampF(src->y, _clipMinY, _clipMaxY);
	dst->color = src->color;
}


/**
 * @brief draw a triangle
 *
 * Dessine le triangle clockwise ABC, dont le sommet le plus haut est A.
 */
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	TRACE(("grDrawTriangle\n"));
	TRACE(("a= {%f %f %u}\n", a->x, a->y, a->color));
	TRACE(("b= {%f %f %u}\n", b->x, b->y, b->color));
	TRACE(("c= {%f %f %u}\n", c->x, c->y, c->color));
	if (b->y < a->y) {
		if (c->y < b->y) {
			TRACE(("\ta est le sommet\n"));
			drawFullTriangle(c, a, b);
		} else {
			TRACE(("\tb est le sommet\n"));
			drawFullTriangle(b, c, a);
		}
	} else {
		if (c->y < a->y) {
			TRACE(("\tc est le sommet\n"));
			drawFullTriangle(c, a, b);
		} else {
			TRACE(("\ta est le sommet\n"));
			drawFullTriangle(a, b, c);
		}
	}
}


/**
 * Dessine un triangle complet ABC, dont le point A est le sommet
 * (c'est-a-dire, celui dont le `y` est le plus petit). On dessine
 * la partie haute (ADC ou ABD), puis la partie basse (CDB ou DBC).
 * Ecarte les triangles counter-clockwise, qui tournent le dos a la camera.
 */
static void drawFullTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c) {
	GrVertex d;
	TRACE(("drawFullTriangle\n"));
	TRACE(("a= {%f %f %u}\n", a->x, a->y, a->color));
	TRACE(("b= {%f %f %u}\n", b->x, b->y, b->color));
	TRACE(("c= {%f %f %u}\n", c->x, c->y, c->color));
	if (!(a->y < b->y && a->y < c->y)) {
		fprintf(stderr, "\tLe point A doit etre le plus haut\n");
		abort();
	}
	if (c->y < b->y) {
		/*
		 * C est plus haut que B, D est le projete de C sur [AB].
		 * On fait ADC, puis CDB
		 */
		drawUpperTriangle(a, b, c, &d);
		drawLowerTriangle(c, &d, b);
	} else {
		/**
		 * B est plus haut que C, D est le projete de B sur [AC].
		 * On fait ABD, puis DBC
		 */
		drawUpperTriangle(a, b, c, &d);
		drawLowerTriangle(&d, b, c);
	}
}

/**
 * Dessing la partie haute d'un triangle ABC clockwise ABC, dont le
 * sommet le plus haut est A, et le base horizontale est [DB] ou [CD],
 * avec D le projete de B sur [AC] si B est plus haut que C,
 * ou le projete de C sur [AB] si C est plus haut que B, respectivement.
 */
static void drawUpperTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c, GrVertex * const d) {
	/* Les points qui parcourent les segments [AC] et [AB], respectt */
	GrVertex wLeft, wRight;
	float stepLeft = (c->x - a->x) / (c->y - a->y);
	float stepRight = (b->x - a->x) / (b->y - a->y);
	TRACE(("drawUpperTriangle\n"));
	TRACE(("a= {%f %f %u}\n", a->x, a->y, a->color));
	TRACE(("b= {%f %f %u}\n", b->x, b->y, b->color));
	TRACE(("c= {%f %f %u}\n", c->x, c->y, c->color));
	if (stepLeft >= stepRight) {
		TRACE(("\tLe triangle n'est PAS clockwise\n"));
	}

	if ((b->y - a->y) < 1.0F) {
		TRACE(("\tyB ~ yA. On ne dessine que la partie basse\n"));
		vertexCopy(d, a);
		return;
	}
	if ((c->y - a->y) < 1.0F) {
		TRACE(("\tyC ~ yA. On ne dessine que la partie basse\n"));
		vertexCopy(d, a);
		return;
	}

	vertexCopy(&wLeft, a);
	vertexCopy(&wRight, a);
	do {
		unsigned int x, y = (unsigned int) wLeft.y;
		for (
			x = max((unsigned int) wLeft.x, getClipMinX()) ;
			x < min((unsigned int) wRight.x, getClipMaxX()) ;
			x++)
		{
			frameBuffer[getScreenWidth() * y + x] = a->color;
		}
		wLeft.x += stepLeft;
		wLeft.y += 1.0F;
		wRight.x += stepRight;
		wRight.y += 1.0F;
	} while (wLeft.y < b->y && wRight.y < c->y);
	if (c->y < b->y) {
		vertexCopy(d, &wRight);
	} else {
		vertexCopy(d, &wLeft);
	}
}

/**
 * Dessine la partie basse d'un triangle DEC, clockwise, dont la base
 * [DE] est horizontale et en haut, et le point C est le sommet bas.
 */
static void drawLowerTriangle(const GrVertex *d, const GrVertex *e, const GrVertex *c) {
	/* Les points qui parcourent les segments [AC] et [AB], respectt */
	GrVertex wLeft, wRight;
	float stepLeft = (d->x - c->x) / (d->y - c->y);
	float stepRight = (e->x - c->x) / (e->y - c->y);
	TRACE(("drawLowerTriangle\n"));
	TRACE(("d= {%f %f %u}\n", d->x, d->y, d->color));
	TRACE(("e= {%f %f %u}\n", e->x, e->y, e->color));
	TRACE(("c= {%f %f %u}\n", c->x, c->y, c->color));

	if (fabs(d->y - c->y) < 1.0F) {
		TRACE(("\tyD ~ yC. On ne dessine pas la partie basse\n"));
		return;
	}
	if (fabs(e->y - c->y) < 1.0F) {
		TRACE(("\tyE ~ yC. On ne dessine pas la partie basse\n"));
		return;
	}

	vertexCopy(&wLeft, d);
	vertexCopy(&wRight, e);
	do {
		unsigned int x, y = (unsigned int) wLeft.y;
		for (
			x = max((unsigned int) wLeft.x, getClipMinX()) ;
			x < min((unsigned int) wRight.x, getClipMaxX()) ;
			x++)
		{
			frameBuffer[getScreenWidth() * y + x] = wLeft.color;
		}
		wLeft.x += stepLeft;
		wLeft.y += 1.0F;
		wRight.x += stepRight;
		wRight.y += 1.0F;
	} while (wLeft.y < c->y && wRight.y < c->y);
}

