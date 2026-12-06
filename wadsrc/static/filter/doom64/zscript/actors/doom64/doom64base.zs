/*
** doom64base.zs
**
** [UZDoom-64] Base classes of the DOOM 64 things.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Checked in the Kex engine (game tic 14017f4c0, P_SetMobjState 140162af0,
** thing table 1403e9540), DOOM64-RE (p_base.c, p_mobj.c, doominfo.c),
** Doom64EX and DZDoom:
** - D64PHYSICS: the Kex gravity (-2, then -0.75 per tic), thing collision,
**   pickup reach and floor friction (src/playsim/p_mobj.cpp, p_map.cpp), and
**   the damage thrust (D64ApplyKickback, doom64shared.zs);
** - D64LATECALL: the Kex state timing (src/playsim/doom64/d64_mobj.cpp): one
**   state change per tic, the action played once all the things have moved,
**   a state of 0 tics lasting 1 tic, 0 or 1 tic less on the first death
**   state;
** - in the DOOM 64 thing table, the monsters fall (except the Cacodemon, the
**   Lost Soul and the Pain Elemental), the missiles and the other things do
**   not (except the floor fire of the Mother Demon).
**
** Like all the DOOM 64 classes, they are only compiled in DOOM 64 mode
** (filter/doom64/zscript.zs). Mods for DOOM 64 can inherit from them in ZScript
** or DECORATE; in any game, an actor can also set the two flags itself and use
** the DOOM 64 actions (zscript/actors/doom64/doom64shared.zs).
**
*/

class Doom64Monster : Actor
{
	Default
	{
		Monster;
		+D64PHYSICS
		+D64LATECALL
	}
}

class Doom64Missile : Actor
{
	Default
	{
		Projectile;
		+D64PHYSICS
		+D64LATECALL
	}
}

class Doom64Decoration : Actor
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
	}
}
