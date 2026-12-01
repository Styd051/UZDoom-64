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
class F2DDrawer;

// Computes the colours of the sectors and walls of a DOOM 64 map from its
// light table (FLevelLocals::Doom64Lights) and a light factor in percent
// (the Kex engine's: brightness setting + 100; by default, the setting's).
void D64_UpdateColors(FLevelLocals *Level, float factor = -1.f);

// Starts the fade-in of the light at the beginning of a DOOM 64 map.
void D64_StartFadeIn(FLevelLocals *Level);

// Brightens the 3D view like the Kex engine's display brightness setting.
// Called once the view is drawn, before the status bar, automap and menus.
void D64_DrawDisplayBrightness(F2DDrawer *drawer);
