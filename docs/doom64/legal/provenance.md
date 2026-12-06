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
| DOOM 64 Kex (Nightdive) : exécutable et données | propriétaire | **aucun code**, seulement des notes de comportement ; données lues à l'exécution, jamais redistribuées |
| DOOM 64 Kex : sources des shaders (`Doom64.kpf`, `progs/`) | GPL v2 « ou ultérieure » (en-têtes des 36 sources ; `sao.shader` aussi BSD de NVIDIA) | **compatible** : algorithmes portables dans les shaders d'UZDoom, avec attribution « Samuel Villarreal » (et « Night Dive Studios » pour les fichiers qui le mentionnent) ; les fichiers eux-mêmes ne sont pas copiés ; `.bin` compilés non utilisés |
| Mods de la communauté : DOOM 64 CE 4.0.0 (molecicco), Doom 64: Unseen Evil 1.0.3 (DrPyspy), Doom 64 Reloaded (AtomicFrog) | CE et Unseen Evil : aucune licence pour leur code (seuls les fichiers Nashgore de CE sont sous MIT ; une partie du code de CE vient de DZDoom) ; données dérivées de Doom 64 ; Reloaded interdit de porter ses cartes | **ni références ni sources** : tests de compatibilité seulement (ils doivent continuer à tourner), copies de l'utilisateur lues à l'exécution, rien n'est copié dans le dépôt |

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
  contiennent les mêmes algorithmes d'origine, sauf confirmation écrite d'Erick194 ;
- shaders GLSL de GZDoom 1.9.1 modifiés par GEC (`main.fp`, `main.vp`, `func_brightmap.fp`, sans
  en-tête de licence) : **idées seulement** ; les formules viennent des shaders Kex (GPL v2+) et de
  DOOM64-RE.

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
| `src/r_data/v_palette.cpp` (`BuildDoom64Palette`) | même palette neutre, construite par le moteur en mode Doom 64 (code du projet) | GPL v3+ | — |
| `src/gamedata/textures/d64_textures.cpp` | ordre des textures et fusion des mods observés dans Kex (notes Ghidra, aucun code repris) | GPL v3+ | — |
| `src/gamedata/d64_strings.cpp` | format des textes observé dans `Doom64.kpf` ; code du projet, textes lus à l'exécution | GPL v3+ | — |
| `src/gamedata/g_mapinfo.cpp/.h` (réglages Doom 64) | clés et sens d'après Doom64EX et Kex ; code du projet | GPL v3+ | — |
| `src/playsim/doom64/d64_colors.cpp` (`D64_DrawFlash`), `doom64shared.zs` (`PlayerPawn.D64FlashColor`, `Inventory.D64RedFlash`), `doom64items.zs` (`Doom64PowerStrength`), `src/playsim/p_interaction.cpp`, `src/rendering/2d/v_blend.cpp`, `wadsrc/static/zscript/actors/inventory/inventory.zs` (compteurs et voiles pour `D64PHYSICS`) | flashs observés dans Kex (`140197240`, `14015ec10`, `14015de30`, notes Ghidra), comparés à DOOM64-RE (`ST_UpdateFlash`) et Doom64EX ; code réécrit, couche additive dessinée avec les outils 2D d'UZDoom | GPL v3+ | — |
| `src/playsim/doom64/d64_colors.cpp` (`D64SetInfraredFactor`), bonus de pouvoir de `doom64items.zs` | durées, clignotement et facteur de la visière observés dans Kex (`14015de30`, `14017f4c0`, `140160b30`, notes Ghidra) ; RE et Doom64EX comparés ; code réécrit, classes dérivées des bonus de pouvoir d'UZDoom | GPL v3+ | — |
| `wadsrc/static/filter/doom64/zscript/actors/doom64/doom64items.zs`, `wadsrc/static/filter/doom64/sndinfo.txt` (sons de ramassage), `wadsrc/static/mapinfo/doom64.txt` (numéros des objets) | quantités, frames et sons observés dans Kex (`14015de30`, table des objets, notes Ghidra), identiques à DOOM64-RE et Doom64EX ; classes écrites en ZScript à partir des objets Doom d'UZDoom ; données du jeu lues à l'exécution | GPL v3+ | — |
| `src/p_openmap.cpp` (cartes à plat), `src/gamedata/g_mapinfo.cpp` (nombres décimaux) | règles de Kex observées dans `14019a670` et `1401565c0` (notes Ghidra) ; code réécrit avec les fonctions d'UZDoom (`GetDoom64MapIndex`, `FScanner::SetNoOctals`) ; testé sur la copie d'un mod de l'utilisateur, dont rien n'est copié | GPL v3+ | — |
| `src/gamedata/textures/animations.cpp` (`ParseKexAnimDefs`) | minutage des animations d'après `P_CyclePicAnims` de Doom64EX (`p_spec.cc`), confirmé dans Kex ; code réécrit | GPL v2+ (Doom64EX) | Samuel Villarreal (Doom64EX) |
| `src/rendering/hwrenderer/scene/hw_walls.cpp` (`DoDoom64SwitchPlate`) | règles des plaques d'interrupteur de DOOM64-RE (`R_WallPrep`, `R_RenderSwitch`), confirmées dans Kex (notes Ghidra) ; idée d'un mur supplémentaire dans le rendu GL vue dans DZDoom (`gl_walls.cpp`, LGPL) ; code réécrit, rien n'est copié | GPL v3 (DOOM64-RE, référence de comportement) | — |
| `src/playsim/doom64/d64_doors.cpp`, `d64_movers.cpp`, `d64_specials.cpp`, `d64_switches.cpp` | comportement des portes, sols, plafonds, plateformes, escaliers, de l'activation des lignes et des interrupteurs de DOOM64-RE (`p_doors.c`, `p_floor.c`, `p_ceilng.c`, `p_plats.c`, `p_spec.c`, `p_switch.c`, `p_map.c`, `p_telept.c`, `p_misc.c`), confirmé dans Kex (notes Ghidra) ; code réécrit pour UZDoom, rien n'est copié | GPL v3 (DOOM64-RE, référence de comportement) | — |
| `wadsrc/static/shaders/glsl/main.fp`, `wadsrc/static/shaders_gles/glsl/main.fp` (`mirrorTexCoord`, miroir de `getTexel`) | formule de répétition en miroir de `progs/doomSceneMain.shader` (`Doom64.kpf`), portée en GLSL d'UZDoom | GPL v2 ou ultérieure (shaders de Kex) → GPL v3 | Samuel Villarreal (Copyright 2015-2019), mentionné dans les deux shaders |
| `src/rendering/hwrenderer/scene/hw_walls.cpp` (miroirs Doom 64) | murs seulement et décalage vertical en miroir vertical observés dans Kex (`1401854a0`, notes Ghidra) ; code réécrit | GPL v3+ | — |
| `src/playsim/doom64/d64_scroll.cpp` | pas des défilements et poussée du joueur observés dans Kex (notes Ghidra), identiques à DOOM64-RE (`P_UpdateSpecials`, `P_PlayerInSpecialSector`) et Doom64EX ; défilement fait par les scrollers d'UZDoom ; code réécrit, rien n'est copié | GPL v3+ | — |
| `src/playsim/p_mobj.cpp` (`FallAndSink`), `src/playsim/p_map.cpp` (`PIT_CheckThing`), `src/playsim/p_interaction.cpp` (`P_TouchSpecialThing`) : drapeau `D64PHYSICS` | gravité, distance octogonale et portée de ramassage observées dans Kex (`140153bb0`, `14017ff70`, `140164950`, `14015de30`, notes Ghidra), identiques à DOOM64-RE ; code réécrit | GPL v3+ | — |
| `src/playsim/p_mobj.cpp` (`P_XYMovement`), `src/g_game.cpp` (`d64angleturn`), `wadsrc/static/filter/doom64/zscript/actors/doom64/doom64player.zs`, `wadsrc/static/mapinfo/doom64.txt` (commandes, `nojump` / `nocrouch` / `nofreelook`) : déplacements du joueur | friction, commandes, poussée au sol et table de rotation observées dans Kex (`14017ff70`, `1401801e0`, `1401806e0`, notes Ghidra ; valeurs des tables lues dans l'exécutable), identiques à DOOM64-RE et Doom64EX ; code réécrit | GPL v3+ | — |
| `wadsrc/static/filter/doom64/zscript/actors/doom64/doom64player.zs` (`CalcHeight`, `DeathThink`, recul), `src/playsim/d_player.h` et `player.zs` (`GetDeltaViewHeight`), `wadsrc/static/filter/doom64/sndinfo.txt` (`*land`, `*grunt`) : vue du joueur | balancement, hauteur de vue, mort, phrases et recul observés dans Kex (`1401803f0`, `140180510`, `1401806e0`, `140188d70`, notes Ghidra), identiques à DOOM64-RE (sauf la vue en l'air, comme Doom64EX) ; `DeathThink` adaptée de celle d'UZDoom (même projet) ; code réécrit ; les phrases sont lues dans le `Doom64.kpf` de l'utilisateur | GPL v3+ | — |
| `src/playsim/doom64/d64_mobj.cpp`, `src/playsim/p_mobj.cpp` (`SetState`, `Tick`), `src/p_tick.cpp` : drapeau `D64LATECALL` ; `wadsrc/static/filter/doom64/zscript/actors/doom64/doom64base.zs` (classes de base) | déroulement des états (« latecall ») observé dans Kex (`14017f4c0`, `140162af0`, `140162a20`, notes Ghidra), identique à DOOM64-RE (`P_RunMobjBase`, `P_MobjThinker`, `P_SetMobjState`) ; gravité par défaut des types d'après la table des objets (RE `doominfo.c`, Kex) ; code réécrit | GPL v3+ | — |
| `wadsrc/static/filter/doom64/zscript/actors/doom64/doom64decorations.zs`, `doom64markers.zs`, `wadsrc/static/mapinfo/doom64.txt` (décorations, marqueurs), `src/maploader/doom64.cpp` (caméra, en-tête du BLOCKMAP), `src/playsim/doom64/d64_mobj.cpp` (`D64_RemoveIfStuck`) | tailles, drapeaux, alpha et états des 42 décorations et des marqueurs d'après la table des objets de Kex (`1403e9540`, `1403e31a0`), identique à DOOM64-RE (`doominfo.c`, valeurs seulement) ; objet coincé observé dans Kex (`140163410`, `140153430`, notes Ghidra), test de place de DOOM64-RE (`PB_CheckPosition`) ; brouillon des classes généré par un script du scratchpad, puis relu ; code réécrit | GPL v3+ | — |
| `src/playsim/doom64/d64_enemy.cpp` (`A_D64Explode`, `A_D64BarrelExplode`), `src/playsim/p_interaction.cpp` (hasard de la mort avec `D64LATECALL`), `doom64decorations.zs` (`Doom64ExplosiveBarrel`, `Doom64BarrelExplosion`), `doom64shared.zs` (déclaration d'`A_D64BarrelExplode`), `filter/doom64/sndinfo.txt` (`world/barrelx`) | tonneau, explosion, attaque de zone et mort observés dans Kex (`14015c900`, `140161360`, `14015ea20`, table des objets, notes Ghidra), identiques à Doom64EX (`A_BarrelExplode`, `P_RadiusAttack`) et proches de DOOM64-RE ; réapparition reprise de l'`ExplosiveBarrel` d'UZDoom (même projet) ; code réécrit, rien n'est copié | GPL v3+ | — |
| `src/gamedata/textures/d64_sprites.cpp`, `src/d_main.cpp` (sprites recolorés) | règles des palettes de sprites observées dans Kex (`1401825d0`, `14018fe90`, notes Ghidra), identiques à Doom64EX (`I_ReadImage`) ; idée de sprites recolorés à l'avance vue dans DZDoom (données GEC, rien n'est copié) ; lecture PNG écrite avec les outils d'UZDoom (`M_ReadIDAT`, `MakeRemap`) ; code réécrit | GPL v3+ | — |
| `wadsrc/static/zscript/actors/doom64/doom64shared.zs` (`D64ApplyKickback`), `wadsrc/static/zscript/actors/interaction.zs` (appel pour `D64PHYSICS`) | règle de poussée des dégâts observée dans Kex (`14015ec10`, notes Ghidra), identique à DOOM64-RE (`P_DamageMobj`, GPL v3) et, sauf la borne des monstres, à Doom64EX (GPL v2+) ; code réécrit en ZScript à côté de l'`ApplyKickback` d'UZDoom | GPL v3+ | — |
| `wadsrc/static/mapinfo/doom64.txt` (numéros d'objets, `gamedefaults`) | numéros des 107 types de la table des objets de Kex (notes Ghidra), identiques à DOOM64-RE et Doom64EX ; règles de collision et d'objets lâchés observées dans Kex ; bloc `gameinfo` recopié de `doomcommon.txt` d'UZDoom (même projet) | GPL v3+ | — |
| `src/sound/d64_sound.cpp`, `wadsrc/static/filter/doom64/sndinfo.txt` | numéros des sons, volumes et courbe d'atténuation observés dans Kex (notes Ghidra, aucun code repris) ; correspondance recoupée avec les durées des sons de la distribution DZDoom (données GEC lues pour comparaison, rien n'est copié) ; les sons eux-mêmes sont lus dans le `DOOM64.WAD` de l'utilisateur | GPL v3+ | — |
| `wadsrc_extra/static/iwadinfo.txt` (nom « DOOM 64 (Kex) »), `wadsrc/static/filter/doom64/zscript.zs` et `wadsrc/static/filter/doom64/zscript/actors/doom64/*` (classes Doom 64 compilées en mode Doom 64 seulement), `wadsrc/static/zscript/actors/doom64/doom64shared.zs` (actions, poussée et flashs pour tous les jeux) | collisions de noms constatées avec DOOM 64 CE et Unseen Evil (analyse en lecture seule de leurs fichiers, rien n'est copié) ; règles d'UZDoom pour les IWADINFO embarquées (`d_iwad.cpp`) et les lumps des filtres (`resourcefile.cpp`) | GPL v3+ | — |
| `wadsrc/static/filter/doom64/zscript/actors/doom64/doom64keys.zs` (clés, artefacts), `wadsrc/static/mapinfo/doom64.txt` (numéros 5, 6, 13, 38-40, 1042-1044), `src/playsim/doom64/d64_specials.cpp` (clés par classe ou `Species`, interrupteurs 90-92) | ramassage, verrous et interrupteurs d'artefact observés dans Kex (`14015de30`, `14017a910`, `1401624f0`, notes Ghidra) ; états et tailles lus dans la table de Kex, identiques à DOOM64-RE (`doominfo.c`, valeurs seulement) ; comparés à DOOM64-RE (`p_inter.c`, `p_spec.c`) et Doom64EX ; classes dérivées des clés de Doom d'UZDoom (même projet), règle `Species` des verrous d'UZDoom (`a_keys.cpp`) ; code réécrit, rien n'est copié | GPL v3+ | — |
| `src/playsim/doom64/d64_enemy.cpp` (passe de vue, `A_D64Look`, `A_D64Chase`, `A_D64FaceTarget`, `A_D64PosAttack`, `D64_LineAttack`, puff et sang), `src/playsim/actor.h` (`MF9_D64SEETARGET`), `src/p_tick.cpp`, `src/maploader/doom64.cpp` et `g_levellocals.h` (`Doom64BlankSides`), `wadsrc/static/zscript/actors/doom64/doom64shared.zs` (`A_D64Scream`, `A_D64Fall`), `wadsrc/static/filter/doom64/zscript/actors/doom64/doom64base.zs` (`Doom64Monster.Die`), `doom64monsters1.zs`, `filter/doom64/sndinfo.txt` (sons du Zombieman), `mapinfo/doom64.txt` (3004) | IA, vue, tirs, puff, sang et mort observés dans Kex (`14015ac70`, `14015ada0`, `14015a910`, `14015a4f0`, `14015a550`, `14015a640`, `14015a690`, `14015b070`, `14015b3a0`, `14015c890`, `1401799d0`, `140179640`, `140163800`, `1401638b0`, `14017f4c0` ; `A_Scream`, `A_XScream`, `A_Fall` décodés à la main ; tables d'objets, d'états, de directions et de volumes lues dans l'exécutable), comparés à DOOM64-RE (`p_enemy.c`, `p_shoot.c`, `p_mobj.c`, `doominfo.c`, valeurs seulement), Doom64EX et DZDoom ; `D64_Move` et `D64_NewChaseDir` sur le modèle de `P_Move` / `P_NewChaseDir` d'UZDoom (même projet) ; code réécrit, rien n'est copié | GPL v3+ | — |
| `src/playsim/doom64/d64_enemy.cpp` (`A_D64MeleeAttack`, `A_D64MissileAttack`, `D64_SpawnMissile`), `src/playsim/doom64/d64_mobj.cpp` (`D64_DeferMissileImpact`, `D64_ExplodeMissile`, impact en fin de tic), `src/playsim/p_mobj.cpp` et `p_map.cpp` (points d'accroche pour `D64LATECALL`), `src/playsim/actor.h` (`MF9_D64LATEIMPACT`), `doom64base.zs` (`Doom64Missile`), `doom64monsters1.zs` (`Doom64Imp`, `Doom64ImpBall`), `filter/doom64/sndinfo.txt` (sons de l'Imp), `mapinfo/doom64.txt` (3001) | griffe, attaque de missile, création, impact et explosion des missiles observés dans Kex (`14015b6e0`, `14015b750`, `14015ab10`, `1401639d0`, `140164fe0`, `1401538f0`, `140153bb0`, `140162d00`, `140162bb0`, notes Ghidra ; tables lues dans l'exécutable), comparés à DOOM64-RE (`p_enemy.c`, `p_mobj.c`, valeurs seulement), Doom64EX (`p_enemy.cc`, `p_mobj.cc`) et à la distribution DZDoom (`DOOM64.pk3`, données GEC lues pour comparaison, rien n'est copié) ; code réécrit sur les fonctions d'UZDoom (`P_ExplodeMissile`, `P_DoMissileDamage`) | GPL v3+ | — |
