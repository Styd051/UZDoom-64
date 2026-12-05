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
**   the damage thrust (D64ApplyKickback below);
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

	// Light factor of the light amplification visor (300 when picked up, then
	// lowered by 4 per tic once it runs out; 0 without it). The DOOM 64 map
	// colours use the greater of it and the brightness setting, plus 100
	// (Kex engine 140160b30; src/playsim/doom64/d64_colors.cpp).
	native void D64SetInfraredFactor(int factor);

	// Damage thrust of the Kex engine (P_DamageMobj 14015ec10), which is that of
	// DOOM64-RE and Doom64EX, for the things with D64PHYSICS (ApplyKickback,
	// interaction.zs). Written for UZDoom: no code is copied.
	// - thrust = damage x 25 / mass, in whole units per tic (rounded down);
	//   UZDoom: damage x 12.5 / mass, up to 32;
	// - a thing killed by under 40 damage, more than 64 units above what hurt it,
	//   falls forwards one time in two: 4 times the thrust, towards it; UZDoom
	//   also needs a thrust under 10 and a thing that falls;
	// - then a player goes no faster than 16 units per tic on each axis (the
	//   monsters have no limit; Doom64EX holds every thing to 16);
	// - the angle is the one from the origin to the thing (0 if they are at the
	//   same spot, as in the Kex engine; UZDoom chooses at random).
	// kickback is UZDoom's (the weapon's, 100 by default; 0 for the chainsaw, which
	// pushes nothing in the Kex engine either): the Kex thrust is for 100.
	void D64ApplyKickback(Actor inflictor, Actor origin, int damage, int kickback, double ang)
	{
		if (Mass <= 0 || damage <= 0)
		{
			return;
		}

		// 16.16 fixed point, as in the Kex engine.
		double fixed = floor(damage * 1638400. * kickback / (100. * Mass));
		if (damage < 40 && damage > health && pos.Z - origin.pos.Z > 64
			&& !bNoForwardFall && (inflictor == null || !inflictor.bNoForwardFall)
			&& random[Kickback](0, 1))
		{
			ang += 180.;
			fixed *= 4;
		}
		Thrust(floor(fixed / 65536.), ang);

		if (player != null)
		{
			Vel.X = clamp(Vel.X, -16., 16.);
			Vel.Y = clamp(Vel.Y, -16., 16.);
		}
	}
}
