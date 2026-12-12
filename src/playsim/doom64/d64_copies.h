/*
** d64_copies.h
**
** [UZDoom-64] DOOM 64 line specials that copy the data of a sector to
** others (220 to 223) or set a colour of sectors (205 to 209).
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

// What D64_ModifySector copies, in the order of the Kex engine (140162740).
enum ED64ModifySector
{
	D64_MODS_LIGHTS,	// 222: the five colours
	D64_MODS_FLATS,		// 223: floor and ceiling textures
	D64_MODS_SPECIAL,	// 221: special, then its light thinker
	D64_MODS_FLAGS,		// 220: DOOM 64 flags
};

// Copies from the first sector whose tag is the macro integer (special 204)
// to every sector of the tag. True when there was at least one sector to
// copy to.
bool D64_ModifySector(FLevelLocals *Level, int tag, ED64ModifySector type);

// Specials 205 to 209: colour 'which' (D64_LIGHT_FLOOR...) of every sector
// of the tag becomes the light table entry given by the macro integer. True
// when the tag has a sector.
bool D64_ModifySectorColor(FLevelLocals *Level, int tag, int which);
