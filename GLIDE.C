#include <mem.h>
#include <stdlib.h>
#include "GLIDE.H"

extern unsigned char far * const video_buffer; /* Defini dans DOS.C */
static unsigned char * frameBuffer0;
static unsigned char * frameBuffer1;
static unsigned char * frontFrameBuffer;
static unsigned char * backFrameBuffer;


void grGlideInit(void) {
	frameBuffer0 = malloc(WIDTH*HEIGHT);
	frameBuffer1 = malloc(WIDTH*HEIGHT);
	frontFrameBuffer = frameBuffer0;
	backFrameBuffer = frameBuffer1;
	grGlideInit_hook();
}

/* draw a point */
void grDrawPoint(const GrVertex *a) {
	unsigned int x = (unsigned int) a->x;
	unsigned int y = (unsigned int) a->y;
	frontFrameBuffer[WIDTH * y + x] = a->color;
}

/* clear the current frame buffer to the specified value */
void grBufferClear(unsigned char color) {
	memset(frontFrameBuffer, color, (unsigned int) WIDTH*HEIGHT);
}

/**
 * @brief exchange front and back buffers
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

	memcpy(video_buffer, backFrameBuffer, (unsigned int) WIDTH * HEIGHT);
	
	if (backFrameBuffer == frameBuffer0) {
		backFrameBuffer = frameBuffer1;
		frontFrameBuffer =  frameBuffer0;
	} else {
		backFrameBuffer = frameBuffer0;
		frontFrameBuffer = frameBuffer1;
	}
	
}
