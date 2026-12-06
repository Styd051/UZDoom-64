/*
** doom64monsters1.zs
**
** [UZDoom-64] DOOM 64 monsters (1): the Zombieman, the bullet puff and the
** blood.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Checked in the Kex engine (thing and state tables 1403e9540 / 1403e31a0,
** sounds in its own numbering, A_PosAttack 14015b3a0, P_SpawnPuff and
** P_SpawnBlood of P_LineAttack 1401799d0, A_Pain 14015c890, A_Scream,
** A_XScream, A_Fall), DOOM64-RE (doominfo.c, p_enemy.c, p_mobj.c, same
** values), Doom64EX and DZDoom (docs/doom64/kex/kex-notes.md, "IA des
** monstres"). The AI is that of the Kex engine (A_D64Look, A_D64Chase,
** d64_enemy.cpp).
**
*/

// 3004, MT_POSSESSED1: 20 health, radius 32, height 87, speed 8, pain 200 in
// 256; drops a clip at its death.
class Doom64ZombieMan : Doom64Monster
{
	Default
	{
		Health 20;
		Radius 32;
		Height 87;
		Mass 100;
		Speed 8;
		PainChance 200;
		SeeSound "doom64/possessed/sight";
		AttackSound "doom64/possessed/attack";
		PainSound "doom64/monster/pain";
		DeathSound "doom64/possessed/death";
		ActiveSound "doom64/possessed/active";
		Obituary "$OB_ZOMBIE";
		Tag "$FN_ZOMBIE";
		DropItem "Doom64Clip";
	}
	States
	{
	Spawn:
		POSS AB 10 A_D64Look;
		Loop;
	See:
		POSS AABBCCDD 4 A_D64Chase;
		Loop;
	Missile:
		POSS E 10 A_D64FaceTarget;
		POSS F 8 A_D64PosAttack("Doom64BulletPuff");
		POSS E 8;
		Goto See;
	Pain:
		POSS G 3;
		POSS G 3 A_Pain;
		Goto See;
	Death:
		POSS H 5;
		POSS I 5 A_D64Scream;
		POSS J 5 A_D64Fall;
		POSS K 5;	// the death trigger comes with step 3.15
		POSS L -1;
		Stop;
	XDeath:
		POSS M 5;
		POSS N 5 A_XScream;
		POSS O 5 A_D64Fall;
		POSS PQRS 5;
		POSS T 5;	// the death trigger comes with step 3.15
		POSS U -1;
		Stop;
	}
}

// MT_SMOKE_SMALL: the puff of the bullets on walls and on things that do not
// bleed; it rises by 1 unit per tic. Fists and chainsaw start it later
// (Melee, Kex engine S_490).
class Doom64BulletPuff : Actor
{
	Default
	{
		+NOBLOCKMAP
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		VSpeed 1;
		Mass 5;
	}
	States
	{
	Spawn:
		PUFF A 4 Bright;
		PUFF B 3 Bright;
	Melee:
		PUFF CDEF 3;
		Stop;
	}
}

// MT_BLOOD: the hitscan of the Kex engine (D64_LineAttack, d64_enemy.cpp)
// spawns three drops where a thing bleeds, each one moved a little from the one
// before, rising by 2 units per tic and then falling; small drops (image C)
// under 9 damage. UZDoom's attacks (P_SpawnBlood) spawn only one.
class Doom64Blood : Actor
{
	Default
	{
		+NOBLOCKMAP
		+D64PHYSICS
		+D64LATECALL
		Mass 5;
	}
	States
	{
	Spawn:
		BLUD ABCD 6;
		Stop;
	}
}
