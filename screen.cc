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

			printf("%u: %u 0x%03x\n", i, bitcount, color * 0x111);
		}

		if (safe_port && display_port)
		{
			buffers[0] = AllocScreenBuffer(screen, nullptr, SB_SCREEN_BITMAP);
			buffers[1] = AllocScreenBuffer(screen, nullptr, SB_COPY_BITMAP);

			buffers[0]->sb_DBufInfo->dbi_SafeMessage.mn_ReplyPort = safe_port;
			buffers[1]->sb_DBufInfo->dbi_SafeMessage.mn_ReplyPort = safe_port;

			buffers[0]->sb_DBufInfo->dbi_DispMessage.mn_ReplyPort = display_port;
			buffers[1]->sb_DBufInfo->dbi_DispMessage.mn_ReplyPort = display_port;
		}
		buffer_index = 1;
		change();
	}
}

DemoScreen::~DemoScreen()
{
	if (screen != nullptr)
	{
		FreeScreenBuffer(screen, buffers[1]);
		FreeScreenBuffer(screen, buffers[0]);
		CloseScreen (screen);
	}
}

DemoScreen::operator bool() const
{
	return
		(screen != nullptr) &&
		(buffers[0] != nullptr) &&
		(buffers[1] != nullptr);
}

void DemoScreen::begin()
{
	safe_port.wait();
}

void DemoScreen::end()
{
	display_port.wait();
}

void DemoScreen::change()
{
	ChangeScreenBuffer(screen, buffers[buffer_index]);
	buffer_index ^= 1;
}
