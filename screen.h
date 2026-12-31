//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef MORKNET_AMIGADEV_SCREEN_H
#define MORKNET_AMIGADEV_SCREEN_H

#include <intuition/screens.h>
#include <exec/ports.h>

namespace morknet::amigadev
{
	class DemoMsgPort
	{
		struct MsgPort * port = nullptr;

	public:

		DemoMsgPort();

		~DemoMsgPort();

		inline operator bool () const
		{
			return port != nullptr;
		}
		inline operator struct MsgPort * () const
		{
			return port;
		}

		void wait();
	};


	class DemoScreen
	{
		struct Screen    *    screen = nullptr;
		struct DemoMsgPort    display_port;
		struct DemoMsgPort    safe_port;
		struct ScreenBuffer * buffers[2] {};
		unsigned              buffer_index = 0;

	public:
		explicit DemoScreen(const char * title);
		~DemoScreen();

		operator bool () const;

		inline operator struct Screen * () const
		{
			return screen;
		}

		inline operator struct ScreenBuffer * () const
		{
			return buffers[buffer_index];
		}

		void wait(const bool first);
		void change(const bool first);
	};
}

#endif // SCREEN_H
