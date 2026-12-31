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
	for (double x = 100; x <= (screen.width() - 140); x += M_PI)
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
	const double x_center = 0.5 * screen.width();
	const double y_center = 0.5 * screen.height();
	const double x_radius = y_center - 100;
	const double y_radius = y_center - 100;

	for (double angle = 0; angle <= 180; angle += M_PI)
	{
		const struct ScreenBuffer * buffer = screen;

		rastport.BitMap = buffer->sb_BitMap;

		const double rad = angle * M_PI / 360.0;
		const double x   = x_radius * std::cos(rad);
		const double y   = y_radius * std::sin(rad);

		screen.begin();
		drawer.clear(&rastport);
		drawer.line(&rastport, x_center - x, y_center - y, x_center + x, y_center + y);
		WaitBlit();
		screen.end();
		screen.change();
	}
}
