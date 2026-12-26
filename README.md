# Glide_MiniFB

Le portage sous macOS de [Glide_DOS](https://github.com/olivier256/Glide_DOS), une petite bibliothèque de dessin inspirée de l'API Glide des cartes 3dfx. La carte VGA y est remplacée par une fenêtre [MiniFB](https://github.com/emoon/minifb).

L'écran reste celui du mode 13h : 320 × 200, 256 couleurs, avec la palette par défaut de la VGA. La fenêtre l'agrandit 2 fois (`SCALE`, dans `mfb.c`).

## Compiler et lancer

Il faut les outils de développement d'Apple (`xcode-select --install`).

```
git clone --recursive https://github.com/olivier256/Glide_MiniFB.git
cd Glide_MiniFB
make
./demo
```

| Commande | Effet |
|---|---|
| `make` | La démo |
| `make bench` | Mesure `grBufferClear` |
| `make all` | Les deux |
| `make clean` | Efface ce qui a été compilé |

Dans la démo, les flèches gauche et droite tournent le triangle d'un petit pas, haut et bas d'un grand pas, et la barre d'espace écrit l'angle et les sommets dans le Terminal. Échap, ou la fermeture de la fenêtre, quitte la démo. Les touches se tapent dans la fenêtre, pas dans le Terminal. Les `printf`, eux, s'affichent dans le Terminal.

## Fichiers

| Fichier | Contenu |
|---|---|
| `glide.h` | L'interface |
| `glide.c` | Le dessin, le front buffer et le back buffer |
| `mfb.c` | La fenêtre, la palette, le retour vertical, le clavier. Remplace `DOS.C` et `VIDEO.ASM` |
| `conio.h` | `kbhit` et `getch`, comme sous Turbo C |
| `demo.c` | La démo |
| `bench.c` | La mesure de vitesse |
| `minifb/` | MiniFB, en sous-module git (licence MIT) |

L'organisation des modules et les règles du projet sont dans [DOC.MD](DOC.MD).

## Différences avec la version DOS

- Double buffering : on dessine dans le back buffer, et `grBufferSwap` l'échange avec le front buffer, sans copie. Après l'échange, le back buffer contient une image plus ancienne : il faut le redessiner en entier.
- `grBufferSwap(1)` suit la fréquence de l'écran du Mac, et non les 70 Hz de la VGA.
- `min` et `max` ne sont pas dans `stdlib.h` : `glide.c` les définit s'ils manquent.
- Un `int` fait 32 bits, au lieu de 16.
- Un `float` négatif converti en `unsigned int` donne 0 sur un Mac ARM, et environ 65000 sous DOS.
- Une division de `float` par zéro donne l'infini, sans arrêter le programme.
- Une écriture hors de la mémoire du programme provoque un `segmentation fault`, au lieu de planter la machine.
