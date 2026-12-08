# tools/link: a target's linked image against the original

Whole-image comparisons for any target (`--target`, default exe); they read build/link/<target>/ and the original
named in decompanion.toml.

| file | what |
|---|---|
| `imgcmp.py` | the section tables side by side, the differing bytes per section (the `cmp -l` count), the .reloc estimate; `--runs N` lists the first runs per section |
| `rdiff.py LO HI` | a dword-level sequence diff of a VA range, ours against the original's: blocks the image has and ours lacks (data and literals of removed code) as `insert` |
| `guard.sh [TARGET]` | the guard after a change: the target's build and grades, Rich / IAT / header, imgcmp, the ICF survivors and IAT prediction, then the exe's build, cmp and both gates |

The .reloc virtual size is LINK's estimate from the relocations of every loaded object, including the code
/OPT:REF removes: with the base relocations equal, the server's .reloc smaller than the image's (0xc60c vs 0xef34
at 75c84a92) measures removed code that the sources still lack.

Merged from a worker's scratch tools (2026-12): pe.py, cmpsec.py, reloc.py, ev.sh's metrics into imgcmp.py; rdiff.py;
guard.sh + ev.sh into guard.sh. Dropped as one-off experiments: search2..8.py, blk.py, udpblk.py, icfvar*.py,
icfdel.py, icfdiag.py, show.py, iat_eval.py.
