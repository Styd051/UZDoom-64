/*
** doom64monsters2.zs
**
** [UZDoom-64] DOOM 64 monsters (2): the shotgun guy, the Nightmare Imp and its
** fireball, the Spectre.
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
** sounds in its own numbering, A_SPosAttack 14015b430, the missile attack
** 14015ab10, P_SpawnMissile 1401639d0, the Spectre's fades 14015c7d0 and
** 14015c7e0 with the fade 140164140 / 140164040, the drops of P_KillMobj
** 14015ea20), DOOM64-RE (doominfo.c, p_enemy.c, p_misc.c), Doom64EX and
** DZDoom (docs/doom64/kex/kex-notes.md, "Sergent, Nightmare Imp et Spectre").
** Their palette 1 frames are the sprites POS1, TRO1 and SAR1 made at startup
** (src/gamedata/textures/d64_sprites.cpp).
**
*/

// 9, MT_POSSESSED2: 30 health, radius 32, height 87, speed 8, pain 170 in 256;
// three pellets (A_D64SPosAttack), the shotgun sound played by the attack (Kex
// sound 2); drops a shotgun at its death. Sight, death and active sounds are
// those of the Zombieman.
class Doom64ShotgunGuy : Doom64Monster
{
	Default
	{
		Health 30;
		Radius 32;
		Height 87;
		Mass 100;
		Speed 8;
		PainChance 170;
		SeeSound "doom64/possessed/sight";
		AttackSound "doom64/shotguy/attack";
		PainSound "doom64/monster/pain";
		DeathSound "doom64/possessed/death";
		ActiveSound "doom64/possessed/active";
		Obituary "$OB_SHOTGUY";
		Tag "$FN_SHOTGUN";
		DropItem "Shotgun";
	}
	States
	{
	Spawn:
		POS1 AB 10 A_D64Look;
		Loop;
	See:
		POS1 AABBCCDD 3 A_D64Chase;
		Loop;
	Missile:
		POS1 E 10 A_D64FaceTarget;
		POS1 F 10 A_D64SPosAttack("Doom64BulletPuff");
		POS1 E 10;
		Goto See;
	Pain:
		POS1 G 3;
		POS1 G 3 A_Pain;
		Goto See;
	Death:
		POS1 H 5;
		POS1 I 5 A_D64Scream;
		POS1 J 5 A_D64Fall;
		POS1 K 5;	// the death trigger comes with step 3.15
		POS1 L -1;
		Stop;
	XDeath:
		POS1 M 5;
		POS1 N 5 A_XScream;
		POS1 O 5 A_D64Fall;
		POS1 PQRS 5;
		POS1 T 5;	// the death trigger comes with step 3.15
		POS1 U -1;
		Stop;
	}
}

// 3007, MT_IMP2: the Imp (claw, fireball from 64 units above its feet) with 60
// health, speed 16, pain 128 in 256, opacity 180 of 255 and SHADOW (the
// monsters aim badly at it), and its own fireball.
class Doom64NightmareImp : Doom64Monster
{
	Default
	{
		Health 60;
		Radius 42;
		Height 94;
		Mass 100;
		Speed 16;
		PainChance 128;
		RenderStyle "Translucent";
		Alpha 180. / 255.;
		+SHADOW
		SeeSound "doom64/imp/sight";
		PainSound "doom64/monster/pain";
		DeathSound "doom64/imp/death";
		ActiveSound "doom64/imp/active";
		Obituary "$OB_IMP";
		HitObituary "$OB_IMPHIT";
		Tag "$FN_IMP";
	}
	States
	{
	Spawn:
		TRO1 AB 10 A_D64Look;
		Loop;
	See:
		TRO1 AABBCCDD 3 A_D64Chase;
		Loop;
	Melee:
		TRO1 EF 8 A_D64FaceTarget;
		TRO1 G 6 A_D64MeleeAttack(3, "doom64/imp/melee");
		Goto See;
	Missile:
		TRO1 IJ 8 A_D64FaceTarget;
		TRO1 K 6
		{
			A_D64FaceTarget();
			A_D64MissileAttack("Doom64NightmareImpBall", 64);
		}
		Goto See;
	Pain:
		TRO1 H 2;
		TRO1 H 2 A_Pain;
		Goto See;
	Death:
		TRO1 L 8;
		TRO1 M 8 A_D64Scream;
		TRO1 N 6 A_D64Fall;
		TRO1 O 6;	// the death trigger comes with step 3.15
		TRO1 P -1;
		Stop;
	XDeath:
		TRO1 Q 5;
		TRO1 R 5 A_XScream;
		TRO1 S 5;
		TRO1 T 5 A_D64Fall;
		TRO1 UV 5;
		TRO1 W 5;	// the death trigger comes with step 3.15
		TRO1 X -1;
		Stop;
	}
}

// MT_PROJ_IMP2: radius 6, height 8, speed 20 (-fast does not change it in the
// Kex engine), damage (1 to 8) x 3, opacity 100 of 255; full bright, explosion
// of 2 tics per image.
class Doom64NightmareImpBall : Doom64Missile
{
	Default
	{
		Radius 6;
		Height 8;
		Speed 20;
		Damage 3;
		RenderStyle "Translucent";
		Alpha 100. / 255.;
		SeeSound "doom64/imp/fireball";
		DeathSound "doom64/imp/impact";
	}
	States
	{
	Spawn:
		BAL3 ABC 4 Bright;
		Loop;
	Death:
		BAL3 DEFGHI 2 Bright;
		Stop;
	}
}

// 58, MT_DEMON2: the Demon (bite 4 to 32, Fast states with -fast) with a radius
// of 50. It is opaque while it waits; seeing a target, starting a bite and
// feeling pain each fade it out to 48 of 255, by 8 a tic, and its death fades
// it back in (Kex engine A_FadeOut 14015c7d0, A_FadeIn 14015c7e0, which are
// those of Doom64EX; DOOM64-RE fades out only an opaque Spectre and also sets
// SHADOW, which the Kex engine does not).
class Doom64Spectre : Doom64Demon
{
	Default
	{
		Radius 50;
		RenderStyle "Translucent";
		Alpha 1;
		Obituary "$OB_SPECTREHIT";
		Tag "$FN_SPECTRE";
	}
	States
	{
	Spawn:
		SAR1 BD 8 A_D64Look;
		Loop;
	See:
		SAR1 A 1 A_D64Fade(-8, 48);
	Chase:
		SAR1 AABBCCDD 2 Fast A_D64Chase;
		Loop;
	Melee:
		SAR1 E 1 A_D64Fade(-8, 48);
		SAR1 E 8 Fast A_D64FaceTarget;
		SAR1 F 8 Fast A_D64FaceTarget;
		SAR1 G 8 Fast A_D64MeleeAttack(4);
		Goto Chase;
	Pain:
		SAR1 H 1 A_D64Fade(-8, 48);
		SAR1 H 2 Fast;
		SAR1 H 2 Fast A_Pain;
		Goto Chase;
	Death:
		SAR1 I 1 A_D64Fade(8, 255);
		SAR1 I 8;
		SAR1 J 8 A_D64Scream;
		SAR1 K 4;
		SAR1 L 4 A_D64Fall;
		SAR1 M 4;	// the death trigger comes with step 3.15
		SAR1 N -1;
		Stop;
	}
}
