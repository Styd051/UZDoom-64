/*
** d64_mobj.h
**
** [UZDoom-64] DOOM 64 things: state timing ("latecall", flag D64LATECALL) and
** stuck map things.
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
struct line_t;
struct FLevelLocals;
struct FMapThing;

// Called by AActor::Tick when the state of a D64LATECALL thing runs out: sets
// the next state without playing its action, which waits for the end of the
// tic. Returns false if the thing has no next state: it will be removed at the
// end of the tic.
bool D64_AdvanceState(AActor *mo);

// Plays the actions and removals waiting for the end of the tic, after all the
// thinkers have run. Called each tic by P_Ticker.
void D64_RunLateCalls(FLevelLocals *Level);

// Called where a missile hits something while it moves: for a D64LATECALL
// missile, keeps the thing hit and makes the impact (damage, then explosion)
// wait for the end of the tic, and returns true; otherwise returns false.
bool D64_DeferMissileImpact(AActor *mo, AActor *hit);

// The explosion of a DOOM 64 missile: P_ExplodeMissile, then its first image
// shortened by 0 or 1 tic, as in the Kex engine.
void D64_ExplodeMissile(AActor *mo, line_t *line, AActor *hit);

// Vision pass of the Kex engine, before the things move: each living monster
// with D64LATECALL on the last tic of its state checks whether it sees its
// target (d64_enemy.cpp). Called each tic by P_Ticker.
void D64_UpdateSight(FLevelLocals *Level);

// Removes a solid map thing that has no room where it was spawned, as the Kex
// engine does, and returns null; otherwise returns the thing. atload: the map
// is being loaded (the players are not spawned yet in the Kex engine).
AActor *D64_RemoveIfStuck(AActor *mo, const FMapThing *mt, bool atload);
