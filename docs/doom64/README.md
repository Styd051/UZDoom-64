# UZDoom-64 — documentation du support DOOM 64

Objectif du projet : ajouter à UZDoom le support natif de **DOOM 64**, en chargeant directement le
`DOOM64.WAD` du remaster Kex (Nightdive, 2020), avec un rendu et un gameplay fidèles à Kex/N64 et les
options modernes d'UZDoom en plus. Le travail se fait sur la branche `doom64`.

## Documents

| Document | Contenu |
|---|---|
| [journal.md](journal.md) | Journal du projet, étape par étape (ce qui a été fait, testé, validé) |
| [specs.md](specs.md) | Spécifications techniques de Doom 64 : formats de carte, specials, macros, rendu, objets, audio |
| [analyses.md](analyses.md) | Analyses des moteurs (UZDoom, Doom64EX, DOOM64-RE, DZDoom) et des données Kex |
| [kex/kex-notes.md](kex/kex-notes.md) | Notes de comportement tirées de l'analyse Ghidra de `DOOM64_x64.exe` |
| [kex/kex-shaders.md](kex/kex-shaders.md) | Shaders de Kex (`Doom64.kpf`, GPL v2+) : couleur, brouillard, filtre 3 points, miroirs ; compatibilité avec UZDoom ; comparaison avec DZDoom |
| [legal/provenance.md](legal/provenance.md) | Provenance et licences de tout code ou algorithme repris |

## Règles du projet

- **Aucune donnée du jeu dans le dépôt** : `DOOM64.WAD`, `Doom64.kpf` et `DOOMSND.DLS` sont lus à
  l'exécution depuis l'installation de l'utilisateur.
- **Aucun code de Kex** : l'exécutable est analysé pour en décrire le comportement, jamais copié.
  Exception : les sources des shaders de `Doom64.kpf` sont sous GPL v2+ ; leurs algorithmes peuvent
  être portés, avec attribution.
- **Licences** : seul du code compatible GPLv3 entre dans UZDoom-64 (voir `legal/provenance.md`).
- **Méthode** : une petite étape à la fois. Le moteur est compilé puis testé après chaque
  modification (lancement automatique, test de l'utilisateur, non-régression sur Doom, Doom II,
  Heretic et Hexen), et rien n'avance sans validation.
- **Mises à jour d'UZDoom** : entre deux étapes, `trunk` ← `upstream/trunk` en avance rapide, puis
  fusion de `trunk` dans `doom64`, suivie de la recompilation et des tests.

## Légende de fiabilité (utilisée dans `specs.md`)

| Marque | Signification |
|---|---|
| **[données]** | vérifié directement dans `DOOM64.WAD` / `Doom64.kpf` (Kex) |
| **[Ghidra]** | vérifié dans `DOOM64_x64.exe` (voir `kex/kex-notes.md`) |
| **[RE]** / **[EX]** | d'après le code de DOOM64-RE / Doom64EX ; à revérifier au moment d'implémenter |
