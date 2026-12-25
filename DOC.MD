Mini-Glide
==========
Petit bibliothŠque de dessin en mode VGA 13h, inspir‚e de l'API Glide.
MS-DOS, Turbo C 2.0 (modele small) et TASM.

Le mode d'emploi des fonctions est dans `GLIDE.H`. Ici : ce qui ne tient
dans aucun fichier en particulier.


Modules
=======
```
   DEMO.C
     |
   GLIDE.H
  /       \
GLIDE.C -> DOS.C
  \       /   \
    \    /   VIDEO.ASM
      \ /        |
 memoire A000h  BIOS INT 10h
```

* `DEMO.C` : programme d'exemple. N'inclut que `GLIDE.H`
* `GLIDE.C` : le dessin (`grDrawPoint`). Utilise `video_buffer`, defini
  dans `DOS.C`, par une declaration `extern`.
* `DOS.C` : l'entree et la sortie du mode graphique (`grGlideInit`,
  `grGlideShutdown`) et l'adresse de la memoire vieo (`video_buffer` ).
* `VIDEO.ASM` : l'appel au BIOS (`setVideoMode`), utilise par `DOS.C` 


Regles
======
* Les dependances vont vers le materiel, pas dans l'autre sens.
* Un programme client n'inclut  que `GLIDE.H`.
* `far` et les adresses materilles n'apparaissent pas dans `GLIDE.H`.
* Prefixe `gr` : fonction publique. Sans prefixe : interne.
* L'assembleur est dans les fichiers `.ASM`, pas en ligne dans le C.


Conventions
===========
* Resolution : 320 x 200
* La palette de couleurs de VGA
* Le point d'origine est en **haut** … gauche de l'‚cran


Recommandations
===============
* Sous UTM, rajouter l'argument QEMU `-vga none,retrace=precise`
* **Turbo C 2.0 : pas de `const` sur une structure qu'on passe par
  valeur**. `const` protŠge l'original en C ANSI, mais Turbo C refuse
  aussi d'en donner une copie ("Type mismatch in parameter"). Donc :
  passer par un pointeur `const S *`, ou enlever le `const`.
* **Turbo C 2.0 : `const` ne protŠge pas les champs d'une structure**.
  `dst->x = ...` passe sans un mot, mˆme si `dst` est `const`.
    
  
Liens
=====
* https://en.wikipedia.org/wiki/Video_Graphics_Array#Color_palette
* https://en.wikipedia.org/wiki/INT_10H
