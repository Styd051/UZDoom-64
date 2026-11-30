/*
** d64_debug.cpp
**
** [UZDoom-64] Console commands to inspect DOOM 64 levels.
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

#include "c_dispatch.h"
#include "g_levellocals.h"
#include "printf.h"
#include "texturemanager.h"

static FString TexName(FTextureID id)
{
	if (!id.isValid()) return "-";
	auto tex = TexMan.GetGameTexture(id);
	return tex ? FString(tex->GetName().GetChars()) : FString("?");
}

//==========================================================================
//
// d64_line <number>
//
// Shows what the level holds for a line: flags, sides and their textures,
// and the segs the node builder made for it.
//
//==========================================================================

CCMD(d64_line)
{
	auto Level = primaryLevel;
	if (argv.argc() < 2 || Level == nullptr)
	{
		Printf("Usage: d64_line <line number>\n");
		return;
	}
	const unsigned n = (unsigned)atoi(argv[1]);
	if (n >= Level->lines.Size())
	{
		Printf("Line %u does not exist (%u lines).\n", n, Level->lines.Size());
		return;
	}

	const line_t &line = Level->lines[n];
	Printf("Line %u: (%g, %g) - (%g, %g), flags %08x, flags2 %08x, special %d\n", n,
		line.v1->fX(), line.v1->fY(), line.v2->fX(), line.v2->fY(), line.flags, line.flags2, line.special);
	if (n < Level->Doom64LineFlags.Size()) Printf("  DOOM 64 flags %08x\n", Level->Doom64LineFlags[n]);

	for (int i = 0; i < 2; i++)
	{
		const side_t *side = line.sidedef[i];
		if (side == nullptr) continue;
		Printf("  side %d (#%d): sector %d, top %s, mid %s, bottom %s, flags %04x\n", i, side->Index(), side->sector->Index(),
			TexName(side->GetTexture(side_t::top)).GetChars(), TexName(side->GetTexture(side_t::mid)).GetChars(),
			TexName(side->GetTexture(side_t::bottom)).GetChars(), side->Flags);
	}

	int count = 0;
	for (auto &seg : Level->segs)
	{
		if (seg.linedef != &line) continue;
		count++;
		Printf("  seg %d: side #%d, front %d, back %d, subsector %d (render sector %d)\n", seg.Index(),
			seg.sidedef ? seg.sidedef->Index() : -1, seg.frontsector ? seg.frontsector->Index() : -1,
			seg.backsector ? seg.backsector->Index() : -1, seg.Subsector ? seg.Subsector->Index() : -1,
			seg.Subsector && seg.Subsector->render_sector ? seg.Subsector->render_sector->Index() : -1);
	}
	Printf("  %d seg(s)\n", count);
}
