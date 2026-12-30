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
		SA_LikeWorkbench, TRUE,
		SA_Depth,     3,
		SA_Type,      CUSTOMSCREEN,
		SA_Title,     (ULONG)title,
		SA_ShowTitle, TRUE,
		SA_BlockPen,  1,
		SA_DetailPen, 7,
		TAG_DONE
		);

	if (screen != nullptr)
	{
		const UBYTE depth = screen->RastPort.BitMap->Depth;

		for (UBYTE i = 0; i < (1 << depth); ++i)
		{
			const UBYTE bitcount = std::popcount(i);
			const UBYTE color    = 15 - (bitcount * 4 + 3);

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
