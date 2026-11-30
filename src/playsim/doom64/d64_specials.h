/*
** d64_specials.h
**
** [UZDoom-64] DOOM 64 line specials.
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

#include <stdint.h>

class AActor;
struct FLevelLocals;
struct line_t;

// Gives a line the DOOM 64 special word 'word' (number, key, activation)
// and tag, as the UZDoom special Doom64_Special with the matching
// activation flags. 'd64flags' are the DOOM 64 flags of the line.
void D64_SetLineSpecial(line_t *line, int word, int tag, uint32_t d64flags);

// Runs a DOOM 64 special (action of Doom64_Special). Returns true when it
// did something, like P_UseSpecialLine in the DOOM 64 engines.
bool D64_ExecuteLineSpecial(FLevelLocals *Level, line_t *line, AActor *activator, int word, int tag);
