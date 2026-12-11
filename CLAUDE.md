# gildegold: rules for Claude

## Reconstructing code the original removed

The goal is the byte match. The way there is to reconstruct the original sources as they probably were.

- Everything that was plausibly part of the original source is added when evidence suggests it: a literal or datum
  no surviving code reads, a library member or import that nothing surviving pulls, a COMDAT that keeps an /OPT:ICF
  survivor, relocations or literal-pool entries of removed code, an object the Rich header counts.
- If evidence suggests that an unused function existed (removed by /OPT:REF), add it.
- Where the evidence says what it did, reconstruct it as it probably was.
- Where we do not know what it did, add the minimal function that satisfies the byte match (a body that pulls the
  right member or import, or has the key size that keeps the image's ICF survivor). Commit it; do not leave it out
  because its body is unknown.
- Comments stay honest: say what the image proves (the evidence, with addresses) and what is ours (reconstructed
  or minimal). Example: `srv_Talk` in src/server_main.c.

## Build settings

- The build is CMakeLists.txt (CMake + Ninja, cmake/vc6.cmake, built in build-cmake/). Compiler, flags, archives,
  library order, object order (the server's units), link time, subsystem, exports and resources are set there.
  decompanion.toml holds only the build directory, each target's original (path, sha256) and the build's `output`,
  and [paths].
- Configure once per checkout (CMake and Ninja are WinLibs', in `[paths] ninja`'s directory):
  `cmake -G Ninja -B build-cmake --toolchain cmake/vc6.cmake -DCMAKE_MAKE_PROGRAM=<ninja.exe>`.
- A build setting needs evidence like any source change. Write its reason in notes/build-reasons.md (where every
  reason that decompanion.toml once held is kept) and point to it from the setting's comment in CMakeLists.txt.
- tools/ holds the research tools of the matching phase. Those that call dcp (tools/target.py and its users,
  tools/exe, tools/search, tools/sweep, tools/c2dag, ...) need the Rust dcp (decompanion commit 79908c6); they are
  kept as history and do not work with the Zig dcp.

## dcp

The build is CMake + Ninja (`cmake -G Ninja -B build-cmake --toolchain cmake/vc6.cmake`, then `dcp build`). dcp
compares the built images with the originals item by item; every command runs from the project root, prints plain
lines (addresses `0x%08x`) and exits 1 when something is wrong.

- `dcp build`: runs the build (`ninja -C build-cmake -k 0`), names each failed unit with its compiler output, then
  per target the status line and the guard. It must exit 0 before every commit.
- `dcp status [exe|server]`: the image (equal or not, sha256, headers), the items by state, coverage per section.
- `dcp list [exe|server] [--state draft|missing|unplaced] [--unit U] [--by diff]`: what still needs matching.
- `dcp diff [exe|server] NAME|0xADDR [--context N]`: one item side by side with the original.
- `dcp try [exe|server] NAME FILE [--apply N]`: variants of one function, compiled and judged without a link. FILE
  holds sections starting with `//-- label`, each the function's whole new definition. Write FILE outside the tree;
  `--apply N` writes variant N into the source, then `dcp build`.
- `dcp check [--update]`: the guard. `matched/<target>.txt` lists the items that must stay byte; `dcp check` fails
  when one fell. After making items byte (or adding new ones), `dcp check --update` and commit the lists with the
  work.
- `dcp uncovered [exe|server] [--kind K]`: the original's bytes no item covers.

What is where in the original: `addrs/<target>.txt`, one `0x%08x name` per line in address order (the name as our
link's map has it without C decoration; `unit:name` for a static two units define). A function or datum of the
original added to the sources gets its line there; one the original does not hold (reconstructed removed code, see
above) gets none. The address comments in the sources are for people; dcp does not read them.
Files: UTF-8 without BOM, LF. Never edit build/ or build-cmake/.
