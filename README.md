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

## Mysterious world of blitter line mode..
From Toni Willen, a WinUAE developer in post https://eab.abime.net/showpost.php?p=206412&postcount=6

- D-channel can be disabled. No effect on anything.. (even speed of blit stays the same)
- C must be enabled (nothing is drawn without C)
- B (not tested)
- disabling A stops BLTAPT from updating (result is incorrect lines)
- BLTDMOD is not used in line mode. BLTCMOD is used for both C and D.

And here is the most interesting undocumented feature ever:

- First pixel is written to address pointed by BLTDPT, all following pixels are written to address pointed by BLTCPT! (Demos Cardamon and Cardamom)
Toni Wilen is offline  	

# References
- https://github.com/AmigaPorts/m68k-amigaos-gcc
- https://github.com/niklasekstrom/blitter-subpixel-line
- https://github.com/Kalmalyzer/subpixel-blitter-line
- https://eab.abime.net/showpost.php?p=206412&postcount=6
- https://www.markwrobel.dk/post/amiga-machine-code-letter12-linedraw2/
- https://www.markwrobel.dk/post/amiga-machine-code-letter12-linedraw3/
