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
  decompanion.toml holds only each target's original (path, sha256) and the build's `output`; dcp reads the build
  (`ninja -t commands`) and declares none of it. `dcp libs` and `dcp toolchain declare` no longer exist.
- Configure once per checkout: `cmake -G Ninja -B build-cmake --toolchain cmake/vc6.cmake` (Ninja and CMake from
  `[paths] ninja`'s directory). Then `dcp build`, `dcp link`, `dcp check` as before, `--target server` for the DLL.
- A build setting needs evidence like any source change. Write its reason in notes/build-reasons.md (where every
  reason that decompanion.toml once held is kept) and point to it from the setting's comment in CMakeLists.txt.
- Tools read the build through tools/target.py (`cflags`, `units`, `toolchain_root`), not decompanion.toml.
