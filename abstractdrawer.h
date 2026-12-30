//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef ABSTRACTDRAWER_H
#define ABSTRACTDRAWER_H

#include <graphics/rastport.h>

struct Screen;

namespace morknet::amigadev
{
class AbstractDrawer
{
	struct RastPort * rastport = nullptr;

public:
	AbstractDrawer() = delete;
	explicit AbstractDrawer(struct RastPort * input);
	explicit AbstractDrawer(struct Screen * input);

	void draw();
};
}

#endif // ABSTRACTDRAWER_H
