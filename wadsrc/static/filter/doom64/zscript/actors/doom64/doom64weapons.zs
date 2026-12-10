/*
** doom64weapons.zs
**
** [UZDoom-64] DOOM 64 weapons (1): the fist, the chainsaw, the pistol, the
** shotgun, the super shotgun and the chaingun.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Checked in the Kex engine (weapon table 1404af520 and its states in
** 1403e31a0, the weapon functions listed in zscript/actors/doom64/
** doom64shared.zs, the drawing of the weapon 140191220, the pickup 14015de30
** and P_GiveWeapon 14015ddb0, sounds in its own numbering), DOOM64-RE
** (p_pspr.c, doominfo.c, same states), Doom64EX and DZDoom
** (docs/doom64/kex/kex-notes.md, "Armes").
**
*/

// What the DOOM 64 weapons share: drawn in a 320 x 240 screen from the top of
// the view, 1 unit right of the centre at rest (Kex 140191220: top of the
// sprite at y - its top offset, left at x - its left offset - 160 from the
// centre, scaled by height / 240); UZDoom puts them 40 units lower with
// WeaponScaleY 1, hence YAdjust -40. They bob with A_D64WeaponReady only.
// The pickups do not fall and use the DOOM 64 physics; Kex sound 90 when
// picked up, and they become the weapon in hand when new (P_GiveWeapon: two
// clips of ammo, one when dropped).
class Doom64Weapon : DoomWeapon
{
	Default
	{
		Radius 20;
		Height 16;
		Weapon.WeaponScaleX 1;
		Weapon.WeaponScaleY 1;
		Weapon.YAdjust -40;
		+WEAPON.DONTBOB
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupSound "misc/w_pkup";
	}
}

// Weapon 1 of the Kex engine (wp_fist): 3 to 24 damage up to 80 units, x 10
// with the berserk strength; the punch sound (Kex 53) only on a hit.
class Doom64Fist : Doom64Weapon
{
	Default
	{
		Weapon.SelectionOrder 3700;
		Weapon.SlotNumber 1;
		+WEAPON.WIMPY_WEAPON
		+WEAPON.MELEEWEAPON
		Obituary "$OB_MPFIST";
		Tag "$TAG_FIST";
	}
	States
	{
	Ready:
		PUNG A 1 A_D64WeaponReady;
		Loop;
	Deselect:
		PUNG A 1 A_D64Lower;
		Loop;
	Select:
		PUNG A 1 A_D64Raise;
		Loop;
	Fire:
		PUNG B 4;
		PUNG C 4 A_D64Punch("Doom64BulletPuff", "doom64/weapons/punch");
		PUNG D 5;
		PUNG C 4;
		PUNG B 5 A_D64ReFire;
		Goto Ready;
	}
}

// 2005, weapon 0 of the Kex engine (wp_chainsaw): no ammo; its idle sound
// (Kex 6) every 8 tics while ready, 3 to 24 damage every 2 tics while firing,
// the sound of the miss (7) or of the hit (8); the bring-up sound (5).
class Doom64Chainsaw : Doom64Weapon
{
	Default
	{
		Weapon.SelectionOrder 2200;
		Weapon.SlotNumber 1;
		Weapon.UpSound "doom64/weapons/sawup";
		+WEAPON.MELEEWEAPON
		Inventory.PickupMessage "$p_got_chainsaw";
		Obituary "$OB_MPCHAINSAW";
		Tag "$TAG_CHAINSAW";
	}
	States
	{
	Ready:
		SAWG A 4
		{
			A_StartSound("doom64/weapons/sawidle", CHAN_WEAPON, CHANF_OVERLAP);
			A_D64WeaponReady();
		}
		SAWG B 4 A_D64WeaponReady;
		Loop;
	Deselect:
		SAWG B 1 A_D64Lower;
		Loop;
	Select:
		SAWG B 1 A_D64Raise;
		Loop;
	Fire:
		SAWG C 2 A_D64Saw("doom64/weapons/sawfull", "doom64/weapons/sawhit", "Doom64BulletPuff");
		SAWG D 2 A_D64Saw("doom64/weapons/sawfull", "doom64/weapons/sawhit", "Doom64BulletPuff");
		SAWG D 0 A_D64ReFire;
		Goto Ready;
	Spawn:
		CSAW A -1;
		Stop;
	}
}

// Weapon 2 of the Kex engine (wp_pistol): one bullet of 4 to 16 damage, the
// first one straight; its flash at full opacity; Kex sound 1.
class Doom64Pistol : Doom64Weapon
{
	Default
	{
		Weapon.SelectionOrder 1900;
		Weapon.SlotNumber 2;
		Weapon.AmmoUse 1;
		Weapon.AmmoGive 20;
		Weapon.AmmoType "Clip";
		+WEAPON.WIMPY_WEAPON
		Obituary "$OB_MPPISTOL";
		Tag "$TAG_PISTOL";
	}
	States
	{
	Ready:
		PISG A 1 A_D64WeaponReady;
		Loop;
	Deselect:
		PISG A 1 A_D64Lower;
		Loop;
	Select:
		PISG A 1 A_D64Raise;
		Loop;
	Fire:
		PISG B 1 A_D64FirePistol("Doom64BulletPuff", "doom64/weapons/pistol");
		PISG C 5;
		PISG B 5;
		PISG A 1 A_D64ReFire;
		Goto Ready;
	Flash:
		PISG D 3 Bright;
		Stop;
	}
}

// 2001, weapon 3 of the Kex engine (wp_shotgun): 7 bullets of 4 to 16 damage,
// never straight, every 30 tics while the button is held (A_ReFire fires again
// as soon as its 7-tic frame starts); Kex sound 2; the recoil of the view. Its
// attack starts at its 4-tic shot (the 2-tic frame before it in the state
// table is not used).
class Doom64Shotgun : Doom64Weapon
{
	Default
	{
		Weapon.SelectionOrder 1300;
		Weapon.SlotNumber 3;
		Weapon.AmmoUse 1;
		Weapon.AmmoGive 8;
		Weapon.AmmoType "Shell";
		Inventory.PickupMessage "$p_got_shotgun";
		Obituary "$OB_MPSHOTGUN";
		Tag "$TAG_SHOTGUN";
	}
	States
	{
	Ready:
		SHT1 A 1 A_D64WeaponReady;
		Loop;
	Deselect:
		SHT1 A 1 A_D64Lower;
		Loop;
	Select:
		SHT1 A 1 A_D64Raise;
		Loop;
	Fire:
		SHT1 A 4 A_D64FireShotgun("Doom64BulletPuff", "doom64/weapons/shotgun");
		SHT1 B 18;
		SHT1 C 5;
		SHT1 A 3;
		SHT1 A 7 A_D64ReFire;
		Goto Ready;
	Flash:
		SHT1 D 4 Bright;
		Stop;
	Spawn:
		SHOT A -1;
		Stop;
	}
}

// 82, weapon 4 of the Kex engine (wp_supershotgun): 2 shells for 20 pellets of
// 5 to 15 damage, a push backwards when on the floor, the recoil; Kex sound 56,
// then the check of the ammo (A_CheckReload: P_CheckAmmo, as UZDoom's), the
// loading (57, A_LoadShotgun2) and the closing (58, A_CloseShotgun2; it does
// not fire again by itself, unlike UZDoom's). Chosen alone, when out of ammo,
// only with 3 shells or more (P_CheckAmmo: more than 2).
class Doom64SuperShotgun : Doom64Weapon
{
	Default
	{
		Weapon.SelectionOrder 400;
		Weapon.SlotNumber 3;
		Weapon.AmmoUse 2;
		Weapon.AmmoGive 8;
		Weapon.AmmoType "Shell";
		Weapon.MinSelectionAmmo1 3;
		Inventory.PickupMessage "$p_got_super_shotgun";
		Obituary "$OB_MPSSHOTGUN";
		Tag "$TAG_SUPERSHOTGUN";
	}
	States
	{
	Ready:
		SHT2 A 1 A_D64WeaponReady;
		Loop;
	Deselect:
		SHT2 A 1 A_D64Lower;
		Loop;
	Select:
		SHT2 A 1 A_D64Raise;
		Loop;
	Fire:
		SHT2 A 1;
		SHT2 A 4 A_D64FireShotgun2("Doom64BulletPuff", "doom64/weapons/sshotf");
		SHT2 B 7;
		SHT2 B 5 A_CheckReload;
		SHT2 BBB 5;
		SHT2 B 5 A_StartSound("doom64/weapons/sshotl", CHAN_WEAPON, CHANF_OVERLAP);
		SHT2 C 4 A_StartSound("doom64/weapons/sshotc", CHAN_WEAPON, CHANF_OVERLAP);
		SHT2 A 5 A_D64ReFire;
		Goto Ready;
	Flash:
		SHT2 D 4 Bright;
		Stop;
	Spawn:
		SGN2 A -1;
		Stop;
	}
}

// 2002, weapon 5 of the Kex engine (wp_chaingun): one bullet every 3 tics as
// the pistol (Kex sound 1), the weapon shaking; the flash of each frame (D,
// then C) at opacity 160; the recoil.
class Doom64Chaingun : Doom64Weapon
{
	Default
	{
		Weapon.SelectionOrder 700;
		Weapon.SlotNumber 4;
		Weapon.AmmoUse 1;
		Weapon.AmmoGive 20;
		Weapon.AmmoType "Clip";
		Inventory.PickupMessage "$p_got_chaingun";
		Obituary "$OB_MPCHAINGUN";
		Tag "$TAG_CHAINGUN";
	}
	States
	{
	Ready:
		CHGG A 1 A_D64WeaponReady;
		Loop;
	Deselect:
		CHGG A 1 A_D64Lower;
		Loop;
	Select:
		CHGG A 1 A_D64Raise;
		Loop;
	Fire:
		CHGG A 3 A_D64FireCGun("Doom64BulletPuff", "doom64/weapons/pistol");
		CHGG B 3 A_D64FireCGun("Doom64BulletPuff", "doom64/weapons/pistol");
		CHGG B 0 A_D64ReFire;
		Goto Ready;
	Flash:
		CHGG D 3 Bright;
		Stop;
		CHGG C 3 Bright;
		Stop;
	Spawn:
		MGUN A -1;
		Stop;
	}
}
