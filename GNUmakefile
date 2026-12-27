# Makefile de Glide pour macOS (sous DOS, nmake lit MAKEFILE)

CC = clang
CXX = clang++
CFLAGS = -O1 -g -Wall -I. -Imac -Iminifb/include
# Le code commun reste en C89, pour que Microsoft C 6.0 l'accepte
C89 = -std=c89 -pedantic
LIBS = -framework Cocoa -framework Carbon -framework QuartzCore \
	-framework Metal -framework MetalKit -framework CoreGraphics

# MiniFB, compilé directement depuis le sous-module
MFB_FLAGS = -O2 -DUSE_METAL_API -Iminifb/include -Iminifb/src
MFB_OBJ = $(addprefix obj/, MiniFB_common.o MiniFB_cpp.o MiniFB_cpu_x86.o MiniFB_internal.o \
	MiniFB_stretch.o MiniFB_stretch_avx2.o MiniFB_stretch_neon.o \
	MiniFB_stretch_sse2.o MiniFB_timer.o MiniFB_utf8.o \
	MacMiniFB.o OSXWindow.o OSXView.o OSXViewDelegate.o)

LIB_OBJ = obj/glide.o obj/mfb.o obj/window.o $(MFB_OBJ)
# Version de mise au point : memes sources, avec le symbole DEBUG
LIBD_OBJ = obj/glide_d.o obj/mfb_d.o obj/window.o $(MFB_OBJ)

demo: obj/demo.o $(LIB_OBJ)
	$(CXX) -o $@ $^ $(LIBS)

demod: obj/demo_d.o $(LIBD_OBJ)
	$(CXX) -o $@ $^ $(LIBS)

bench: obj/bench.o $(LIB_OBJ)
	$(CXX) -o $@ $^ $(LIBS)

all: demo demod bench

# Fichiers nommes un par un : DOS rend leurs noms en majuscules, et une regle
# generale (%.o: %.c) risquerait de ne plus les trouver.
obj/demo_d.o obj/glide_d.o: obj/%_d.o: %.c glide.h mac/conio.h | obj
	$(CC) $(C89) $(CFLAGS) -DDEBUG -c -o $@ $<

obj/mfb_d.o: obj/%_d.o: mac/%.c glide.h mac/conio.h | obj
	$(CC) -std=gnu99 $(CFLAGS) -DDEBUG -c -o $@ $<

obj/demo.o obj/bench.o obj/glide.o: obj/%.o: %.c glide.h mac/conio.h | obj
	$(CC) $(C89) $(CFLAGS) -c -o $@ $<

obj/mfb.o: obj/%.o: mac/%.c glide.h mac/conio.h | obj
	$(CC) -std=gnu99 $(CFLAGS) -c -o $@ $<

obj/%.o: minifb/src/%.c | obj
	$(CC) -std=gnu11 $(MFB_FLAGS) -c -o $@ $<

obj/%.o: minifb/src/%.cpp | obj
	$(CXX) -std=c++11 $(MFB_FLAGS) -c -o $@ $<

obj/%.o: minifb/src/macos/%.m | obj
	$(CC) -std=gnu11 $(MFB_FLAGS) -c -o $@ $<

obj/%.o: mac/%.m | obj
	$(CC) -c -o $@ $<

obj:
	mkdir -p obj

clean:
	rm -rf obj demo demod bench

# Echange avec DOS, par une image de disquette (mtools).
# Ejecter la disquette dans l'emulateur avant, la remettre apres.
IMG ?= $(HOME)/Documents/MS-DOS/floppy.img
COMMUN = glide.c glide.h demo.c bench.c MAKEFILE TODO.TXT
DOS = dos.c video.asm bench2.c

vers-dos:
	mcopy -o -i "$(IMG)" $(COMMUN) ::
	mcopy -s -o -i "$(IMG)" dos ::

# Refuse d'ecraser un travail qui n'est pas commite
depuis-dos:
	@git diff --quiet HEAD || { echo "Des modifications ne sont pas commitees : git commit d'abord."; exit 1; }
	mcopy -o -i "$(IMG)" $(addprefix ::,$(COMMUN)) .
	mcopy -o -i "$(IMG)" $(addprefix ::dos/,$(DOS)) dos
	git diff --stat

.PHONY: all clean vers-dos depuis-dos
