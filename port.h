//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef MORKNET_AMIGADEV_PORT_H
#define MORKNET_AMIGADEV_PORT_H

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
}

#endif // PORT_H
