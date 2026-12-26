# Glide : organisation

Le mode d'emploi des fonctions est dans `glide.h`. Ici : ce qui ne tient dans aucun fichier en particulier.

## Modules

```
          demo.c   bench.c
               |
            glide.h
               |
            glide.c                      commun
       ________|________
      |                 |
  dos/dos.c         mac/mfb.c            une couche par machine
      |                 |
 dos/video.asm   MiniFB, mac/window.m
      |                 |
 BIOS, A000h      fenetre, clavier
```

`glide.c` ne connaît pas la machine. Il appelle quatre fonctions, que chaque couche fournit :

| Fonction | `dos/dos.c` | `mac/mfb.c` |
|---|---|---|
| `grGlideInit_hook` | Passe en mode 13h, surveille Ctrl+C | Ouvre la fenêtre |
| `grBufferSwap_hook` | Copie le tampon en A000h | Traduit les couleurs et affiche |
| `grSstVRetraceOn` | Lit le port 3DAh | Attend l'image suivante |
| `grGlideShutdown` | Revient en mode texte | Ferme la fenêtre |

Chaque couche fournit aussi le clavier (`kbhit` et `getch`) et `gotoxy`. Sous DOS, le clavier vient du `conio.h` de Microsoft. Sur Mac, de `mac/conio.h`.

C'est le makefile qui choisit la couche : `nmake` lit `MAKEFILE`, `make` lit `GNUmakefile`.

## Règles

* Les dépendances vont vers le matériel, pas dans l'autre sens.
* Un programme client n'inclut que `glide.h`, et `conio.h` pour le clavier.
* Pas de `_far`, d'adresse matérielle ni de `#ifdef` de plate-forme dans le code commun.
* Le code commun est en C89 : pas de `//`, déclarations en début de bloc.
* Tout ce qui va sous DOS est en ASCII, sans accents, avec des fins de ligne CRLF.
* L'assembleur est dans les fichiers `.asm`, pas en ligne dans le C.
* Préfixe `gr` : fonction publique. Sans préfixe : interne.

## Conventions

* Résolution : 320 x 200, avec la palette par défaut de la VGA.
* Le point d'origine est en **haut** à gauche de l'écran.

## Ce qui diffère entre les deux machines

Le même code peut marcher d'un côté et pas de l'autre.

| | DOS | Mac |
|---|---|---|
| `int` | 16 bits | 32 bits |
| `float` négatif converti en `unsigned int` | environ 65000 | 0 |
| Écriture hors du tampon | silencieuse, peut planter la machine | silencieuse, ou `segmentation fault` |
| Division de `float` par zéro | erreur du coprocesseur attendue | l'infini, sans arrêt |
| `grBufferSwap(1)` | 70 Hz | la fréquence de l'écran |
| `printf` pendant le dessin | sur l'image | dans le Terminal |

## Liens

* https://en.wikipedia.org/wiki/Video_Graphics_Array#Color_palette
* https://en.wikipedia.org/wiki/INT_10H
* https://github.com/emoon/minifb
