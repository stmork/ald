//
//	SPDX-License-Identifier: MIT
//	SPDX-FileCopyrightText: Copyright (C) 2026 Steffen A. Mork
//

#pragma once

#ifndef MORKNET_AMIGADEV_LIBPTR_H
#define MORKNET_AMIGADEV_LIBPTR_H

#include <cstdio>

#include <proto/exec.h>

namespace morknet::amigadev
{
	template<class T>
	class LibraryPointer
	{
		T *& library;

	public:
		LibraryPointer() = delete;
		inline LibraryPointer(
			T     *&     base_reference,
			const char * name,
			const ULONG  min_version = 0) noexcept : library(base_reference)
		{
			library = reinterpret_cast<T *>(OpenLibrary(name, min_version));

			if (library == nullptr)
			{
				fprintf(stderr, "%s (min. version %lu) not available!\n",
					name, min_version);
			}
		}

		inline ~LibraryPointer() noexcept
		{
			if (library != nullptr)
			{
				CloseLibrary(library);
			}
		}

		LibraryPointer(const LibraryPointer &) = delete;
		LibraryPointer & operator=(const LibraryPointer &) = delete;

		LibraryPointer(LibraryPointer &&) = delete;
		LibraryPointer & operator=(LibraryPointer &&) = delete;

		inline operator bool() const noexcept
		{
			return library != nullptr;
		}

		inline T * operator ->() const noexcept
		{
			return library;
		}
	};
}

#endif // MORKNET_AMIGA_LIBPTR_H
