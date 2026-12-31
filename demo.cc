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

void morknet::amigadev::Demo::rotate(DemoScreen & screen, AbstractDrawer & drawer)
{
	screen.change();

	const double x_center = 0.5 * screen.width();
	const double y_center = 0.5 * screen.height();
	const double x_radius = x_center - 100;
	const double y_radius = y_center - 100;

	for (unsigned angle = 0; angle < 360; angle += 2)
	{
		const struct ScreenBuffer * buffer = screen;

		rastport.BitMap = buffer->sb_BitMap;

		const double x = x_radius * cos(angle * M_PI / 180.0);
		const double y = y_radius * sin(angle * M_PI / 180.0);

		screen.begin();
		drawer.clear(&rastport);
		drawer.line(&rastport, x_center - x, y_center - y , x_center + x, y_center + y);
		WaitBlit();
		screen.end();
		screen.change();
	}
}
