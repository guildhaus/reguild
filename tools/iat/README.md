# tools/iat: the import address table's order

`iatsim.py` predicts LINK 6.00.8447's IAT order from build/link/<target>/link.log and compares it with our image
and the original's. LINK collects the `.idata$5` contributions in load order (each import member one, each
NULL_THUNK_DATA member one), sorts them with VC6 LIBC's qsort by archive member name (`KERNEL32.dll`), moves each
null thunk behind its DLL's last contribution, and only then drops the thunks /OPT:REF removed: an import of
removed code still decides where the surviving ones land (notes/vc6-data.md s28).

    uv run python tools/iat/iatsim.py --target server         # predicted vs ours and vs the image
    uv run python tools/iat/iatsim.py --target server --seq   # the array in load order, REMOVED = not imported by the image
    uv run python tools/iat/iatsim.py --target server --orig --drop '#10' --insert 'Sleep:KERNEL32.dll@GetTickCount'

`--drop` / `--insert` are what-if edits of the array before the sort (the import a removed function would add,
placed after the first contribution of another import, `^` = at the front). For a /DLL link only the log's part
before "Start Generating .exp file" is LINK's own first pass. WS2_32 is imported by ordinal: the names are the
library's ordinals (`#10` ioctlsocket, `#11` inet_addr, `#12` inet_ntoa, `#115` WSAStartup, `#116` WSACleanup ..).

Merged from a worker's scratch tools (2026-12): sim.py / iat2.py / iatlist.py / t1.py (the prediction against ours
and the image, the hand-kept ordinal table) are the default output; seq.py is `--seq`; t2.py (arbitrary edits of
the sequence) is `--drop` / `--insert`; t3.py (one DLL's full predicted list) is dropped (`--seq`).

The mss32 batch of both games (round 26, notes/tl-layout-deferred.md, IAT): `mss32joint.py` lists the placements of
sfx's 20 removed imports that give the exe's and the TL's mss32 order at once (2700), `sfxfit.c` (any C compiler;
`sfx_imports.txt` is its list of sfx's surviving functions with the imports each pulls) searches arrangements of
sfx's removed wrappers under those placements for the exe's 7 /OPT:ICF survivors:

    python tools/icf/icfsim.py --target exe --dir build/link/exe_r26 --dump build/icf/exe.txt   # then make column 5 strict
    python tools/iat/mss32joint.py
    gcc -O2 -o build/iat/sfxfit.exe tools/iat/sfxfit.c
    build/iat/sfxfit.exe build/icf/exe_strict.txt tools/iat/sfx_imports.txt build/iat/mss32joint.txt 2000000 1 32

Round 37: the TL takes one of the joint placements (the nearest to the exe's, 8 wrappers moved, under
REGUILD_TARGET_tl in src/sfx.c); the exe keeps its own (its /OPT:ICF fit). mss32.lib's code member loads after
AIL_startup's thunk, so the placement's gap before AIL_last_error also moves it in the TL's /OPT:ICF array
(notes/tl-layout-deferred.md, round 37).
