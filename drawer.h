//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef MORKNET_AMIGADEV_ABSTRACTDRAWER_H
#define MORKNET_AMIGADEV_ABSTRACTDRAWER_H

#include <graphics/rastport.h>
#include <intuition/screens.h>
#include <hardware/blit.h>
#include <hardware/custom.h>

#include "screen.h"

namespace morknet::amigadev
{
	class AbstractDrawer
	{
	public:
		virtual void clear(RastPort * rastport) = 0;
		virtual void line(
			RastPort  *  rastport,
			const double x1,
			const double y1,
			const double x2,
			const double y2) = 0;
	};

	class GfxDrawer : public AbstractDrawer
	{
	protected:
		const unsigned  xmax, ymax, bar_height;

	public:
		explicit GfxDrawer(Screen * screen);

		void clear(RastPort * rastport) override;
		void line(
			RastPort  *  rastport,
			const double x1,
			const double y1,
			const double x2,
			const double y2) override;
	};

	struct Blitter
	{
		APTR  BLTAPT;
		APTR  BLTCDPT;
		UWORD BLTAMOD;
		UWORD BLTBMOD;
		UWORD BLTCDMOD;
		UWORD BLITCON0;
		UWORD BLITCON1;
		UWORD BLTSIZE;
	};

	struct BlitterInfo
	{
		bltnode blit_node {};
		UWORD   pad;
		ULONG   index = 0;
		Blitter blitter[3];
	};

	class BlitterDrawer : public GfxDrawer
	{
		static constexpr UWORD MINTERM = ABC | ABNC | NABC | NANBC;
		static constexpr UWORD CHANNEL = SRCC | SRCA | DEST;

		BlitterInfo info{};

	public:
		explicit BlitterDrawer(Screen * screen);
		void line(
			RastPort  *  rastport,
			const double x1,
			const double y1,
			const double x2,
			const double y2) override;

	private:
		void fill(
			Blitter  *  blitter,
			const UWORD x1,
			const UWORD y1,
			const UWORD x2,
			const UWORD y2);

		static int blit(
			Custom    *   custom,
			BlitterInfo * info);
	};
}

#endif // ABSTRACTDRAWER_H
