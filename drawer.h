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
		GfxDrawer() = delete;
		explicit GfxDrawer(Screen * screen);

		void clear(RastPort * rastport) override;
		virtual void line(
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
	protected:
		static constexpr UWORD MINTERM = ABC | ABNC | NABC | NANBC;
		static constexpr UWORD CHANNEL = SRCC | SRCA | DEST;
		static constexpr UBYTE DEPTH   = sizeof(BlitterInfo::blitter) / sizeof(BlitterInfo::blitter[0]);

		BlitterInfo info{};

	public:
		BlitterDrawer() = delete;
		explicit BlitterDrawer(Screen * screen);

		virtual void line(
			RastPort  *  rastport,
			const double x1,
			const double y1,
			const double x2,
			const double y2) override;

		void fill(
			Blitter  *  blitter,
			const UWORD x1,
			const UWORD y1,
			const UWORD x2,
			const UWORD y2);

	private:
		static int blit(
			Custom    *   custom,
			BlitterInfo * info);
	};

	class SubPixelDrawer : public BlitterDrawer
	{
	public:
		SubPixelDrawer() = delete;
		explicit SubPixelDrawer(Screen * screen);

		void line(
			RastPort  *  rastport,
			const double x1,
			const double y1,
			const double x2,
			const double y2) override;

	protected:
		void fill_subpixel(
			Blitter   *  blitter,
			const double x1,
			const double y1,
			const double x2,
			const double y2);
	};

	class AntiAliasDrawer : public SubPixelDrawer
	{
	public:
		AntiAliasDrawer() = delete;
		explicit AntiAliasDrawer(Screen * screen);

		void line(
			RastPort  *  rastport,
			const double x1,
			const double y1,
			const double x2,
			const double y2) override;

	};
}

#endif // ABSTRACTDRAWER_H
