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
**   pickup reach and floor friction (src/playsim/p_mobj.cpp, p_map.cpp);
** - D64LATECALL: the Kex state timing (src/playsim/doom64/d64_mobj.cpp): one
**   state change per tic, the action played once all the things have moved,
**   a state of 0 tics lasting 1 tic, 0 or 1 tic less on the first death
**   state;
** - in the DOOM 64 thing table, the monsters fall (except the Cacodemon, the
**   Lost Soul and the Pain Elemental), the missiles and the other things do
**   not (except the floor fire of the Mother Demon).
**
** Mods can inherit from these classes in ZScript or DECORATE, or set the two
** flags on their own actors.
**
** The DOOM 64 actions are native (src/playsim/doom64/d64_enemy.cpp) and can be
** used by any actor.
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

extend class Actor
{
	// Radius attack of the DOOM 64 explosions (Kex engine 140161360), from this
	// thing on behalf of its target. Returns the number of things hurt.
	native int A_D64Explode(int damage = 128);

	// Barrel explosion (Kex engine 14015c900): death sound, explosion thing,
	// radius attack of 128.
	native void A_D64BarrelExplode(class<Actor> spawntype = "Doom64BarrelExplosion");
}
