//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include <cstdio>
#include <cstdlib>

#include <unistd.h>

#include <proto/graphics.h>
#include <proto/intuition.h>

#include "libptr.h"
#include "screen.h"
#include "abstractdrawer.h"

using namespace morknet::amigadev;

int main()
{
	LibraryPointer<struct GfxBase>        gfx(GfxBase, GRAPHICSNAME, 37);
	LibraryPointer<struct IntuitionBase>  intui(IntuitionBase, "intuition.library", 37);

	if ((GfxBase->ChipRevBits0 & GFXF_HR_AGNUS) == 0)
	{
		fprintf(stderr, "We need big blits!\n");
		return EXIT_FAILURE;
	}

	printf("Starting line blitting showcase...\n");

	DemoScreen     screen("Amiga Blitter Line Draw Showcase");
	AbstractDrawer drawer(screen);

	drawer.draw();
	sleep(3);
	return EXIT_SUCCESS;
}
