/*
** d64_scroll.h
**
** [UZDoom-64] DOOM 64 scrolling walls, floors and ceilings.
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

// Starts the scrolling of the walls, floors and ceilings that have the DOOM 64
// scroll flags. Called when a DOOM 64 map is loaded.
void D64_SpawnScrollers(FLevelLocals *Level);

// Pushes a player standing on a scrolling floor. Called each tic for every
// player; does nothing outside DOOM 64 maps.
void D64_PlayerInSpecialSector(player_t *player);
