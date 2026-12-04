/*
** d64_sprites.cpp
**
** [UZDoom-64] DOOM 64 recoloured sprites.
**
** Behaviour of the Kex engine (image decoding 1401825d0, sprite drawing
** 14018fe90, docs/doom64/kex/kex-notes.md, "Palettes des sprites"), which is
** that of Doom64EX (I_ReadImage) and DOOM64-RE (palette of the thing type).
** Written for UZDoom: no code is copied.
**
** Each DOOM 64 thing type has a palette number in the thing table. For
** palette p > 0, the Kex engine draws the thing's sprites with other colours:
** - 8-bit images: the 768 bytes of lump PAL<sprite><p> replace the colours of
**   the image's palette; its transparency is unchanged;
** - 4-bit images: colours p*16 to p*16+15 of the image's palette replace the
**   first 16 (no change if it has fewer).
**
** UZDoom has no palette per thing, so the recoloured frames become sprites of
** their own, made at startup in DOOM 64 mode for each lump PAL<sprite><p>
** (p = 1 to 9) of the loaded files. The new sprite is named after the first
** 3 letters of the sprite and p: PALPOSS1 gives POS1 (the sergeant), PALBOSS1
** BOS1 (the Baron), PALTROO1 TRO1 (the Nightmare Imp), PALSARG1 SAR1 (the
** Spectre), PALPLAY1-3 PLA1-PLA3 (the bots). Each frame is made from the last
** loaded image of that frame, so a mod that replaces the frames or the PAL lump
** recolours them too. A name already used by a sprite is left alone.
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

#include <cctype>
#include <cstring>

#include "d64_sprites.h"
#include "basics.h"
#include "bitmap.h"
#include "c_dispatch.h"
#include "filesystem.h"
#include "fs_files.h"
#include "gametexture.h"
#include "gi.h"
#include "image.h"
#include "imagehelpers.h"
#include "m_png.h"
#include "palentry.h"
#include "palettecontainer.h"
#include "palutil.h"
#include "printf.h"
#include "tarray.h"
#include "texturemanager.h"
#include "textures.h"

//==========================================================================
//
// A paletted PNG read with other colours
//
//==========================================================================

class FDoom64RecoloredPNG : public FImageSource
{
public:
	static FDoom64RecoloredPNG *TryCreate(int lumpnum, const uint8_t *pallump, int palnum);

	int CopyPixels(FBitmap *bmp, int conversion, int frame = 0) override;

protected:
	PalettedPixels CreatePalettedPixels(int conversion, int frame = 0) override;

private:
	FDoom64RecoloredPNG(int lumpnum) : FImageSource(lumpnum) {}
	bool ReadIndices(uint8_t *buffer);

	uint8_t BitDepth = 8;
	uint8_t Interlace = 0;
	bool Translucent = false;
	uint32_t StartOfIDAT = 0;
	PalEntry Palette[256];
};

//==========================================================================
//
// FDoom64RecoloredPNG :: TryCreate
//
// Only paletted PNGs of 4 or 8 bits, as the Kex engine's sprites.
//
//==========================================================================

FDoom64RecoloredPNG *FDoom64RecoloredPNG::TryCreate(int lumpnum, const uint8_t *pallump, int palnum)
{
	auto data = fileSystem.ReadFile(lumpnum);
	const uint8_t *p = data.bytes();
	const size_t size = data.size();
	static const uint8_t signature[8] = { 137, 'P', 'N', 'G', 13, 10, 26, 10 };
	if (size < 33 || memcmp(p, signature, 8) || memcmp(p + 12, "IHDR", 4))
	{
		return nullptr;
	}

	auto be32 = [&](size_t at) { return uint32_t(p[at] << 24 | p[at + 1] << 16 | p[at + 2] << 8 | p[at + 3]); };
	const int width = int(be32(16)), height = int(be32(20));
	const uint8_t bitdepth = p[24], colortype = p[25], interlace = p[28];
	if (colortype != 3 || (bitdepth != 4 && bitdepth != 8) || p[26] != 0 || p[27] != 0 || interlace > 1 ||
		width <= 0 || height <= 0)
	{
		return nullptr;
	}

	auto image = new FDoom64RecoloredPNG(lumpnum);
	image->Width = width;
	image->Height = height;
	image->BitDepth = bitdepth;
	image->Interlace = interlace;
	for (int i = 0; i < 256; i++)
	{
		image->Palette[i] = PalEntry(255, i, i, i);
	}

	// The chunks before the image data: offsets, colours and transparency.
	int numcolors = 0;
	size_t pos = 8;
	while (pos + 8 <= size)
	{
		const uint32_t len = be32(pos);
		const uint8_t *id = p + pos + 4, *chunk = p + pos + 8;
		if (pos + 12 + len > size)
		{
			break;
		}
		if (!memcmp(id, "IDAT", 4))
		{
			image->StartOfIDAT = uint32_t(pos);
			break;
		}
		if (!memcmp(id, "PLTE", 4))
		{
			numcolors = min<int>(len / 3, 256);
			for (int i = 0; i < numcolors; i++)
			{
				image->Palette[i] = PalEntry(255, chunk[i * 3], chunk[i * 3 + 1], chunk[i * 3 + 2]);
			}
		}
		else if (!memcmp(id, "tRNS", 4))
		{
			for (uint32_t i = 0; i < len && i < 256; i++)
			{
				image->Palette[i].a = chunk[i];
			}
		}
		else if (!memcmp(id, "grAb", 4) && len == 8)
		{
			image->LeftOffset = int(be32(pos + 8));
			image->TopOffset = int(be32(pos + 12));
		}
		pos += 12 + len;
	}
	if (image->StartOfIDAT == 0 || numcolors == 0)
	{
		return nullptr;	// image sources are freed in bulk
	}

	// The Kex engine's colours.
	if (bitdepth == 8)
	{
		for (int i = 0; i < 256; i++)
		{
			image->Palette[i].r = pallump[i * 3];
			image->Palette[i].g = pallump[i * 3 + 1];
			image->Palette[i].b = pallump[i * 3 + 2];
		}
	}
	else if (numcolors > palnum * 16)
	{
		for (int i = 0; i < 16; i++)
		{
			const PalEntry c = image->Palette[min(palnum * 16 + i, 255)];
			image->Palette[i].r = c.r;
			image->Palette[i].g = c.g;
			image->Palette[i].b = c.b;
		}
	}

	image->bMasked = false;
	for (int i = 0; i < 256; i++)
	{
		if (image->Palette[i].a == 0) image->bMasked = true;
		else if (image->Palette[i].a != 255) image->Translucent = true;
	}
	return image;
}

//==========================================================================
//
// FDoom64RecoloredPNG :: ReadIndices
//
// One byte per pixel, row by row.
//
//==========================================================================

bool FDoom64RecoloredPNG::ReadIndices(uint8_t *buffer)
{
	auto reader = fileSystem.OpenFileReader(SourceLump);
	reader.Seek(StartOfIDAT, FileSys::FileReader::SeekSet);
	const uint32_t len = reader.ReadUInt32BE();
	reader.Seek(4, FileSys::FileReader::SeekCur);
	return M_ReadIDAT(reader, buffer, Width, Height, Width, BitDepth, 3, Interlace, len);
}

//==========================================================================
//
// FDoom64RecoloredPNG :: CopyPixels
//
//==========================================================================

int FDoom64RecoloredPNG::CopyPixels(FBitmap *bmp, int conversion, int frame)
{
	TArray<uint8_t> pixels(Width * Height, true);
	if (!ReadIndices(pixels.Data()))
	{
		memset(pixels.Data(), 0, pixels.Size());
	}
	bmp->CopyPixelData(0, 0, pixels.Data(), Width, Height, 1, Width, FBitmap::Transform::NONE, Palette);
	return Translucent;
}

//==========================================================================
//
// FDoom64RecoloredPNG :: CreatePalettedPixels
//
// For the paletted uses of the image: the colours matched to the game
// palette, column by column.
//
//==========================================================================

PalettedPixels FDoom64RecoloredPNG::CreatePalettedPixels(int conversion, int frame)
{
	TArray<uint8_t> pixels(Width * Height, true);
	PalettedPixels result(Width * Height);
	if (!ReadIndices(pixels.Data()))
	{
		memset(result.Data(), 0, result.Size());
		return result;
	}

	uint8_t remap[256];
	if (conversion == luminance)
	{
		for (int i = 0; i < 256; i++)
		{
			remap[i] = Palette[i].a == 0 ? 0 : Luminance(Palette[i].r, Palette[i].g, Palette[i].b);
		}
	}
	else
	{
		uint32_t colors[256];
		uint8_t useful[256];
		for (int i = 0; i < 256; i++)
		{
			colors[i] = MAKERGB(Palette[i].r, Palette[i].g, Palette[i].b);
			useful[i] = Palette[i].a != 0;
		}
		MakeRemap((uint32_t *)GPalette.BaseColors, colors, remap, useful, 256);
		for (int i = 0; i < 256; i++)
		{
			if (Palette[i].a == 0) remap[i] = 0;
		}
	}
	ImageHelpers::FlipNonSquareBlockRemap(result.Data(), pixels.Data(), Width, Height, Width, remap);
	return result;
}

//==========================================================================
//
// D64_AddRecoloredSprites
//
//==========================================================================

struct FDoom64SpriteVariant
{
	char Name[5];		// new sprite
	char Source[5];		// recoloured sprite
	int PalLump;
	int Frames;
};

static TArray<FDoom64SpriteVariant> SpriteVariants;

void D64_AddRecoloredSprites()
{
	SpriteVariants.Clear();
	if (!(gameinfo.flags & GI_DOOM64))
	{
		return;
	}

	// Sprite frames, the last loaded image of each name.
	TArray<int> frames;
	const int numlumps = fileSystem.GetNumEntries();
	for (int i = 0; i < numlumps; i++)
	{
		if (fileSystem.GetFileNamespace(i) != FileSys::ns_sprites || strlen(fileSystem.GetFileShortName(i)) < 6)
		{
			continue;
		}
		const char *name = fileSystem.GetFileShortName(i);
		bool replaced = false;
		for (auto &f : frames)
		{
			if (!stricmp(fileSystem.GetFileShortName(f), name))
			{
				f = i;
				replaced = true;
				break;
			}
		}
		if (!replaced) frames.Push(i);
	}

	auto spriteExists = [&](const char *name4)
	{
		for (int f : frames)
		{
			if (!strnicmp(fileSystem.GetFileShortName(f), name4, 4)) return true;
		}
		for (auto &v : SpriteVariants)
		{
			if (!strnicmp(v.Name, name4, 4)) return true;
		}
		return false;
	};

	for (int i = 0; i < numlumps; i++)
	{
		const char *palname = fileSystem.GetFileShortName(i);
		if (strlen(palname) != 8 || strnicmp(palname, "PAL", 3) || palname[7] < '1' || palname[7] > '9' ||
			fileSystem.GetFileNamespace(i) != FileSys::ns_global || fileSystem.CheckNumForName(palname) != i)
		{
			continue;	// not a sprite palette, or replaced by a later file
		}

		FDoom64SpriteVariant v;
		memcpy(v.Source, palname + 3, 4);
		v.Source[4] = 0;
		memcpy(v.Name, palname + 3, 3);
		v.Name[3] = palname[7];
		v.Name[4] = 0;
		for (char &c : v.Source) c = toupper(c);
		for (char &c : v.Name) c = toupper(c);
		v.PalLump = i;
		v.Frames = 0;

		if (spriteExists(v.Name))
		{
			DPrintf(DMSG_NOTIFY, "%s: sprite %s already exists, %s not recoloured\n", palname, v.Name, v.Source);
			continue;
		}
		auto pal = fileSystem.ReadFile(i);
		if (pal.size() < 768)
		{
			DPrintf(DMSG_NOTIFY, "%s: not a palette of 256 colours\n", palname);
			continue;
		}

		for (int f : frames)
		{
			FString name = fileSystem.GetFileShortName(f);
			if (strnicmp(name.GetChars(), v.Source, 4))
			{
				continue;
			}
			auto image = FDoom64RecoloredPNG::TryCreate(f, pal.bytes(), palname[7] - '0');
			if (image == nullptr)
			{
				DPrintf(DMSG_NOTIFY, "%s: %s is not a paletted PNG, not recoloured\n", palname, name.GetChars());
				continue;
			}
			FString texname = FString(v.Name) + name.Mid(4);
			texname.ToUpper();
			TexMan.AddGameTexture(MakeGameTexture(new FImageTexture(image), texname.GetChars(), ETextureType::Sprite));
			v.Frames++;
		}
		if (v.Frames > 0)
		{
			SpriteVariants.Push(v);
		}
	}
}

//==========================================================================
//
// d64_sprites: the recoloured sprites.
//
//==========================================================================

CCMD(d64_sprites)
{
	if (!(gameinfo.flags & GI_DOOM64))
	{
		Printf("d64_sprites: only available when playing DOOM 64.\n");
		return;
	}
	Printf("%u recoloured sprites:\n", SpriteVariants.Size());
	for (auto &v : SpriteVariants)
	{
		Printf("  %s = %s with %s (%s), %d frames\n", v.Name, v.Source, fileSystem.GetFileShortName(v.PalLump),
			fileSystem.GetResourceFileName(fileSystem.GetFileContainer(v.PalLump)), v.Frames);
	}
}
