//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include "demo.h"

#include <cmath>

#include <proto/graphics.h>

using namespace morknet::amigadev;

Demo::Demo()
{
	InitRastPort(&rastport);
}

void Demo::move(DemoScreen & screen, AbstractDrawer & drawer)
{
	screen.change();

	for (unsigned x = 100; x <= (screen.width() - 140); x += 2)
	{
		const struct ScreenBuffer * buffer = screen;

		rastport.BitMap = buffer->sb_BitMap;

		screen.begin();
		drawer.clear(&rastport);
		drawer.line(&rastport, x, 100, x + 40, screen.height() - 100);
		WaitBlit();
		screen.end();
		screen.change();
	}
}
