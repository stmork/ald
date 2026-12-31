#
#  SPDX-License-Identifier: MIT
#  SPDX-FileCopyrightText: Copyright (C) 2008-2026 Steffen A. Mork
#

cmake_minimum_required(VERSION 3.28)

project(Amiga-Blit
	VERSION 2.0
	DESCRIPTION "Amiga Blitter Line Draw Showcase"
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-O3 -Wall -Wextra -Wshadow -m68020-60 -mhard-float)

add_executable(${PROJECT_NAME} main.cc
	screen.h screen.cc
	drawer.h drawer.cc
	port.h port.cc
	demo.h demo.cc
)

add_custom_target(astyle
	WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
	COMMAND astyle
	*.cc *.h
)

add_custom_target(cppcheck
	WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
	COMMAND cppcheck
	-D_DEBUG
	--inline-suppr
	--suppress=unusedStructMember
	--suppress=syntaxError
	--enable=style,warning,performance,portability
	--language=c++ --std=c++20
	--xml-version=2 --force -q
	*.cc *.h
	2>cppcheck.xml
)

set_property(
	TARGET cppcheck
	APPEND
	PROPERTY ADDITIONAL_CLEAN_FILES ${CMAKE_SOURCE_DIR}/cppcheck.xml
)

target_link_options(${PROJECT_NAME} PRIVATE -lm)
