# Provenance et licences

UZDoom-64 est distribué sous **GPL v3 ou ultérieure**, comme UZDoom. Tout code ou algorithme repris
d'une autre source doit être compatible avec cette licence et attribué. Ce document fixe les règles
et tient la liste de ce qui a été repris.

Ce n'est pas un avis juridique : ce sont les règles que suit le projet, sur le modèle du passage de
GZDoom puis d'UZDoom à la GPLv3.

## Sources et règles

| Source | Licence (vérifiée) | Règle |
|---|---|---|
| UZDoom | GPL v3+ (code antérieur à 2026 aussi BSD-3-Clause) | base du projet |
| Doom64EX | GPL v2 « ou ultérieure » (en-têtes des fichiers, `COPYING`) | **compatible** : algorithmes portables, avec attribution |
| DOOM64-RE | GPL v3 (`LICENSE`) | compatible, mais code décompilé : **référence de comportement**, on réimplémente |
| DZDoom (GEC) | mélange hérité de GZDoom 1.9.1 (voir ci-dessous) | selon le fichier où se trouve le code GEC |
| DOOM 64 Kex (Nightdive) | propriétaire | **aucun code**, seulement des notes de comportement ; données lues à l'exécution, jamais redistribuées |

## DZDoom en détail

Sur 776 fichiers sources de DZDoom (`src`) :

| Licence du fichier | Fichiers | Compatible GPLv3 |
|---|---|---|
| type BSD (code ZDoom/GZDoom) | 359 | oui |
| LGPL v2.x « ou ultérieure » (rendu OpenGL) | 41 | oui |
| GPL v2+ (22) / v3+ (1) | 23 | oui |
| DOOM Source Code License | 84 | **non** (interdit l'usage commercial) |
| licence BUILD (Ken Silverman) | quelques fichiers | **non** |
| nouveaux fichiers GEC sans en-tête (`pagedefs.cpp`, `gl_skynew.cpp`, `gl_combiners.cpp`) | 3 | **non garanti** (aucune licence) |

Statut du code ajouté par GEC selon le fichier qui le contient :
- fichiers **LGPL / GPL / BSD** (rendu, actions d'objets, intermission, MAPINFO, menus, ACS…) :
  **réutilisable**, avec l'attribution « Team GEC / Erick194 » ;
- fichiers **DOOM Source License** et fichiers **sans licence** (thinkers de lumière, portes split,
  écrasement, ciels `gl_skynew.cpp`…) : **réimplémentés depuis DOOM64-RE et Doom64EX**, qui
  contiennent les mêmes algorithmes d'origine, sauf confirmation écrite d'Erick194.

L'utilisateur rapporte un accord oral passé d'Erick194 pour la réutilisation de son code ; le
message n'existe plus, d'où la règle prudente ci-dessus. Une confirmation écrite (même un message
public) permettrait de porter directement les parties « non garanti ».

## Code et algorithmes repris

Tenir ce tableau à jour à chaque reprise (fichier UZDoom-64, source, licence, attribution).

| Fichier UZDoom-64 | Source | Licence | Attribution |
|---|---|---|---|
| `tools/doom64/d64wad.py` (hachage des textures) | formule du wadgen de Doom64EX, confirmée dans Kex ; réécrite | GPL v2+ (Doom64EX) | Samuel Villarreal et al. (Doom64EX) |
| `tools/doom64/ex_info_to_zscript.py` | lit à l'exécution `info.cc` de Doom64EX (aucun code copié) ; le brouillon généré dérive de ces tables | GPL v2+ (Doom64EX) | mention dans l'en-tête du brouillon généré |
| `tools/doom64/gen_palette.py` | palette et colormap générées par le projet (aucune donnée de jeu) | GPL v3+ | — |
