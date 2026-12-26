# À faire

Revue de `grDrawTriangle`, le 26/12/2026. Les numéros de ligne sont ceux de `glide.c` au moment de la fusion.

Globalement, la structure tient : trier, couper en deux au sommet du milieu, puis balayer ligne par ligne, c'est l'algorithme classique. Sur une rotation complète de ta démo, les pixels sont bons à l'œil. En revanche, certains triangles font planter le programme, et la boucle intérieure est environ **13 fois trop lente**.

Je n'ai rien modifié chez toi : mes essais portent sur une copie, sur Mac/Linux et avec ton Microsoft C sous DOSBox.

## 1. L'algorithme

**a) Un triangle à sommet plat est refusé.** `(120,10) (200,10) (160,50)` finit dans ton `abort()`, parce que `drawFullTriangle` exige un sommet strictement plus haut que les deux autres. C'est pourtant un triangle normal. Et `abort()` te laisse en mode 13h.

**b) Un triangle à base plate peut diviser par zéro.** Avec `(160,10) (200,50) (120,50)`, D arrive à la même hauteur que C. Les lignes 256-257 divisent alors par 0, *avant* tes tests des lignes 265 et 271. DOSBox n'arrête pas le programme, mais Microsoft C active cette erreur du coprocesseur. Je m'attends donc à un arrêt net sur 86Box, sans l'avoir vu.

**c) Il n'y a pas de clipping vertical.**
- Un triangle qui dépasse en haut ou en bas écrit **hors de `frameBuffer`** (3131 écritures dans mon essai avec un sommet à y = 250).
- À gauche, un x négatif devient environ 65000 une fois converti en `unsigned`, et la ligne entière disparaît. Il faut borner avant de convertir.

**d) Les deux moitiés se raccordent mal.** À la sortie de la boucle, D n'est pas à la hauteur du sommet du milieu, mais jusqu'à un pixel plus bas. Les deux bords partent donc de hauteurs différentes. Résultat : une ligne dessinée deux fois sur 164 des 629 angles testés. C'est ce qui se passe à ton `theta = 7.300079`, ligne 65.

**e) Deux triangles voisins ne se joignent pas.** J'ai fait tourner un carré coupé en deux : il y a des trous le long de la diagonale sur 526 images sur 628, et des recouvrements sur 192. La cause est que tu calcules x à la hauteur `a->y + k`, qui diffère d'un triangle à l'autre. La règle habituelle est de ne dessiner que les pixels dont le **centre** est dans le triangle : on part de la première ligne `y + 0.5` sous le sommet, et on avance x d'autant. Avec cette règle, il ne reste que 3 pixels manquants sur les 628 images, et aucun recouvrement. C'est invisible avec un seul triangle, mais gênant dès le premier cube.

**f) Le test clockwise ne fait rien.** Il affiche un message en `DEBUG`, puis continue. Rien ne se dessine, mais seulement parce que gauche > droite, et tu parcours quand même toutes les lignes. Le commentaire de `drawFullTriangle` promet pourtant de les écarter. Ce test irait mieux avant de dessiner.

## 2. Le code

**Ton insatisfaction sur `d` est justifiée.** D n'est pas un sommet du triangle. C'est l'endroit où en est le bord long quand le bord court se termine. En le sortant, puis en le rentrant, tu perds de la précision et tu recalcules une pente que tu avais déjà.

Au sommet du milieu, **un seul bord change**, l'autre continue tout droit. Il suffit de garder :

```c
float xLeft, xRight, stepLeft, stepRight;
```

Tu balaies jusqu'au milieu, tu remplaces le x et la pente du bord terminé, et tu continues. D disparaît, et les défauts b) et d) avec lui, à condition de tester la hauteur avant chaque division.

Le reste en découle :

- **Les deux boucles sont identiques.** Une seule fonction, appelée deux fois, suffit.
- **`wLeft` et `wRight` n'ont pas besoin d'être des `GrVertex`.** Seul leur x sert vraiment. Les deux y devraient être égaux, donc un seul suffit.
- **La couleur est incohérente.** Le haut prend celle de A, le bas celle de `wLeft`, donc parfois celle de C. Avec trois couleurs différentes, j'obtiens un triangle bicolore, ou pas, selon l'angle.
- **Le message de la ligne 350 est faux** : c'est `c` le sommet, pas `a`.
- **Le commentaire de la ligne 254** parle de [AC] et [AB], alors qu'on est dans la partie basse.
- **`vertexClip`, `clampF` et `GR_MAX_LINES_NUMBER`** ne servent plus.

## 3. Le C

- **`vertexCopy(&x, y)`** peut s'écrire `x = *y;`. Tu le fais déjà dans `DEMO.C` avec `a = a0`.
- **Les `#ifdef DEBUG`** noient la logique. En C89, l'astuce est une macro à doubles parenthèses :

```c
#ifdef DEBUG
#define TRACE(args) printf args
#else
#define TRACE(args)
#endif

TRACE(("yB ~ yA\n"));
```

- **`min` et `max` avec des appels de fonction** : c'est le piège de la double évaluation. Ici le résultat est juste, mais le temps est perdu.
- **`GrVertex * const d`** : ce `const` n'apporte rien à l'appelant.
- **À garder** : les `static`, les `const` sur les sommets, et l'intervalle « gauche incluse, droite exclue ».

## 4. L'optimisation

La condition de ta boucle est recalculée **à chaque pixel**. D'après l'assembleur, chaque pixel coûte 2 conversions `float` vers entier, 3 appels de fonction et une multiplication.

|      Version (100 triangles de la démo)        |  Temps  |
|------------------------------------------------|---------|
| Actuelle                                       | 2200 ms |
| Actuelle, avec `/Ox /Gs /G2`                   | 1760 ms |
| Bornes et adresse calculées une fois par ligne |  270 ms |
| Idem, avec `memset` pour remplir la ligne      |  170 ms |
| Idem, avec `/Ox /Gs /G2`                       |  110 ms |

L'image compte le même nombre de pixels à chaque fois. Prends les **rapports**, pas les millisecondes : DOSBox ne reproduit pas les temps d'un vrai 486.

Dans l'ordre :

1. **Sortir les calculs de la boucle** : x de début, x de fin et adresse de la ligne. C'est l'essentiel du gain.
2. ~~Remplir avec `memset`.*~~ ==> Non, sinon pas de Z-Buffer
3. **Avancer l'adresse de 320 à chaque ligne** au lieu de multiplier.
4. **Changer les options du compilateur en dernier.** `/Gs` retire la vérification de la pile, donc garde-la pendant la mise au point.
5. **Plus tard, la virgule fixe 16.16** : un `long` dont la moitié haute est directement le x entier. Elle supprime les deux conversions restantes par ligne.

Si tu ne devais en faire qu'une, commence par supprimer `d` : c'est ce qui simplifie tout le reste.
