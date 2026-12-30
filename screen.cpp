//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include "screen.h"

#include <bit>
#include <cstdio>

#include <proto/graphics.h>
#include <proto/intuition.h>

using namespace morknet::amigadev;

DemoScreen::DemoScreen(const char * title)
{
	screen = OpenScreenTags(
		nullptr,
		SA_DisplayID, HIRES_KEY,
		SA_Width,     640,
		SA_Height,    400,
		SA_Depth,     3,
		SA_Type,      CUSTOMSCREEN,
		SA_Title,     (ULONG)title,
		SA_ShowTitle, FALSE,
		TAG_DONE
		);

	if (screen != nullptr)
	{
		const UBYTE depth = screen->RastPort.BitMap->Depth;

		for (UBYTE i = 0; i < (1 << depth); ++i)
		{
			const UBYTE bitcount = std::popcount(i);
			const UBYTE color    = bitcount * 4 + 3;

			SetRGB4(&screen->ViewPort, i, color, color, color);

			printf("%u: %u %u\n", i, bitcount, color);
		}
	}
}

DemoScreen::~DemoScreen()
{
	if (screen != nullptr)
	{
		CloseScreen (screen);
	}
}
