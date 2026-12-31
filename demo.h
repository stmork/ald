//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef MORKNET_AMIGADEV_DEMO_H
#define MORKNET_AMIGADEV_DEMO_H

#include "drawer.h"

namespace morknet::amigadev
{
	class Demo
	{
		struct RastPort rastport;

	public:
		Demo();

		void move(DemoScreen & screen, AbstractDrawer & drawer);
		void rotate(DemoScreen & screen, AbstractDrawer & drawer);
	};
}

#endif // DEMO_H
