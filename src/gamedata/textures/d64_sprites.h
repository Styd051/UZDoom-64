/*
** d64_sprites.h
**
** [UZDoom-64] DOOM 64 recoloured sprites.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
*/

#pragma once

// Creates, in DOOM 64 mode, the sprites recoloured by the PAL<sprite><n>
// lumps (POS1 for PALPOSS1...). Called once the textures are loaded and
// before the sprite definitions are built.
void D64_AddRecoloredSprites();
