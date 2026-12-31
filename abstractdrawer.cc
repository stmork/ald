//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include "abstractdrawer.h"

#include <cstdio>

#include <proto/graphics.h>

using namespace morknet::amigadev;

AbstractDrawer::AbstractDrawer(struct Screen * screen) :
	xmax(screen->Width),
	ymax(screen->Height),
	bar_height(screen->BarHeight)
{
	InitRastPort(&rastport);
}

void AbstractDrawer::draw(DemoScreen & screen)
{
	screen.change();

	for (unsigned x = 100; x <= (xmax - 140); x += 2)
	{
		const struct ScreenBuffer * buffer = screen;

		rastport.BitMap = buffer->sb_BitMap;

		screen.begin();
		clear(&rastport);
		line(&rastport, x, 100, x + 40, 400);
		WaitBlit();
		screen.end();
		screen.change();
	}
}

void AbstractDrawer::line(RastPort * rastport, int x1, int y1, int x2, int y2)
{
	SetAPen(rastport, 7);
	Move(rastport, x1, y1);
	Draw(rastport, x2, y2);
}

void AbstractDrawer::clear(RastPort * rastport)
{
	SetAPen(rastport, 0);
	RectFill(rastport, 0, bar_height, xmax - 1, ymax - 1);
}
