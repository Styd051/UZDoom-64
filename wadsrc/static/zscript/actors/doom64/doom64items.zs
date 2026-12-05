/*
** doom64items.zs
**
** [UZDoom-64] DOOM 64 health, armor and ammo.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Checked in the Kex engine (thing table 1403e9540 and its states, identical
** to DOOM64-RE doominfo.c; pickup 14015de30), DOOM64-RE (p_inter.c),
** Doom64EX (p_inter.cc) and DZDoom (DECORATE classes based on the Doom ones).
** The amounts and rules are Doom's, so these classes are based on the Doom
** ones and change only what DOOM 64 does differently:
** - the health and armor bonuses give 2 instead of 1;
** - their frames (the Kex thing table);
** - their messages, from Doom64.kpf ($p_got_...); the medikit says that it was
**   needed when the health was under 25 before it was picked up (the Kex engine
**   corrects DOOM64-RE and Doom64EX, which look at the health after);
** - 4 or 8 shells are announced as given: 8 when the skill doubles the ammo;
** - their sounds (filter/doom64/sndinfo.txt): Kex sound 24 for the items, 78
**   for the supercharge and the megasphere;
** - like every DOOM 64 thing, they do not fall (no gravity flag in the thing
**   table) and use the DOOM 64 physics and state timing.
** The ammo pickups give the Doom ammo types, used by the weapons until the
** DOOM 64 weapons of steps 3.13 and 3.14.
**
*/

//===========================================================================
//
// Health
//
//===========================================================================

// 2011, MT_ITEM_STIMPACK
class Doom64Stimpack : Stimpack
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_stimpack";
	}
	States
	{
	Spawn:
		STIM A -1;
		Stop;
	}
}

// 2012, MT_ITEM_MEDKIT
class Doom64Medikit : Medikit
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_medikit";
		Health.LowMessage 25, "$p_got_medineed";
	}
	States
	{
	Spawn:
		MEDI A -1;
		Stop;
	}
}

// 2014, MT_ITEM_BONUSHEALTH: 2 health up to 200 (1 in Doom).
class Doom64HealthBonus : HealthBonus
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.Amount 2;
		Inventory.PickupMessage "$p_got_health_bonus";
	}
	States
	{
	Spawn:
		BON1 ABCD 3;
		Loop;
	}
}

// 2013, MT_ITEM_SOULSPHERE
class Doom64Soulsphere : Soulsphere
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_supercharge";
	}
	States
	{
	Spawn:
		SOUL ABCDCB 6 Bright;
		Loop;
	}
}

//===========================================================================
//
// Armor
//
//===========================================================================

// 2018, MT_ITEM_ARMOR1
class Doom64GreenArmor : GreenArmor
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_armor";
	}
	States
	{
	Spawn:
		ARM1 AB 6 Bright;
		Loop;
	}
}

// 2019, MT_ITEM_ARMOR2
class Doom64BlueArmor : BlueArmor
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_megaarmor";
	}
	States
	{
	Spawn:
		ARM2 AB 6 Bright;
		Loop;
	}
}

// 2015, MT_ITEM_BONUSARMOR: 2 armor up to 200 (1 in Doom), green armor when there was none.
class Doom64ArmorBonus : ArmorBonus
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Armor.SaveAmount 2;
		Inventory.PickupMessage "$p_got_armor_bonus";
	}
	States
	{
	Spawn:
		BON2 ABCDCB 3;
		Loop;
	}
}

// 83, MT_ITEM_MEGASPHERE: health 200, and armor 200 (blue) if the player has less.
class Doom64Megasphere : Megasphere
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_megasphere";
	}
	States
	{
	Spawn:
		MEGA ABCDCB 4 Bright;
		Loop;
	}
}

//===========================================================================
//
// Ammo
//
//===========================================================================

// 2007, MT_AMMO_CLIP: 10 bullets, 5 when dropped by a zombieman.
class Doom64Clip : Clip
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_clip";
	}
	States
	{
	Spawn:
		CLIP A -1;
		Stop;
	}
}

// 2048, MT_AMMO_CLIPBOX
class Doom64ClipBox : ClipBox
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_bullet_box";
	}
	States
	{
	Spawn:
		AMMO A -1;
		Stop;
	}
}

// 2008, MT_AMMO_SHELL
class Doom64Shell : Shell
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_shells_4";
	}
	States
	{
	Spawn:
		SHEL A -1;
		Stop;
	}

	// The Kex engine announces 8 shells in the skills that double the ammo.
	override String PickupMessage()
	{
		return G_SkillPropertyFloat(SKILLP_AmmoFactor) >= 2 ? "$p_got_shells_8" : Super.PickupMessage();
	}
}

// 2049, MT_AMMO_SHELLBOX
class Doom64ShellBox : ShellBox
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_shell_box";
	}
	States
	{
	Spawn:
		SBOX A -1;
		Stop;
	}
}

// 2010, MT_AMMO_ROCKET
class Doom64RocketAmmo : RocketAmmo
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_rocket";
	}
	States
	{
	Spawn:
		RCKT A -1;
		Stop;
	}
}

// 2046, MT_AMMO_ROCKETBOX
class Doom64RocketBox : RocketBox
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_rocket_box";
	}
	States
	{
	Spawn:
		BROK A -1;
		Stop;
	}
}

// 2047, MT_AMMO_CELL
class Doom64Cell : Cell
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_energy_cell";
	}
	States
	{
	Spawn:
		CELL A -1;
		Stop;
	}
}

// 17, MT_AMMO_CELLPACK
class Doom64CellPack : CellPack
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_cell_pack";
	}
	States
	{
	Spawn:
		CELP A -1;
		Stop;
	}
}

// 8, MT_AMMO_BACKPACK: doubles the maximum ammo once, and gives one clip of each ammo.
class Doom64Backpack : Backpack
{
	Default
	{
		+NOGRAVITY
		+D64PHYSICS
		+D64LATECALL
		Inventory.PickupMessage "$p_got_backpack";
	}
	States
	{
	Spawn:
		BPAK A -1;
		Stop;
	}
}
