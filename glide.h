
#ifndef GLIDE_H
#define GLIDE_H
#define GR_RESOLUTION_320x200 0
#endif

typedef int GrScreenResolution_t;

typedef struct {
	float x, y;
	unsigned char color;
} GrVertex;

unsigned int getScreenWidth(void);
unsigned int getScreenHeight(void);
void grBufferClear(unsigned char color);
void grBufferSwap(int swapInterval);
void grBufferSwap_hook(const unsigned char *frameBuffer);
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c);
void grGlideInit(void);
void grGlideInit_hook(void);
void grGlideShutdown(void);
int grSstVRetraceOn(void);
void grSstWinOpen(GrScreenResolution_t res);
void vertexPrint(char *prefix, const GrVertex *v);
void vertexRotate(GrVertex *v, GrVertex *o, float theta);
