/*
** d64_scroll.cpp
**
** [UZDoom-64] DOOM 64 scrolling walls, floors and ceilings.
**
** Behaviour of the Kex engine (P_UpdateSpecials 14017d950 and
** P_PlayerInSpecialSector 14017dd30, docs/doom64/kex/kex-notes.md,
** "Défilements, miroirs et sols liquides"), which is that of DOOM64-RE.
** Written for UZDoom: no code is copied.
**
** - Walls: the front side of a line with a scroll flag moves 1 unit per tic
**   (x offset + 1 to the right, - 1 to the left; y offset + 1 up, - 1 down),
**   all its sections together.
** - Floors and ceilings with the floor or ceiling scroll flag move 1 unit per
**   tic, 3 with the fast flag: x offset + to the left (west), - to the right;
**   y offset + up (north), - down. UZDoom maps the flat offsets to the
**   texture like the Kex engine (u = x + x offset, v = -y + y offset).
** - A player standing on a scrolling floor gets 0.125 unit per tic of speed
**   (0.375 with the fast flag) in the scroll direction. Monsters and items
**   are not pushed.
**
** UZDoom's scrollers do the moving: they are interpolated and saved with the
** game.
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

#include "actor.h"
#include "d_player.h"
#include "g_levellocals.h"
#include "p_spec.h"
#include "a_scroll.h"
#include "actorinlines.h"

#include "d64_defs.h"
#include "d64_scroll.h"

static constexpr uint32_t D64_ML_SCROLL = D64_ML_SCROLLRIGHT | D64_ML_SCROLLLEFT | D64_ML_SCROLLUP | D64_ML_SCROLLDOWN;

// Speed of a scrolling floor or ceiling, and push given to the player
// (Kex: 0x2000, 0x6000 with the fast flag; DOOM64-RE: 0x1000 for 2 vblanks).
static constexpr double D64_FLATSCROLL_SPEED = 1.;
static constexpr double D64_FLATSCROLL_FASTSPEED = 3.;
static constexpr double D64_FLOORPUSH = 0.125;
static constexpr double D64_FLOORPUSH_FAST = 0.375;

// -1, 0 or 1 from two opposite flags (both set: they cancel, as in the Kex engine).
static int D64_ScrollDir(unsigned flags, unsigned plus, unsigned minus)
{
	return ((flags & plus) ? 1 : 0) - ((flags & minus) ? 1 : 0);
}

//==========================================================================
//
// D64_SpawnScrollers
//
//==========================================================================

void D64_SpawnScrollers(FLevelLocals *Level)
{
	const unsigned numlines = min(Level->lines.Size(), Level->Doom64LineFlags.Size());
	for (unsigned i = 0; i < numlines; i++)
	{
		const uint32_t flags = Level->Doom64LineFlags[i];
		side_t *side = Level->lines[i].sidedef[0];
		if (!(flags & D64_ML_SCROLL) || side == nullptr) continue;

		const int dx = D64_ScrollDir(flags, D64_ML_SCROLLRIGHT, D64_ML_SCROLLLEFT);
		const int dy = D64_ScrollDir(flags, D64_ML_SCROLLUP, D64_ML_SCROLLDOWN);
		if (dx != 0 || dy != 0)
		{
			Level->CreateThinker<DScroller>(EScroll::sc_side, (double)dx, (double)dy, nullptr, nullptr, side, 0);
		}
	}

	const unsigned numsectors = min(Level->sectors.Size(), Level->Doom64SectorFlags.Size());
	for (unsigned i = 0; i < numsectors; i++)
	{
		const uint16_t flags = Level->Doom64SectorFlags[i];
		if (!(flags & (D64_MS_SCROLLFLOOR | D64_MS_SCROLLCEILING))) continue;

		const double speed = (flags & D64_MS_SCROLLFAST) ? D64_FLATSCROLL_FASTSPEED : D64_FLATSCROLL_SPEED;
		const double dx = speed * D64_ScrollDir(flags, D64_MS_SCROLLLEFT, D64_MS_SCROLLRIGHT);
		const double dy = speed * D64_ScrollDir(flags, D64_MS_SCROLLUP, D64_MS_SCROLLDOWN);
		if (dx == 0 && dy == 0) continue;

		sector_t *sec = &Level->sectors[i];
		if (flags & D64_MS_SCROLLFLOOR) Level->CreateThinker<DScroller>(EScroll::sc_floor, dx, dy, nullptr, sec, nullptr, 0);
		if (flags & D64_MS_SCROLLCEILING) Level->CreateThinker<DScroller>(EScroll::sc_ceiling, dx, dy, nullptr, sec, nullptr, 0);
	}
}

//==========================================================================
//
// D64_PlayerInSpecialSector
//
// Only the push of the scrolling floors for now; the secret and damage
// flags of the sectors come with the other sector specials (phase 4).
//
//==========================================================================

void D64_PlayerInSpecialSector(player_t *player)
{
	AActor *mo = player->mo;
	if (mo == nullptr || mo->Level->maptype != MAPTYPE_DOOM64) return;

	const sector_t *sec = mo->Sector;
	const unsigned index = sec->Index();
	if (index >= mo->Level->Doom64SectorFlags.Size()) return;
	const uint16_t flags = mo->Level->Doom64SectorFlags[index];
	if (!(flags & D64_MS_SCROLLFLOOR)) return;

	// Not all the way down yet: the Kex engine compares with the floor of the sector.
	if (!mo->isAtZ(sec->floorplane.ZatPoint(mo))) return;

	const double push = (flags & D64_MS_SCROLLFAST) ? D64_FLOORPUSH_FAST : D64_FLOORPUSH;
	mo->Vel.X += push * D64_ScrollDir(flags, D64_MS_SCROLLRIGHT, D64_MS_SCROLLLEFT);
	mo->Vel.Y += push * D64_ScrollDir(flags, D64_MS_SCROLLUP, D64_MS_SCROLLDOWN);
}
