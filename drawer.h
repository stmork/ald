//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef MORKNET_AMIGADEV_ABSTRACTDRAWER_H
#define MORKNET_AMIGADEV_ABSTRACTDRAWER_H

#include <graphics/rastport.h>
#include <intuition/screens.h>

#include "screen.h"

namespace morknet::amigadev
{
	class AbstractDrawer
	{
	public:
		virtual void line(struct RastPort * rastport, int x1, int y1, int x2, int y2) = 0;
		virtual void clear(struct RastPort * rastport) = 0;
	};

	class GfxDrawer : public AbstractDrawer
	{
		const unsigned  xmax, ymax, bar_height;

	public:
		explicit GfxDrawer(Screen * screen);

		void line(struct RastPort * rastport, int x1, int y1, int x2, int y2) override;
		void clear(struct RastPort * rastport) override;
	};
}

#endif // ABSTRACTDRAWER_H
