#include <dos.h>

#define INPUT_STATUS_1_REGISTER 0x3DA
#define V_RETRACE 0x08

unsigned char far * const video_buffer = (unsigned char far *) 0xA0000000L;

extern void setVideoMode(unsigned char mode);	/* Definie dans VIDEO.ASM */

void grGlideShutdown(void) {
	setVideoMode(0x03);
}

/* Ctrl + C : on remet le mode texte avant que DOS n'arrete le programme */
static int onBreak(void) {
	grGlideShutdown();
	return 0;
}

void grGlideInit_hook(void) {
	ctrlbrk(onBreak);
	setVideoMode(0x13);
}

int grSstVRetraceOn(void) {
	if (inportb(INPUT_STATUS_1_REGISTER) & V_RETRACE) {
		return 1;
	}
	return 0;
}
