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
** Provisional: only the size, the view height, the use range and the
** physics of the DOOM 64 player differ from the Doom player for now
** (DOOM64-RE, Doom64EX and the Kex engine: radius 19, height 64, eyes 56
** units above the floor, lines used up to 70 units away; D64PHYSICS: the
** Kex gravity, thing collision and pickup reach). Speeds, weapons and the
** other DOOM 64 player rules follow in phase 3 (docs/doom64).
**
*/

class Doom64Player : DoomPlayer
{
	Default
	{
		Radius 19;
		Height 64;
		Player.ViewHeight 56;
		Player.UseRange 70;
		+D64PHYSICS
	}
}
