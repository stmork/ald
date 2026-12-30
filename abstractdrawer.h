//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef ABSTRACTDRAWER_H
#define ABSTRACTDRAWER_H

#include <graphics/rastport.h>
#include <intuition/screens.h>

#include "screen.h"

namespace morknet::amigadev
{
	class AbstractDrawer
	{
		struct RastPort rastport;
		const unsigned  xmax, ymax, bar_height;

	public:
		AbstractDrawer() = delete;
		explicit AbstractDrawer(Screen * screen);

		void draw(DemoScreen & screen);
		void line(struct RastPort * rastport, int x1, int y1, int x2, int y2);
		void clear(struct RastPort * rastport);
	};
}

#endif // ABSTRACTDRAWER_H
