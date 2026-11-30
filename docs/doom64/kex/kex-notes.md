# Notes de comportement — DOOM 64 Kex (Nightdive, 2020)

Ces notes décrivent le **comportement** de l'exécutable Kex, observé par rétro-ingénierie, pour
que UZDoom-64 le reproduise fidèlement. Elles ne contiennent **aucun code** de l'exécutable (code
propriétaire) : seulement des faits, des valeurs et des adresses permettant de les revérifier.

## Exécutable analysé

| Élément | Valeur |
|---|---|
| Fichier | `DOOM64_x64.exe` (installation Steam, identique à la copie de travail) |
| Taille | 6 136 320 octets |
| SHA-256 | `9fe16f104112a03313337147c3b20edb42c6691be4e09a9fe6af2bfd90d29496` |
| Base d'image | `0x140000000` (adresses ci-dessous valables pour ce fichier uniquement) |

**Origine du code** : les chemins de compilation restés dans l'exécutable
(`F:\devstuff\doom64ex\kex3_osiris\source\p_setup.cpp`) montrent que le Doom 64 de Kex est le code
de **Doom64EX porté sur le moteur Kex3**. Doom64EX est donc la bonne référence de départ ; les écarts
relevés ci-dessous priment sur EX.

## Méthode

- Ghidra 12.2 en mode headless (JDK 25, Temurin 25.0.5.1), import et auto-analyse : 13 059 fonctions.
- Script d'export `ExportKexDecomp.java` : chaînes et fonctions qui les utilisent, liste des
  fonctions, décompilation ciblée et complète. Projet et exports **hors du dépôt**
  (`D:\UZDOOM64\ghidra`).
- Particularité de l'environnement : lancé depuis une application Windows empaquetée (MSIX),
  Ghidra voit ses écritures dans `%APPDATA%` virtualisées ; avec Java 25, cela casse le module
  OSGi (Felix : « The data file must be inside the data dir »). Solution : `XDG_CONFIG_HOME`,
  `XDG_CACHE_HOME` et `TEMP` pointés vers `D:\UZDOOM64\ghidra\`.

## Fonctions repérées

| Adresse | Rôle (identifié par ses messages) |
|---|---|
| `140178df0` | `P_SetupLevel` : chargement d'une carte (`p_setup.cpp`) |
| `1401772d0` / `140177b00` / `140177890` | `P_LoadSectors` / `P_LoadSideDefs` / `P_LoadLineDefs` |
| `1401774e0` / `140176fc0` / `1401771b0` / `140177d00` | nœuds / segs / sous-secteurs / blockmap |
| `140177f30` / `14017e3c0` | `P_GroupLines` / specials au démarrage |
| `1401741a0` | chargement d'une **sauvegarde** (`p_savemgr.cpp`) |
| `140176cf0` | table de hachage des textures (`T_START`..`T_END`) |
| `140177690` | `P_LoadLeafs` |
| `140177890` | `P_LoadLineDefs` |
| `140163410` | `P_SpawnMapThing` |
| `140164a80` | `PIT_CheckLine` (collision avec les lignes) |
| `14017a910` | exécution des specials de ligne (gros aiguillage) |
| `14017dfb0` | `P_AddSectorSpecial` |
| `140155910` / `1401565c0` / `140157c80` | parseurs SKYDEFS / MAPINFO / ANIMDEFS |
| `1401933e0` / `140193cf0` / `140193180` | DOOMSND.DLS / musique (`DM_START`) / sons (`DS_START`) |
| `140031050` | variable `p_fixlineskips` (« compat_collision ») |
| `14002bd00`, `140030740`, `140032820` | variables de luminosité (`g_brightness`, `r_brightness`) |

## Questions tranchées

### 1. Flag de ligne `0x800` : bloque tous les déplacements

Dans `PIT_CheckLine`, sur une ligne à double face :
- un projectile ignore `BLOCKING` (0x1) et `BLOCKMONSTERS` (0x2), comme dans Doom ;
- **si le flag `0x800` est présent, la ligne bloque tout objet en mouvement** : projectiles,
  monstres **et joueurs** ;
- sinon, l'ouverture est calculée normalement, et la ligne est ajoutée aux lignes à déclencher si
  son special porte le bit « traverser » `0x1000` (64 au maximum, message « spechit overflow »).

⇒ Kex suit **RE** (bloque les projectiles, et même tout mouvement) et **non Doom64EX** (où `0x800`
règle l'alignement de la texture du milieu).

### 2. Mot special des lignes

`special & 0x1FF` ≥ 256 → macro d'index `(special & 0x1FF) − 256`, vérifié contre le nombre de
macros de la carte (« linedef %i has unknown macro »). Structure interne d'une ligne : flags 32 bits
à `+0x18`, special `+0x1C`, tag `+0x1E`, côtés `+0x20/+0x22`.

### 3. `P_SpawnMapThing` et options des objets

| Élément | Comportement Kex |
|---|---|
| Type 1 | mémorisé comme départ du joueur 1, pas d'objet créé ici |
| Difficulté | skill 0 et 1 → bit `0x1` ; 2 → `0x2` ; 3 et 4 → `0x4` |
| Type inconnu | message « Unknown type », objet ignoré |
| `0x20` (spawn) | objet **retenu** dans une liste (bit effacé), créé plus tard par le special 224 |
| Hauteur | sol (ou plafond si le type a `SPAWNCEILING`) + z de la carte |
| Angle | arrondi au multiple de 45° |
| `0x8` | `MF_AMBUSH` |
| `0x40` | déclencheur au toucher (`MF_TRIGTOUCH`) |
| `0x80` | déclencheur à la mort (`MF_TRIGDEATH`) |
| `0x100` | `MF_COUNTSECRET`, et le total de secrets de la carte augmente |
| `0x200` | `MF_NOINFIGHTING` |
| `0x1000` (nightmare) | **points de vie × 2** et flag d'objet `0x20000000` (aspect « nightmare ») |
| `0x10`, `0x400`, `0x800` | non testés dans cette fonction |
| Objet solide coincé | **supprimé** (« Stuck mobj… was removed »), retiré des totaux d'ennemis et d'objets |
| Durée d'état initiale | tirée au hasard avec la table `rndtable` vanilla |

### 4. Types d'objets

La table des objets de Kex compte **131 types**. Tous les types utilisés par les 40 cartes y
figurent (sauf le type 1, traité à part) : **les Lost Levels n'ajoutent aucun type d'objet.**
Index notables : 1-3 bots marines (3008-3010), 17 Cyberdemon titre (3014), 19 Mother Demon (3013),
20 caméra (0), 22 lanceur de fléchettes (2050), 23 déclencheur (89), 24 marqueur laser (90).

### 5. Specials de ligne

L'aiguillage gère **99 numéros**, exactement ceux de RE : 1-6, 8, 10, 16, 17, 19, 22, 25, 30, 31,
36-39, 43, 44, 52-54, 56-59, 66, 67, 90-94, 100, 108-110, 117-119, 121-125, 141, 200-210, 212,
214, 218-254. Les numéros 211, 213 et 215-217 n'y figurent pas (sans effet, comme dans RE).
**Les Lost Levels n'ajoutent aucun special.** Écart avec RE : **le special 30 est implémenté**,
comme dans Doom64EX.

### 6. Hachage des textures

Formule identique à celle du wadgen de Doom64EX (départ `0x4E67C6A7` = 1315423911,
`h ^= toupper(c) + h·32 + (h >> 2)` sur 8 caractères au plus, 16 bits). La table suit l'ordre des
lumps entre `T_START` et `T_END`. La recherche est **linéaire depuis le début** : en cas de
collision, **la première texture gagne** ; un hachage inconnu donne la texture d'index 0 (« ? »).
Utilisée pour les textures des côtés et pour les sols/plafonds des secteurs.

### 7. Filtrage des textures et shaders

La variable `r_filtering` (enregistrée en `140032e20`, option de menu « Filtrage : ») vaut **1 par
défaut** ; sa description indique qu'à 0 le filtrage « au plus proche » est utilisé. Les shaders
`progs/doomSceneFilter` (filtre 3 points de la N64) et `progs/doomSceneNoFilter` sont chargés en
`140032580` et `140032660`. `st_hudlinearfilter` (`140033610`) vaut 0 : HUD sans filtrage linéaire.
**Par défaut, Kex dessine donc le monde avec le filtre 3 points.** Les sources de ces shaders, sous
GPL v2+, sont décrites dans [kex-shaders.md](kex-shaders.md).

### 8. Textures : liste, mods, décodage, animations

- **Liste** : `R_InitTextures` (`140182fa0`) prend les lumps entre `T_START` et `T_END` dans l'ordre
  du répertoire, lit seulement la taille (en-tête PNG), met les traductions de texture et de palette à
  l'identité et retient `firstSWX` (premier nom en « SWX », n° 332 dans l'IWAD). Le hachage
  (`140176cf0`) est reconstruit à chaque niveau ; côtés (`140177b00`) et secteurs (`1401772d0`)
  cherchent dans l'ordre (premier trouvé, inconnu → 0).
- **Mods** : `W_Init` (`140199240`) exige les sections de l'IWAD ; pour un PWAD, `T_START`/`TT_START`,
  `S_START`/`SS_START`, `DM_`, `DS_` sont acceptés. La fusion (`14019bc60`) retire de la section T
  toute texture de même nom qu'une texture du PWAD, puis insère les textures du PWAD à la fin de la
  section, dans leur ordre.
- **Décodage** (`1401825d0`, libpng 1.6.12) à la demande : PNG 4 bits → palette N = entrées
  N×16..N×16+15 du PLTE (palette 0 si trop court) ; PNG 8 bits, N = 1 à 15 → lump `PAL` + 4 lettres
  + N (ex. `PALSARG1`) ; N = 16 = mode synthétique des objets « nightmare ». Transparence = `tRNS`
  seulement. Mode opaque (`1400973d0`) pour les murs sauf `ML_DRAWMASKED` ou `BLANK` (n° 1).
- **Mémoire vidéo** (`140183d30`) : 4 pages de 1024×1024 RGBA8 (tableau « DoomVirtualTexture »),
  adresse = décalage linéaire, remplacement des blocs les moins utilisés.
- **Animations** : lecteur ANIMDEFS `140157c80` (`animpic`, `restartdelay`, `frames`, `speed`,
  `rewind`, `cyclepalettes` ; mots inconnus ignorés) ; préparation au chargement du niveau
  (`14017a470`, image courante −1) ; chaque tic (`14017d950`, appelé par `P_Ticker`) : la pause
  `restartdelay` décompte d'abord, puis un pas toutes les speed + 1 tics ; image = base + n° (lumps
  consécutifs) ou, avec `cyclepalettes`, palette = n° ; en fin : pause, puis aller-retour (`rewind`)
  ou retour à l'image 0.
- **Interrupteurs** (`14017a910`) : flags 0x2000 / 0x4000 / 0x6000 = haut / bas / milieu ; nouvelle
  texture `((tex − firstSWX) ^ 1) + firstSWX` ; retour après 15 tics (`14017e720`).
- **Sol liquide** (flag de secteur 4) : seconde couche = texture + 1, défilement +0,5 par tic.

## Chargement d'une carte (`140178df0`, analyse de la phase 2)

- Ordre : table des textures, ouverture du WAD imbriqué, MACROS, VERTEXES, SECTORS, SIDEDEFS,
  LINEDEFS, SSECTORS, BLOCKMAP, NODES, SEGS, LEAFS, REJECT, LIGHTS, regroupement des lignes, THINGS,
  préchargement des textures, animations, specials.
- Kex utilise **les nœuds, segs, sous-secteurs et LEAFS de la carte** (pas de reconstruction).
- BLOCKMAP lu tel quel : ses listes sont parcourues dès le premier élément (pas de 0 à sauter).
- SECTORS : textures de sol et de plafond par hachage ; la texture de plafond sert aussi à
  retrouver la définition du ciel (SKYDEFS).
- THINGS : le type 1 mémorise le départ du joueur ; angle = `(angle / 45) × 45°` ; un objet dont le
  bit de difficulté manque n'est pas créé ; bit `0x20` : mis en réserve pour le special 224.

## Luminosité (étape 2.4)

- `g_brightness` (`140727e90`, 0-100, défaut « 50 ») : `140160a00` recalcule la table de lumières
  avec le facteur `(max(g_brightness, amplificateur) + 100) / 100` (gris : `min(255, i × f)` tronqué ;
  couleurs : HSV flottant `14006f460` / `14006f6a0`, valeur × f plafonnée à 1).
- `r_brightness` (`140728e30`, 0-2, défaut « 1.0 ») : `14018a390` / `14018a490`, appelé après la scène
  3D et avant l'interface (`14017f280`) : rectangle plein écran gris `min(r, 1) × 255`, mélange
  source `DST_COLOR`, destination `ONE` (table `1400cd9b0`), puis une seconde passe avec `r − 1`.
- `r_filtering` : défaut « 1 » (filtre 3 points).

## Restant à étudier (au moment d'implémenter, avec le projet Ghidra conservé)

- Paramètres exacts des specials 6, 22, 30, 66 et 67 (RE et EX divergent) — phase 4.
- Calcul de `uFogNear` et
  `uFogFar` (bloc `PostProcess_DoomFog`, structure enregistrée en `14018b0a0` / `14018b260`) à partir
  du `fogfactor` des SKYDEFS — phase 5.
- Musique : traitement des événements de boucle MIDI (`FF 7F`) et usage de DOOMSND.DLS — phase 7.
- Effet exact de `p_fixlineskips` / `compat_collision` — phase 4.
- Parseurs SKYDEFS / MAPINFO / ANIMDEFS : clés et valeurs par défaut — phases 1 et 5.

Pour une nouvelle requête sans refaire l'analyse : relancer Ghidra headless avec
`-process DOOM64_x64.exe -noanalysis -postScript …` sur le projet `D:\UZDOOM64\ghidra\Doom64Kex`.
