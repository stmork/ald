//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include "demo.h"

#include <cstdio>

#include <proto/graphics.h>

using namespace morknet::amigadev;

GfxDrawer::GfxDrawer(Screen * screen) :
	xmax(screen->Width),
	ymax(screen->Height),
	bar_height(screen->BarHeight)
{
}

void GfxDrawer::line(RastPort * rastport, int x1, int y1, int x2, int y2)
{
	SetAPen(rastport, 7);
	Move(rastport, x1, y1);
	Draw(rastport, x2, y2);
}

void GfxDrawer::clear(RastPort * rastport)
{
	SetAPen(rastport, 0);
	RectFill(rastport, 0, bar_height, xmax - 1, ymax - 1);
}
