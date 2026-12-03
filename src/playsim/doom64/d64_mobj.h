/*
** d64_mobj.h
**
** [UZDoom-64] DOOM 64 state timing of things ("latecall", flag D64LATECALL).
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

class AActor;
struct FLevelLocals;

// Called by AActor::Tick when the state of a D64LATECALL thing runs out: sets
// the next state without playing its action, which waits for the end of the
// tic. Returns false if the thing has no next state: it will be removed at the
// end of the tic.
bool D64_AdvanceState(AActor *mo);

// Plays the actions and removals waiting for the end of the tic, after all the
// thinkers have run. Called each tic by P_Ticker.
void D64_RunLateCalls(FLevelLocals *Level);
