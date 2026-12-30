//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef MORKNET_AMIGADEV_SCREEN_H
#define MORKNET_AMIGADEV_SCREEN_H

#include <intuition/screens.h>

namespace morknet::amigadev
{
	class DemoScreen
	{
		struct Screen * screen = nullptr;

	public:
		explicit DemoScreen(const char * title);
		~DemoScreen();

		inline operator struct Screen *() const
		{
			return screen;
		}
	};
}

#endif // SCREEN_H
