/*
** d64_mobj.cpp
**
** [UZDoom-64] DOOM 64 state timing of things ("latecall", flag D64LATECALL).
**
** Behaviour of the Kex engine (game tic 14017f4c0, P_SetMobjState 140162af0,
** docs/doom64/kex/kex-notes.md, "Déroulement d'un tic"), which is that of
** DOOM64-RE (P_RunMobjBase, P_MobjThinker and P_SetMobjState). Doom64EX and
** DZDoom keep the timing of Doom. Written for UZDoom: no code is copied.
**
** Every thing but the players:
** - moves, then counts down its tics; when they run out, it goes to the next
**   state, only one, without playing the action;
** - the action is played in a last pass, once all the things have moved;
** - a state of 0 tics therefore lasts 1 tic;
** - a state set any other way (an action, a pain, a death...) plays its action
**   at once, without going through the states of 0 tics, and cancels the
**   action waiting for the end of the tic (AActor::SetState);
** - a thing whose last state ends is removed in the last pass.
** The players keep UZDoom's timing: in the Kex engine too, their states follow
** each other at once.
**
** The flag D64LATECALL turns this on. It is an actor flag like any other, so
** DECORATE and ZScript actors can use it.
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

#include "actor.h"
#include "info.h"
#include "g_levellocals.h"

#include "d64_mobj.h"

//==========================================================================
//
// D64_AddLateCall
//
//==========================================================================

static void D64_AddLateCall(AActor *mo)
{
	mo->Level->D64LateCalls.Push(MakeObjPtr<AActor*>(mo));
	GC::WriteBarrier(mo);
}

//==========================================================================
//
// D64_AdvanceState
//
//==========================================================================

bool D64_AdvanceState(AActor *mo)
{
	FState *next = mo->state->GetNextState();

	if (next == nullptr)
	{
		mo->flags9 |= MF9_D64LATEREMOVE;
		D64_AddLateCall(mo);
		return false;
	}

	if (!mo->SetState(next, true))
	{
		return false;
	}

	if (mo->state->ActionFunc != nullptr)
	{
		mo->flags9 |= MF9_D64LATEACTION;
		D64_AddLateCall(mo);
	}
	return true;
}

//==========================================================================
//
// D64_RunLateCalls
//
// In the order the things thought, which is the order of the Kex engine's
// thing list (oldest first).
//
//==========================================================================

void D64_RunLateCalls(FLevelLocals *Level)
{
	auto &calls = Level->D64LateCalls;

	for (unsigned i = 0; i < calls.Size(); i++)
	{
		AActor *mo = calls[i];
		if (mo == nullptr)
		{
			continue;	// destroyed meanwhile
		}

		if (mo->flags9 & MF9_D64LATEREMOVE)
		{
			mo->flags9 &= ~MF9_D64LATEREMOVE;
			mo->Destroy();
			continue;
		}

		if (!(mo->flags9 & MF9_D64LATEACTION))
		{
			continue;	// another state was set meanwhile
		}
		mo->flags9 &= ~MF9_D64LATEACTION;

		FState *st = mo->state;
		FState *returned_state = nullptr;
		FStateParamInfo stp = { st, STATE_Actor, PSP_WEAPON };
		if (st->CallAction(mo, mo, &stp, &returned_state))
		{
			if (mo->ObjectFlags & OF_EuthanizeMe)
			{
				continue;
			}
			if (returned_state != nullptr)
			{
				// An A_Jump-style action: the new state plays its action at once.
				mo->SetState(returned_state);
			}
		}
	}
	calls.Clear();
}
