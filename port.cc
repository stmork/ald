//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#include <proto/exec.h>

#include "port.h"

using namespace morknet::amigadev;

DemoMsgPort::DemoMsgPort()
{
	port = CreateMsgPort();
}

DemoMsgPort::~DemoMsgPort()
{
	if (port != nullptr)
	{
		DeleteMsgPort(port);
	}
}

void DemoMsgPort::wait()
{
	while (!GetMsg(port))
	{
		WaitPort(port);
	}
}
