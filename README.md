# Glide

Une petite bibliothèque de dessin en 320 × 200 et 256 couleurs, dont l'API s'inspire de Glide, celle des cartes 3dfx. Le même code tourne sous MS-DOS, en mode VGA 13h, et sous macOS, dans une fenêtre [MiniFB](https://github.com/emoon/minifb).

C'est un projet de loisir, en C simple. Il n'y a ni carte 3dfx ni code de 3dfx là-dedans, seulement des noms de fonctions qui rappellent des souvenirs.

## Où en est le projet

- [x] Dessin d'un point
- [x] Tampon en mémoire, affiché au retour vertical
- [ ] `grDrawTriangle` : fonctionne, reste à compléter

Le détail est dans [TODO.TXT](TODO.TXT) et [VERSION.TXT](VERSION.TXT).

## Sur Mac

Il faut les outils de développement d'Apple (`xcode-select --install`).

```
git clone --recursive https://github.com/olivier256/Glide.git
cd Glide
make
./demo
```

## Sous DOS

Il faut Microsoft C 6.0 (modèle compact, bibliothèques pour coprocesseur) et MASM 6.0, avec `PATH`, `INCLUDE` et `LIB` réglés.

```
md OBJ
nmake
DEMO
```

`md OBJ` n'est nécessaire que la première fois. Si le compilateur manque de mémoire (erreur D2027), lancer `nmk` à la place de `nmake`.

## La démo

Les flèches gauche et droite tournent le triangle d'un petit pas, haut et bas d'un grand pas. Espace écrit l'angle et les sommets, Échap quitte.

| Mac | DOS | Effet |
|---|---|---|
| `make` | `nmake` | La démo |
| `make demod` | `nmake DEMOD` | La démo avec les traces (symbole `DEBUG`) |
| `make bench` | `nmake BENCH.EXE` | Mesure `grBufferClear` |
| | `nmake BENCH2.EXE` | Mesure l'effacement et la copie d'un écran |
| `make all` | `nmake all` | Tout |
| `make clean` | `nmake clean` | Efface ce qui a été compilé |

## Passer d'une machine à l'autre

L'échange se fait par une image de disquette, avec [mtools](https://www.gnu.org/software/mtools/). Son emplacement est dans `IMG`, en bas de `GNUmakefile`.

**Du Mac vers DOS :** éjecter la disquette dans l'émulateur, puis `make vers-dos`, et la remettre. Sous DOS, depuis le dossier du projet :

```
xcopy a:*.* . /s
```

**De DOS vers le Mac :** sous DOS, depuis le dossier du projet :

```
copy *.c a:
copy *.h a:
copy MAKEFILE a:
copy TODO.TXT a:
copy dos\*.* a:\dos
```

Puis éjecter la disquette, et `make depuis-dos`. La commande refuse de travailler s'il reste des modifications non commitées sur le Mac.

Ne modifier qu'un seul côté à la fois : la copie remplace les fichiers, elle ne les fusionne pas.

## Fichiers

| Fichier | Contenu |
|---|---|
| `glide.h`, `glide.c` | La bibliothèque |
| `demo.c`, `bench.c` | La démo et la mesure de vitesse |
| `dos/` | La carte VGA et le BIOS |
| `mac/` | La fenêtre, la palette et le clavier |
| `minifb/` | MiniFB, en sous-module git (licence MIT) |
| `MAKEFILE` | Pour `nmake` |
| `GNUmakefile` | Pour `make` |

L'organisation des modules et les règles du projet sont dans [DOC.md](DOC.md).

## Sous émulateur

- **86Box** : rien à régler. C'est le meilleur choix pour juger de la vitesse sur une machine d'époque.
- **UTM** : ajouter l'argument QEMU `-vga none,retrace=precise`. Sans lui, l'attente du retour vertical ne marche pas.

Temps mesurés avec `BENCH2`, à comparer aux 14,3 ms que dure une image à 70 Hz :

| Machine | Effacer l'écran | Effacer la RAM | Copier la RAM à l'écran |
|---|---|---|---|
| 86Box, 486 DX2-66, Cirrus Logic GD5424 VLB | 9,62 ms | 1,92 ms | 9,34 ms |
| 86Box, Pentium 166 MMX, S3 ViRGE | 2,47 ms | 0,82 ms | 2,47 ms |
| UTM | 1,37 ms | < 0,3 ms | 1,37 ms |
