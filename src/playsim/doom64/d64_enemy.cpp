/*
** d64_enemy.cpp
**
** [UZDoom-64] Actions of DOOM 64 things: explosions.
**
** Behaviour of the Kex engine (radius attack 140161360, barrel 14015c900,
** docs/doom64/kex/kex-notes.md, "Tonneau et explosions"), which is that of
** Doom64EX (P_RadiusAttack, A_BarrelExplode). DOOM64-RE (p_map.c,
** p_enemy.c) differs only by the range searched and the place of the barrel's
** explosion. Written for UZDoom: no code is copied.
**
** Radius attack (A_D64Explode, 128 in the DOOM 64 data):
** - only the shootable things linked in the blockmap whose centre is in a block
**   of the map's own BLOCKMAP covered by the explosion's range are seen
**   (DOOM64-RE widens the range by 32 units, the Kex engine does not);
** - distance = the larger of |dx| and |dy| minus the thing's radius, in whole
**   units (rounded down), at least 0; there is no height test;
** - a thing at a distance below the damage that sees the explosion takes
**   damage - distance; the inflictor is the exploding thing, the source its
**   target;
** - things with NORADIUSDMG (the Cyberdemon of DOOM 64) are spared; the Lost
**   Soul and Pain Elemental rule comes with them.
**
** Barrel (A_D64BarrelExplode): its death sound, the explosion thing 1 unit
** east and north of it, twice its height above its feet (a dead thing is a
** quarter of its height: 25 units for the barrel; DOOM64-RE: half its full
** height, at its centre), then the radius attack of 128.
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

#include <algorithm>

#include "actor.h"
#include "info.h"
#include "p_local.h"
#include "s_sound.h"
#include "g_levellocals.h"
#include "actorinlines.h"
#include "vm.h"

//==========================================================================
//
// D64_RadiusAttack
//
// Returns the number of things that took damage.
//
//==========================================================================

static int D64_RadiusAttack(AActor *spot, AActor *source, int damage)
{
	FLevelLocals *Level = spot->Level;
	if (damage <= 0)
	{
		return 0;
	}

	// The map's own BLOCKMAP (DOOM 64 maps), else UZDoom's.
	double ox, oy;
	int width, height;
	if (Level->Doom64BlockmapSize[0] > 0 && Level->Doom64BlockmapSize[1] > 0)
	{
		ox = Level->Doom64BlockmapOrigin[0];
		oy = Level->Doom64BlockmapOrigin[1];
		width = Level->Doom64BlockmapSize[0];
		height = Level->Doom64BlockmapSize[1];
	}
	else
	{
		ox = Level->blockmap.bmaporgx;
		oy = Level->blockmap.bmaporgy;
		width = Level->blockmap.bmapwidth;
		height = Level->blockmap.bmapheight;
	}

	const double x = spot->X(), y = spot->Y();
	const int xl = int(floor((x - damage - ox) / 128.)), xh = int(floor((x + damage - ox) / 128.));
	const int yl = int(floor((y - damage - oy) / 128.)), yh = int(floor((y + damage - oy) / 128.));

	// The things in the order the Kex engine meets them: block by block, rows first.
	struct Target { AActor *mo; int bx, by; };
	TArray<Target> targets;
	auto it = Level->GetThinkerIterator<AActor>();
	AActor *mo;
	while ((mo = it.Next()) != nullptr)
	{
		if (!(mo->flags & MF_SHOOTABLE) || (mo->flags & MF_NOBLOCKMAP))
		{
			continue;
		}
		if ((mo->flags3 & MF3_NORADIUSDMG) && !(spot->flags4 & MF4_FORCERADIUSDMG))
		{
			continue;
		}
		const int bx = int(floor((mo->X() - ox) / 128.)), by = int(floor((mo->Y() - oy) / 128.));
		if (bx < 0 || bx >= width || by < 0 || by >= height || bx < xl || bx > xh || by < yl || by > yh)
		{
			continue;
		}
		targets.Push({ mo, bx, by });
	}
	std::stable_sort(targets.begin(), targets.end(), [](const Target &a, const Target &b)
	{
		return a.by != b.by ? a.by < b.by : a.bx < b.bx;
	});

	int count = 0;
	for (auto &t : targets)
	{
		AActor *thing = t.mo;
		if ((thing->ObjectFlags & OF_EuthanizeMe) || !(thing->flags & MF_SHOOTABLE))
		{
			continue;
		}
		const double dist = max(fabs(thing->X() - x), fabs(thing->Y() - y)) - thing->radius;
		const int idist = max(0, int(floor(dist)));
		if (idist >= damage)
		{
			continue;
		}
		if (P_CheckSight(thing, spot, SF_IGNOREVISIBILITY | SF_IGNOREWATERBOUNDARY))
		{
			const int prehealth = thing->health;
			const int newdam = P_DamageMobj(thing, spot, source, damage - idist, NAME_None, DMG_EXPLOSION);
			P_TraceBleed(newdam > 0 ? newdam : damage - idist, thing, spot);
			if (thing->health < prehealth)
			{
				count++;
			}
		}
	}
	return count;
}

//==========================================================================
//
// A_D64Explode
//
// The radius attack of DOOM 64 explosions (rockets, barrels), from this thing,
// on behalf of its target.
//
//==========================================================================

DEFINE_ACTION_FUNCTION(AActor, A_D64Explode)
{
	PARAM_SELF_PROLOGUE(AActor);
	PARAM_INT(damage);
	ACTION_RETURN_INT(D64_RadiusAttack(self, self->target, damage));
}

//==========================================================================
//
// A_D64BarrelExplode
//
//==========================================================================

DEFINE_ACTION_FUNCTION(AActor, A_D64BarrelExplode)
{
	PARAM_SELF_PROLOGUE(AActor);
	PARAM_CLASS(spawntype, AActor);

	S_Sound(self, CHAN_VOICE, 0, self->DeathSound, 1, ATTN_NORM);
	if (spawntype != nullptr)
	{
		Spawn(self->Level, spawntype, self->Pos() + DVector3(1, 1, self->Height * 2), ALLOW_REPLACE);
	}
	D64_RadiusAttack(self, self->target, 128);
	return 0;
}
