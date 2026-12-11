/*
** doom64markers.zs
**
** [UZDoom-64] DOOM 64 map markers.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Checked in the Kex engine (thing table 1403e9540, identical to DOOM64-RE
** doominfo.c), DOOM64-RE (p_misc.c), Doom64EX and DZDoom. Invisible things
** that the specials find by their type and thing id:
** - camera (thing type 0): specials 200, 201 and 243 (phase 4);
** - dart launcher (2050): special 202 fires darts or tracers from every
**   launcher whose thing id is the tag of the line (phase 4);
** - trigger item (89): touched by the player, it runs the line whose tag is
**   its thing id (step 3.15).
** The actions of the first two come with phase 4; here they get their DOOM 64
** size and flags. The teleport destination (14) stays UZDoom's TeleportDest,
** and the laser marker (90) comes with the Unmaker (doom64weapons.zs).
**
*/

// 0, MT_CAMERA
class Doom64Camera : Doom64Decoration
{
	Default
	{
		Radius 20;
		Height 16;
		+NOSECTOR
		+NOBLOCKMAP
	}
	States
	{
	Spawn:
		TNT1 A -1;
		Stop;
	}
}

// 2050, MT_DEST_PROJECTILE
class Doom64DartLauncher : Doom64Decoration
{
	Default
	{
		Radius 20;
		Height 16;
		+NOSECTOR
		+NOBLOCKMAP
	}
	States
	{
	Spawn:
		TNT1 A -1;
		Stop;
	}
}

// 89, MT_FAKEITEM: touched by the player like an item (same reach), it runs
// the line whose tag is its thing id (none for thing id 0) each time, with or
// without the option 0x40, and stays: no message, sound, flash or count (Kex
// engine 14015de30, Doom64EX; DOOM64-RE also for thing id 0).
class Doom64TriggerItem : Doom64Decoration
{
	Default
	{
		Radius 32;
		Height 16;
		+NOSECTOR
		+SPECIAL
	}

	override void Touch(Actor toucher)
	{
		D64TouchTrigger(tid, toucher);
	}

	States
	{
	Spawn:
		TNT1 A -1;
		Stop;
	}
}
