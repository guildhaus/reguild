# gildegold

A byte-matching reconstruction of the sources of "The Guild Gold" German Edition (GildeGold.exe, server\server.dll and
GildeGold_TL.exe), built with the original's toolchain.

## Setup

Windows only, with The Guild Gold (GOG) installed. From the repository root, with the path of your install:

```bat
tools\bootstrap.cmd "C:\Program Files\GOG Galaxy\Games\The Guild Gold"
```

This installs the [toolchain](#toolchain), saves the game's path and configures the build
in `build-cmake/`. No admin rights needed; the game install is only read. Run it again with another path to switch
installs.

Smart App Control on Windows might block the execution of the old compilers so you either
need to turn it off or build in some sandboxed environment.

## Build

```bat
.toolchain\cmake\bin\cmake --build --preset verify  :: build, then compare each image with the original
.toolchain\cmake\bin\cmake --build --preset vc6     :: only build
```

The images are `build-cmake\GildeGold.exe`, `server.dll` and `GildeGold_TL.exe`; `verify` compares each with the
game's original byte for byte and fails when one differs.

## Toolchain

`tools\bootstrap.cmd` puts everything into `.toolchain/`: Visual C++ 6.0 SP5 + Processor Pack, the
DirectX and Platform SDK libraries the original was linked with, CMake, Ninja and 7-Zip. Each download is pinned by
URL and sha256 in [tools/bootstrap.ps1](tools/bootstrap.ps1).

LINK.EXE is patched to use `LNKCRT.dll` ([tools/toolchain/lnkcrt](tools/toolchain/lnkcrt)): it gives LINK the VC6
`qsort` and the original's link time stamp, so the images come out byte-identical.
