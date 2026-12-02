/*
** doom64player.zs
**
** [UZDoom-64] DOOM 64 player.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Checked in the Kex engine (14017ff70, 1401801e0, 1401806e0, 140160f30),
** DOOM64-RE (p_user.c), Doom64EX (p_user.cc) and DZDoom:
** - radius 19, height 64, eyes 56 units above the floor;
** - D64PHYSICS: the Kex gravity, thing collision, pickup reach and floor
**   friction (0xD200 per tic);
** - thrust: the movement of the player command (gameinfo normforwardmove and
**   normsidemove of mapinfo/doom64.txt: 0xE000 walking, 0x16000 running, as
**   Kex) doubled, and only on the floor: no control in the air;
** - lines are used up to 64 units away (Kex 140160f30; DOOM64-RE says 70).
** The view (height, bobbing, landing, death) and the weapons follow in the
** next steps of phase 3 (docs/doom64).
**
*/

class Doom64Player : DoomPlayer
{
	Default
	{
		Radius 19;
		Height 64;
		Player.ViewHeight 56;
		Player.UseRange 64;
		Player.ForwardMove 2, 2;
		Player.SideMove 2, 2;
		+D64PHYSICS
	}

	//===========================================================================
	//
	// No thrust at all in the air (UZDoom gives a little, MAPINFO aircontrol):
	// the Kex engine (1401806e0), DOOM64-RE and Doom64EX push the player only
	// when on the floor.
	//
	//===========================================================================

	override void ApplyAirControl(out double movefactor, out double bobfactor)
	{
		movefactor = 0;
		bobfactor = 0;
	}
}
