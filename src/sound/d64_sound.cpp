/*
** d64_sound.cpp
**
** [UZDoom-64] DOOM 64 sound settings.
**
**---------------------------------------------------------------------------
**
** Copyright 2026 UZDoom-64 Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Distance attenuation of the DOOM 64 Kex engine (observed, see
** docs/doom64/kex/kex-notes.md, "Sons"): full volume up to 200 units,
** silent from 1700 units, and in between
**
**   v = (1700 - distance) * 127 / 1500   (linear, 0 to 127)
**   volume = v * (v / 127)^2              (cubic, 16.16 fixed point)
**
** DOOM64-RE keeps the linear volume. The DOOM 64 SNDINFO selects this curve
** with "$rolloff * custom 200 1700"; UZDoom then reads entry
** N * (distance - 200) / 1500 of the curve, a volume out of 127.
**
*/

#include "d64_sound.h"

static constexpr int D64_SOUND_MINDIST = 200;
static constexpr int D64_SOUND_MAXDIST = 1700;

void D64_MakeSoundCurve(TArray<uint8_t> &curve)
{
	const int range = D64_SOUND_MAXDIST - D64_SOUND_MINDIST;
	curve.Resize(range);
	for (int i = 0; i < range; i++)
	{
		// Distance D64_SOUND_MINDIST + i, same integer steps as the Kex engine.
		const int v = (range - i) * 127 / range;
		const int f = (v << 16) / 127;
		const int f2 = int((int64_t(f) * f) >> 16);
		curve[i] = uint8_t((int64_t(f2) * v) >> 16);
	}
}
