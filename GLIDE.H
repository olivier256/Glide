
typedef int GrScreenResolution_t;

#ifndef GLIDE_H
#define GLIDE_H
#define GR_RESOLUTION_320x200 0
#endif

typedef struct {
	float x, y;
	unsigned char color;
} GrVertex;

unsigned int getScreenWidth(void);
unsigned int getScreenHeight(void);

unsigned int getClipMinX(void);
unsigned int getClipMinY(void);
unsigned int getClipMaxX(void);
unsigned int getClipMaxY(void);
void grBufferClear(unsigned char color);
void grBufferSwap(int swapInterval);
void grClipWindow(unsigned int minx, unsigned int miny, unsigned int maxx, unsigned int maxy);
void grDrawPoint(const GrVertex *a);
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c);
void grGlideInit(void);
void grGlideInit_hook(void);
void grGlideShutdown(void);
int grSstVRetraceOn(void);
void grSstWinOpen(GrScreenResolution_t res);
void vertexCopy(GrVertex * const dst, const GrVertex *src);
void vertexPrint(char *prefix, const GrVertex *v);
void vertexRotate(GrVertex *v, GrVertex *o, float theta);
