# Amiga Blitter Line Draw Showcase
Inspired by the Blitter subpixel drawing work of [Niklas
Ekström](https://github.com/niklasekstrom/blitter-subpixel-line) I found a
way to draw antialiased lines with the Amiga Blitter without additional
computation work. The idea is to move three lines slightly apart of the
center line. Exactly one line on the exact sub pixel coordinates, one
slightly to the right of the line and the other slightly to the left. When
setting the colormap depending on the bit count of the color index there
should be an anti aliased appearance. When drawing three lines into each
bitmap there is a need of a color depth of three planes.

## Build
To build the demo you have to install the C++ 16.2 from the
[m68k-amigaos-gcc project](https://github.com/AmigaPorts/m68k-amigaos-gcc)
and an apropriate CMake toolchain to cross compile the source. Then you only
need to cmake/make this project-

```
cmake -B build -DCMAKE_TOOLCHAIN_FILE=.../toolchain-m68k-amigaos.cmake
make -C build
```

## Execute
The resulting Amiga Hunk executable is in the build subdirectory and can
easily executed on UAE environments as well as of course real native
hardware.

# References
- https://github.com/AmigaPorts/m68k-amigaos-gcc
- https://github.com/niklasekstrom/blitter-subpixel-line
- https://www.markwrobel.dk/post/amiga-machine-code-letter12-linedraw2/
- https://www.markwrobel.dk/post/amiga-machine-code-letter12-linedraw3/
