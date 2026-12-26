#include <conio.h>
#include <dos.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#define INPUT_STATUS_1_REGISTER 0x3DA
#define V_RETRACE 0x08

unsigned char _far * const video_buffer = (unsigned char _far *) 0xA0000000L;

extern void setVideoMode(unsigned char mode);	/* Definie dans VIDEO.ASM */

void grGlideShutdown(void) {
	setVideoMode(0x03);
}

/* Ctrl + C : on remet le mode texte avant que DOS n'arrete le programme */
static void onBreak(int sig) {
	fprintf(stderr, "sig=%d\n", sig);
	grGlideShutdown();
	exit(1);
}

void grGlideInit_hook(void) {
	signal(SIGINT, onBreak);
	setVideoMode(0x13);
}

int grSstVRetraceOn(void) {
	if (inp(INPUT_STATUS_1_REGISTER) & V_RETRACE) {
		return 1;
	}
	return 0;
}

/** Positionne le curseur … l'emplacement (x, y). D‚fini dans DOS.C */
void gotoxy(int x, int y) {
	union REGS r;
	r.h.ah = 2;	/* INT 10h, fonction 02h : placer le curseur	*/
	r.h.bh = 0;
	r.h.dh = (unsigned char) (y - 1);
	r.h.dl = (unsigned char) (x - 1);
	int86(0x10, &r, &r);
}
