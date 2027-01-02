//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include "demo.h"

#include <cmath>
#include <cstdio>

#include <proto/graphics.h>

using namespace morknet::amigadev;

/*************************************************************************
**                                                                      **
**                        Standard Gfx drawer                           **
**                                                                      **
*************************************************************************/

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

/*************************************************************************
**                                                                      **
**                        Blitter drawer                                **
**                                                                      **
*************************************************************************/

BlitterDrawer::BlitterDrawer(Screen * screen) : GfxDrawer(screen)
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"

	info.blit_node.function = reinterpret_cast<decltype(bltnode::function)>(&BlitterDrawer::blit);
	info.blit_node.cleanup  = nullptr;

#pragma GCC diagnostic pop
}

void BlitterDrawer::line(
	RastPort  *  rastport,
	const double x1,
	const double y1,
	const double x2,
	const double y2)
{
	info.index = 0;
	for (UBYTE d = 0; d < DEPTH; d++)
	{
		info.blitter[d].BLTCMOD = rastport->BitMap->BytesPerRow;
		info.blitter[d].BLTCPT  = rastport->BitMap->Planes[d];
		info.blitter[d].BLTDPT  = rastport->BitMap->Planes[d];

		fill(&info.blitter[d], x1, y1, x2, y2);
	}
	QBlit(&info.blit_node);
}

void BlitterDrawer::fill(
	Blitter  *  blitter,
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
		// dy is already the minor inc, so dx is the major inc
		octant |= SUD;
	}
	else
	{
		// Now, dy is the minor inc, dx is the major inc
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

	const ULONG offset    = ((x1 >> 3) & 0xfffe) + y1 * blitter->BLTCMOD;
	const LONG  error_acc = 4 * dy - 2 * dx;

	blitter->BLTAPT  = (APTR)error_acc;
	blitter->BLTCPT  = (APTR)((ULONG)blitter->BLTCPT + offset);
	blitter->BLTDPT  = (APTR)((ULONG)blitter->BLTDPT + offset);
	blitter->BLTAMOD = 4 * (dy - dx); // Inc maj min
	blitter->BLTBMOD = 4 *  dy;       // Inc maj
	blitter->BLTCON0 = ((x1 & 0xf) << ASHIFTSHIFT) | MINTERM | CHANNEL;
	blitter->BLTCON1 = octant | LINEMODE;
	if (error_acc < 0)
	{
		blitter->BLTCON1 |= SIGNFLAG;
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
	custom->bltcpt  = blitter->BLTCPT;
	custom->bltdpt  = blitter->BLTDPT;
	custom->bltamod = blitter->BLTAMOD;
	custom->bltbmod = blitter->BLTBMOD;
	custom->bltcmod = blitter->BLTCMOD;
	custom->bltcon0 = blitter->BLTCON0;
	custom->bltcon1 = blitter->BLTCON1;
	custom->bltsize = blitter->BLTSIZE;

	return sizeof(BlitterInfo::blitter) / sizeof(BlitterInfo::blitter[0]) - ++info->index;
}

/*************************************************************************
**                                                                      **
**                        Subpixel Blitter drawer                       **
**                                                                      **
*************************************************************************/

SubPixelDrawer::SubPixelDrawer(Screen * screen) : BlitterDrawer(screen)
{
}

void SubPixelDrawer::line(
	RastPort  *  rastport,
	const double x1,
	const double y1,
	const double x2,
	const double y2)
{
	info.index = 0;
	for (UBYTE d = 0; d < DEPTH; d++)
	{
		info.blitter[d].BLTCMOD = rastport->BitMap->BytesPerRow;
		info.blitter[d].BLTCPT  = rastport->BitMap->Planes[d];
		info.blitter[d].BLTDPT  = rastport->BitMap->Planes[d];

		fill_subpixel(&info.blitter[d], x1, y1, x2, y2);
	}
	QBlit(&info.blit_node);
}

void SubPixelDrawer::fill_subpixel(
	Blitter   *  blitter,
	const double fx1,
	const double fy1,
	const double fx2,
	const double fy2)
{
	const LONG  x1     = std::floor(fx1);
	const LONG  y1     = std::floor(fy1);
	double      dx     = fx2 - fx1;
	double      dy     = fy2 - fy1;
	double      frac_x = 1.0;
	double      frac_y = 1.0;
	UWORD       octant = 0;

	if (std::abs(dy) <= std::abs(dx))
	{
		// dy is already the minor inc, so dx is the major inc
		octant |= SUD;
		frac_x = fx1 - x1;
		frac_y = fy1 - y1;
	}
	else
	{
		// Now, dy is the minor inc, dx is the major inc
		std::swap(dx,     dy);

		frac_y = fx1 - x1;
		frac_x = fy1 - y1;
	}
	if (dy < 0)
	{
		octant |= SUL;
		dy      = -dy;
	}
	if (dx < 0)
	{
		octant |= AUL;
		dx      = -dx;
	}

	const UWORD ux        = UWORD(fx1);
	const ULONG offset    = ((ux >> 3) & 0xfffe) + UWORD(fy1) * blitter->BLTCMOD;
	const LONG  error_acc = 16.0 * dy * frac_x - 8.0 * dx * frac_y;

	blitter->BLTAPT  = (APTR)error_acc;
	blitter->BLTCPT  = (APTR)((ULONG)blitter->BLTCPT + offset);
	blitter->BLTDPT  = (APTR)((ULONG)blitter->BLTDPT + offset);
	blitter->BLTAMOD = 16.0 * (dy - dx); // Inc maj min
	blitter->BLTBMOD = 16.0 *  dy;       // Inc maj
	blitter->BLTCON0 = ((ux & 0xf) << ASHIFTSHIFT) | MINTERM | CHANNEL;
	blitter->BLTCON1 = octant | LINEMODE;

	if (error_acc < 0)
	{
		blitter->BLTCON1 |= SIGNFLAG;
	}
	blitter->BLTSIZE  = (UWORD(dx + 0.5) << 6) + 66;
}

/*************************************************************************
**                                                                      **
**                        Antialiased Blitter drawer                    **
**                                                                      **
*************************************************************************/

AntiAliasDrawer::AntiAliasDrawer(Screen * screen) : SubPixelDrawer(screen)
{
}

void AntiAliasDrawer::line(
	RastPort  *  rastport,
	const double x1,
	const double y1,
	const double x2,
	const double y2)
{
	const double dx  = x2 - x1;
	const double dy  = y2 - y1;
	const double len = std::sqrt(dx * dx + dy * dy);
	const double ax  = -0.25 * dy / len;
	const double ay  =  0.25 * dx / len;

	info.index = 0;
	for (UBYTE d = 0; d < DEPTH; d++)
	{
		info.blitter[d].BLTCMOD = rastport->BitMap->BytesPerRow;
		info.blitter[d].BLTCPT  = rastport->BitMap->Planes[d];
	}
	fill_subpixel(&info.blitter[0], x1 + ax, y1 + ay, x2 + ax, y2 + ay);
	fill_subpixel(&info.blitter[1], x1,      y1,      x2,      y2);
	fill_subpixel(&info.blitter[2], x1 - ax, y1 - ay, x2 - ax, y2 - ay);
	QBlit(&info.blit_node);
}

void Blitter::print() const
{
	printf("BLTAPT:   0x%04lx\n", (LONG)BLTAPT & 0xffff);
	printf("BLTAMOD:  0x%04x BLTBMOD:  0x%04x BLTCMOD:  0x%04x\n", BLTAMOD, BLTBMOD, BLTCMOD);
	printf("BLTCPT:  %6p BLITDPT: %6p\n", BLTCPT, BLTDPT);
	printf("BLTCON0:  0x%04x BLTCON1:  0x%04x\n", BLTCON0, BLTCON1);
	printf("BLTSIZE:  0x%04x\n", BLTSIZE);
}
