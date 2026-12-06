/*
** d64_colors.h
**
** [UZDoom-64] DOOM 64 sector and wall colours.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
*/

#pragma once

struct FLevelLocals;
struct player_t;
class F2DDrawer;

// Computes the colours of the sectors and walls of a DOOM 64 map from its
// light table (FLevelLocals::Doom64Lights) and a light factor in percent
// (the Kex engine's: brightness setting + 100; by default, the setting's).
void D64_UpdateColors(FLevelLocals *Level, float factor = -1.f);

// Starts the fade-in of the light at the beginning of a DOOM 64 map.
void D64_StartFadeIn(FLevelLocals *Level);

// Adds the Kex engine's flash colour (pickups, damage, power-ups) of a player
// with D64PHYSICS to the 3D view. Called once the view is drawn, before the
// display brightness.
void D64_DrawFlash(F2DDrawer *drawer, player_t *player);

// Brightens the 3D view like the Kex engine's display brightness setting.
// Called once the view is drawn, before the status bar, automap and menus.
// Left out while the console player's invulnerability flash is shown, as in Kex.
void D64_DrawDisplayBrightness(F2DDrawer *drawer, player_t *player);
