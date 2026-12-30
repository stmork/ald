//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include "abstractdrawer.h"

#include <proto/graphics.h>
#include <intuition/screens.h>

using namespace morknet::amigadev;

AbstractDrawer::AbstractDrawer(struct RastPort * input) :
	rastport(input)
{
}

AbstractDrawer::AbstractDrawer(struct ::Screen * input) :
	AbstractDrawer(&input->RastPort)
{
}

void AbstractDrawer::draw()
{
	SetAPen(rastport, 7);
	for (int x = 100; x < 500; x += 10)
	{
		Move(rastport, x,      100);
		Draw(rastport, x + 40, 400);
	}
}
