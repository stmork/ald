//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include "demo.h"

#include <cmath>

#include <proto/graphics.h>

using namespace morknet::amigadev;

GfxDrawer::GfxDrawer(Screen * screen) :
	xmax(screen->Width),
	ymax(screen->Height),
	bar_height(screen->BarHeight)
{
}

void GfxDrawer::line(
	RastPort  *  rastport,
	const double x1,
	const double y1,
	const double x2,
	const double y2)
{
//	printf("%lf, %lf  -  %lf, %lf\n", round(x1), round(y1), round(x2), round(y2));
	SetAPen(rastport, 7);
	Move(rastport, x1, y1);
	Draw(rastport, x2, y2);
}

void GfxDrawer::clear(RastPort * rastport)
{
	SetAPen(rastport, 0);
	RectFill(rastport, 0, bar_height, xmax - 1, ymax - 1);
}

BlitterDrawer::BlitterDrawer(Screen * screen) : GfxDrawer(screen)
{
}

void BlitterDrawer::line(
	RastPort  *  rastport,
	const double x1,
	const double y1,
	const double x2,
	const double y2)
{
	info.blit_node.function = reinterpret_cast<decltype(bltnode::function)>(&BlitterDrawer::blit);
	info.blit_node.cleanup  = nullptr;
	info.index              = 0;

	const UBYTE depth = sizeof(BlitterInfo::blitter) / sizeof(BlitterInfo::blitter[0]);
	for (UBYTE d = 0; d < depth; d++)
	{
		info.blitter[d].BLTCDMOD = rastport->BitMap->BytesPerRow;
		info.blitter[d].BLTCDPT  = rastport->BitMap->Planes[d];

		fill(&info.blitter[d], x1, y1, x2, y2);
	}
	QBlit(&info.blit_node);
}

void BlitterDrawer::fill(
	Blitter *   blitter,
	const UWORD x1,
	const UWORD y1,
	const UWORD x2,
	const UWORD y2)
{
	WORD  dx     = x2 - x1;
	WORD  dy     = y2 - y1;
	UWORD octant = 0;

	if (std::abs(dy) <= std::abs(dx))
	{
		octant |= SUD;
	}
	else
	{
		std::swap(dx, dy);
	}
	if (dy < 0)
	{
		octant |= SUL;
		dy = -dy;
	}
	if (dx < 0)
	{
		octant |= AUL;
		dx = -dx;
	}

	const ULONG offset = ((x1 & 0xfffe) >> 3) + y1 * blitter->BLTCDMOD;

	blitter->BLTAPT   = (APTR)(4 * dy - 2 * dx); // Acc
	blitter->BLTCDPT += offset;
	blitter->BLTAMOD  = 4 * (dy - dx); // Inc maj min
	blitter->BLTBMOD  = 4 * dy;        // Inc maj
	blitter->BLITCON0 = ((x1 & 0xf) << ASHIFTSHIFT) | MINTERM | CHANNEL;
	blitter->BLITCON1 = octant | LINEMODE;
	if ((2 * dy) < dx)
	{
		blitter->BLITCON1 |= SIGNFLAG;
	}
	blitter->BLTSIZE  = (dx << 6) + 66;
}

int BlitterDrawer::blit(
	Custom    *   custom __asm("a0"),
	BlitterInfo * info   __asm("a1"))
{
	const Blitter * blitter = &info->blitter[info->index];

	custom->bltadat = 0x8000;
	custom->bltbdat = 0xffff;
	custom->bltafwm = 0xffff;
	custom->bltalwm = 0xffff;
	custom->bltapt  = blitter->BLTAPT;
	custom->bltcpt  = blitter->BLTCDPT;
	custom->bltdpt  = blitter->BLTCDPT;
	custom->bltamod = blitter->BLTAMOD;
	custom->bltbmod = blitter->BLTBMOD;
	custom->bltcmod = blitter->BLTCDMOD;
	custom->bltdmod = blitter->BLTCDMOD;
	custom->bltcon0 = blitter->BLITCON0;
	custom->bltcon1 = blitter->BLITCON1;
	custom->bltsize = blitter->BLTSIZE;

	return sizeof(BlitterInfo::blitter) / sizeof(BlitterInfo::blitter[0]) - ++info->index;
}
