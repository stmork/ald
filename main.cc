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
#include "demo.h"

using namespace morknet::amigadev;

int main()
{
	LibraryPointer<struct GfxBase>        gfx(GfxBase, GRAPHICSNAME);
	LibraryPointer<struct IntuitionBase>  intuition(IntuitionBase, "intuition.library", 39);

	if (!intuition)
	{
		return EXIT_FAILURE;
	}

	if ((GfxBase->ChipRevBits0 & GFXF_HR_AGNUS) == 0)
	{
		fprintf(stderr, "We need big blits!\n");
		return EXIT_FAILURE;
	}

	DemoScreen screen("Amiga Blitter Line Draw Showcase");

	if (screen)
	{
		Demo            demo;
		GfxDrawer       gfx_drawer(screen);
		BlitterDrawer   blitter_drawer(screen);
		SubPixelDrawer  subpixel_drawer(screen);
		AntiAliasDrawer aa_drawer(screen);

		printf("Starting line blitting showcase...\n");

		Blitter blitter;
		blitter.BLTCPT  = (APTR)0x10000;
		blitter.BLTCMOD = screen.width() >> 3;
		subpixel_drawer.fill_subpixel(&blitter, 100.5, 100.2, 140.0, 500.0);
		blitter.print();

		blitter.BLTCPT  = (APTR)0x10000;
		blitter.BLTCMOD = screen.width() >> 3;
		blitter_drawer.fill(&blitter, 100, 100, 140, 500);
		blitter.print();

		demo.move(screen,   gfx_drawer);
		demo.rotate(screen, gfx_drawer);

		demo.move(screen,   blitter_drawer);
		demo.rotate(screen, blitter_drawer);

		demo.move(screen,   subpixel_drawer);
		demo.rotate(screen, subpixel_drawer);

		demo.move(screen,   aa_drawer);
		demo.rotate(screen, aa_drawer);

		sleep(3);
	}
	return EXIT_SUCCESS;
}
