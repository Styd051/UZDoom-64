/*
** d64_copies.cpp
**
** [UZDoom-64] DOOM 64 line specials that copy the data of a sector to
** others (220 to 223) or set a colour of sectors (205 to 209). The macros
** use them to change a room at once: its colours, textures, flags or light
** special.
**
** Behaviour of the Kex engine (140162740 for the copies, 1401628f0 for the
** colours; see docs/doom64/kex/kex-notes.md, "Copies"), compared with
** DOOM64-RE (P_ModifySector, P_ModifySectorColor) and Doom64EX. Written for
** UZDoom: no code is copied.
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

#include "doomdef.h"
#include "g_levellocals.h"

#include "d64_defs.h"
#include "d64_lights.h"
#include "d64_macros.h"
#include "d64_copies.h"

// A DOOM 64 sector has a single tag, compared as it is: tag 0 included.
static int D64_SectorTag(const sector_t *sec)
{
	return sec->Level->GetFirstSectorTag(sec);
}

//==========================================================================
//
// D64_ModifySector
//
// The source is the first sector (lowest number) whose tag is the macro
// integer; the copies go to every sector whose tag is the line's, in the
// order of their numbers, as in the Kex engine. Special 221 always starts
// the light thinker of the special copied, even when the sector had the
// same special (Kex engine and Doom64EX; DOOM64-RE only when it changes).
// The colours of 222 are computed again at the end of the tic
// (D64_RefreshColors), so they show at once, without a fade.
//
//==========================================================================

bool D64_ModifySector(FLevelLocals *Level, int tag, ED64ModifySector type)
{
	const int value = D64_MacroInteger();
	sector_t *src = nullptr;
	for (auto &sec : Level->sectors)
	{
		if (D64_SectorTag(&sec) == value)
		{
			src = &sec;
			break;
		}
	}
	if (src == nullptr) return false;

	const unsigned srcnum = src->Index();
	bool done = false;
	for (auto &sec : Level->sectors)
	{
		if (D64_SectorTag(&sec) != tag) continue;
		done = true;
		const unsigned secnum = sec.Index();

		switch (type)
		{
		case D64_MODS_LIGHTS:
		{
			auto &colors = Level->Doom64SectorLights;
			for (int k = 0; k < D64_NUMSECTORLIGHTS; k++)
			{
				const unsigned dslot = secnum * D64_NUMSECTORLIGHTS + k, sslot = srcnum * D64_NUMSECTORLIGHTS + k;
				if (dslot < colors.Size() && sslot < colors.Size()) colors[dslot] = colors[sslot];
			}
			Level->Doom64ColorsDirty = true;
			break;
		}

		case D64_MODS_FLATS:
			sec.SetTexture(sector_t::ceiling, src->GetTexture(sector_t::ceiling));
			sec.SetTexture(sector_t::floor, src->GetTexture(sector_t::floor));
			break;

		case D64_MODS_SPECIAL:
			D64_SetSectorSpecial(&sec, D64_GetSectorSpecial(src));
			D64_AddSectorSpecial(&sec);
			break;

		case D64_MODS_FLAGS:
			if (secnum < Level->Doom64SectorFlags.Size() && srcnum < Level->Doom64SectorFlags.Size())
			{
				Level->Doom64SectorFlags[secnum] = Level->Doom64SectorFlags[srcnum];
			}
			break;
		}
	}
	return done;
}

//==========================================================================
//
// D64_ModifySectorColor
//
// Kex engine: colour 'which' of the sectors of the tag = macro integer, for
// 205 (floor), 206 (ceiling), 207 (things), 208 (upper walls) and 209
// (lower walls). DOOM64-RE passes the arguments the other way round (the
// macro integer picks the colour and gets a constant); Doom64EX does as the
// Kex engine. No map uses them.
//
//==========================================================================

bool D64_ModifySectorColor(FLevelLocals *Level, int tag, int which)
{
	const uint16_t value = (uint16_t)D64_MacroInteger();
	auto &colors = Level->Doom64SectorLights;
	bool done = false;
	for (auto &sec : Level->sectors)
	{
		if (D64_SectorTag(&sec) != tag) continue;
		done = true;
		const unsigned slot = sec.Index() * D64_NUMSECTORLIGHTS + which;
		if (slot < colors.Size()) colors[slot] = value;
		Level->Doom64ColorsDirty = true;
	}
	return done;
}
