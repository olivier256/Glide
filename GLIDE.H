#define WIDTH 320
#define HEIGHT 200

typedef struct {
	float x, y;
	unsigned char color;
} GrVertex;

void grGlideInit(void);	/* Defini dans GLIDE.C */
void grGlideInit_hook(void);	/* Defini dans DOS.C */
void grGlideShutdown(void); /* Defini dans DOS.C */
int grSstVRetraceOn(void);	/* Defini dans DOS.C */
void grBufferClear(unsigned char color);	/* Defini dans GLIDE.C */
void grBufferSwap(int swapInterval);	/* D‚fini dans GLIDE.C */
void grDrawPoint(const GrVertex *a);
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c);

void vertexCopy(const GrVertex *dst, const GrVertex *src);