# Glide_DOS

Une petite bibliothèque de dessin pour MS-DOS, en mode VGA 13h (320 × 200, 256 couleurs), dont l'API s'inspire de Glide, celle des cartes 3dfx.

C'est un projet de loisir : du C simple, écrit et compilé sous DOS avec Turbo C 2.0. Il n'y a ni carte 3dfx ni code de 3dfx là-dedans, seulement des noms de fonctions qui rappellent des souvenirs.

## Où en est le projet

- [x] Entrée et sortie du mode graphique, avec retour au mode texte sur Ctrl+C
- [x] Dessin d'un point
- [x] Double buffering, synchronisé sur le retour vertical
- [ ] `grDrawTriangle`

Le détail est dans [TODO.TXT](TODO.TXT) et [VERSION.TXT](VERSION.TXT).

## Exemple

```c
#include <conio.h>
#include "GLIDE.H"

int main(void) {
	GrVertex a = {160, 100, 15};	/* x, y, couleur */

	grGlideInit();
	while (!kbhit()) {
		grBufferClear(0);
		grDrawPoint(&a);
		grBufferSwap(1);	/* attend un retour vertical */
	}
	getch();
	grGlideShutdown();
	return 0;
}
```

## Fonctions

| Fonction | Rôle |
|---|---|
| `grGlideInit()` | Passe en mode 13h et alloue les tampons |
| `grGlideShutdown()` | Revient en mode texte |
| `grBufferClear(color)` | Remplit le tampon de dessin d'une couleur |
| `grDrawPoint(&vertex)` | Dessine un point |
| `grBufferSwap(n)` | Attend `n` retours verticaux, puis affiche l'image (0 = sans attendre) |
| `grSstVRetraceOn()` | Vaut 1 pendant le retour vertical |

L'origine est en haut à gauche. Les coordonnées ne sont pas vérifiées : un point hors de l'écran écrit ailleurs en mémoire.

## Compiler

Il faut Turbo C 2.0, avec le modèle compact, et TASM. Tous deux doivent être dans le `PATH`.

```
md OBJ
make
DEMO
```

`md OBJ` n'est nécessaire que la première fois. Échap quitte la démo.

| Commande | Effet |
|---|---|
| `make` | La démo |
| `make BENCH.EXE` | Mesure `grBufferClear` |
| `make BENCH2.EXE` | Mesure l'effacement et la copie d'un écran |
| `make ALL` | Les trois |
| `make CLEAN` | Efface les `.OBJ` et les `.EXE` |

Tout doit être compilé dans le même modèle mémoire (`-mc`). Après un changement de modèle, faire `make CLEAN` : l'éditeur de liens ne signale pas un mélange, et le programme plante.

## Sous émulateur

- **UTM** : ajouter l'argument QEMU `-vga none,retrace=precise`. Sans lui, l'attente du retour vertical ne marche pas.
- **86Box** : rien à régler. C'est le meilleur choix pour juger de la vitesse sur une machine d'époque.

Temps mesurés avec `BENCH2`, à comparer aux 14,3 ms que dure une image à 70 Hz :

| Machine | Effacer l'écran | Effacer la RAM | Copier la RAM à l'écran |
|---|---|---|---|
| 86Box, 486 DX2-66, Cirrus Logic GD5424 VLB | 9,62 ms | 1,92 ms | 9,34 ms |
| 86Box, Pentium 166 MMX, S3 ViRGE | 2,47 ms | 0,82 ms | 2,47 ms |
| UTM | 1,37 ms | < 0,3 ms | 1,37 ms |

## Fichiers

| Fichier | Contenu |
|---|---|
| `GLIDE.H` | L'interface : le seul fichier à inclure |
| `GLIDE.C` | Le dessin et les tampons |
| `DOS.C` | Le matériel : mode vidéo, retour vertical, Ctrl+C |
| `VIDEO.ASM` | L'appel au BIOS (INT 10h) |
| `DEMO.C` | La démo : un point qui parcourt l'écran |
| `BENCH.C`, `BENCH2.C` | Les mesures de vitesse |

L'organisation des modules et les règles du projet sont dans [DOC.MD](DOC.MD).

Les sources sont en CRLF et en page de codes 850, pour être lues et modifiées sous DOS. Sur un système moderne, il faut choisir cet encodage dans l'éditeur pour voir les accents.
