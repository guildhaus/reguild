# c1ids: operand orders decided by optimizer ids

`c1ids.py` answers three questions for one function (TL, exe or server; `--target`):

1. **Which of its differences are id-decided, and what does each need?** (`oracle`)
2. **Where in the value-number walk must entries be added or removed for that?** (`vn`, `need`)
3. **Which source changes give it?** (`solve`, then `dcp try`)

It works on the compiler itself, through the c2ids proxy (tools/c2dag/c2ids.c, built by c2ids.py into
build/c2dag/ids/bin), not on a model of it.

## The rule it rests on

notes/vc6-matching.md, "The hash in a commutative operand's sort key": C2 sorts the operands of a commutative
tuple, and orders the evaluation of a sub's two operands, by `height << 24 | nodes << 16 | hash`. The hash of an
optimizer temporary without a defining tuple is `(id << 6) & 0xffff`; a load through one (`[temp + 0]`) keeps only
`(id & 3) << 14`; a local's or global's is `((id & 0x7ff) << 5) ^ (id >> 11)`.

An optimizer temporary's id is `32 * blocks + rank`: `blocks` counts the 32-id blocks C1's temporaries, the locals
and the globals took before the optimizer, `rank` is the temporary's place in the value-number walk (one entry per
distinct expression, in IL order). The base is a multiple of 32, so **`id & 3` (and `id & 0x1f`) is the rank's
residue**: `if (0)` blocks move every id by 32 and never change a residue; only entries added to or removed from
the walk do. A residue relation between two temporaries is a relation on the count of walk entries between their
first entries (mod 4) and on the count in front of both.

## The oracle (C2IDS_IDMAP)

The proxy hooks C2's hash function (FUN_1071f7f0; its only callers are the sort-key computations FUN_1071f734,
FUN_1071f5e8, FUN_1071fd83). With `C2IDS_IDMAP=ID:NEW,...` (hex) the sort sees symbol ID as id NEW inside the traced
function; nothing else reads the changed id. So a compile under a map is exactly the code the function would have
if only those ids were different.

`oracle` compiles the function, collects every symbol without a defining tuple whose hash enters a commutative or
sub tuple's key (`candidates`: optimizer temporaries; `--all` also locals and globals), moves each one alone by the
`--deltas` (default +1..+3: the residues; `wide`: every multiple of 32 within +-0x3e0 and every move within +-31,
for windows against a symbol's hash, i.e. SIB base / index orders) and compares each compile with the image
(`diff`: the instructions of the non-equal stretches of a difflib match of instruction keys, relocation fields and
branch displacements masked; `bytes`: dcp's positional count). `--greedy` then descends: every single move on top
of the best map so far, and with `--joint` every joint move of the candidates that meet in one tuple (2 or 3 of
them), until nothing improves. It prints the map and the commutative regroupings it changes.

`need --map M [--pairs]`: for every candidate the residues that keep the map's score (the others as mapped), the
pairwise relations (`x>y`, `x>=y`, ...) among the constrained ones, and the shift (mod 4) each segment of the walk
between two constrained temporaries needs.

`vn [--mark IDS]`: the walk, one row per entry: rank, id, residue, the first file line that uses it, and the
expression with its operands resolved (`ld(*adr(add(w,#10),#63))` is the load of `w->x`).

`solve --map M [--rel R] [--edits FILE] [--generated] [--depth N] [--modulus 4|1024]`: constructive. Single edits
are generated (climb.py's mutation operators, `mutants()`; or hand edits, one `label ||| old ||| new [||| nth]` per
line, `\n` for a line break; `--generated` both) and each is compiled once through the proxy: its walk gives the
shift of every constrained temporary (found again by its expression text), and a second compile with those ids
mapped back tells whether the edit changes the code otherwise (`neutral`). Combinations of up to `--depth` neutral
edits whose shifts add up to what the constraints need are put together (line patches; the same declaration
inserted twice counts once), compiled and scored against the image; the best go to build/c1ids/NAME.solve.txt for
`dcp try`. Constraints: the single sets of `need` (default), `--rel 670=1,67c>6fe,70f>68b,6cf<3` (residue relations
between the tree's temporaries, from `need --pairs`), or a window `--map 81d:800-80c --modulus 1024` (an id range
against a symbol's hash; mod 32 when an `if (0)` block may set the base).

climb.py `--c1ids-rel R`: the same relations as climb's first score (relations broken, then size / frame, then dcp
try's differing count for the mutants that break none). It reaches the relations but drifts the code (d2_DrawSlider:
4 rounds, every relation held, 4476 differing): the walk constraint alone is no guide; the neutral-edit
combination of `solve` is.

`score [--map M] [--text FILE] [--show]`: one text (and map) against the image; `--show` prints the differing
stretches.

## What it reuses

tools/c2dag/c2ids.c (the proxy; extended by C2IDS_IDMAP), c2ids.setup and c2trace (flags, INCLUDE, Src lines),
tools/search/climb.py (load / definition_span / obj_function / mutants; dcp try through climb), and the Zig dcp's
`try` for the final judgement. New here: the oracle, the relation analysis, the walk-shift measurement and the
combination of neutral edits.

## Validation

- **The proxy compiles what the build compiles**: `score` on the tree's text gives dcp's sizes and the same
  differing stretches as `dcp diff` (d3sky_DrawLayer, d3iot_LoadBGF, d2_OpenForm, cm_RunCouncilSession,
  d2_DrawSlider).
- **d2_DrawSlider (TL)**: the oracle's joint descent finds a map of five temporaries (`670:671, 67c:67f,
  68b:68c, 68f:690, 695:698`) under which the compile is the image's function byte for byte (diff 0, bytes 0,
  size 4699 = the image's). So every one of its 2257 differing bytes is an operand order decided by residues;
  round 44's relations A..D are part of it (A = 70f against 68b: a pair, found only by the joint step).
- **d3iot_LoadBGF (TL)**: `--deltas wide --lines 790` finds the SIB order of `desc.polys[j].mat == n` byte for the
  IV temporary 0x81d moved to 0x800..0x80c: the window round 12 had computed by hand.
- **Not id-decided**: d3sky_DrawLayer (a store scheduled one instruction later), cm_RunCouncilSession (a load
  scheduled earlier): no single or joint move changes them.

- **Solved with it** (round 45): d3iot_LoadBGF byte (window 0x800..0x80c: a -32 edit and a +4 edit combined);
  d2_DrawSlider 2257 -> 554 and back at its room (three `x = w->x;` reads and `(flen = (float)len) - pos1`).
- **Solved with it** (round 46): d2_DrawSlider byte. The relations allow ANY +2 (mod 4) of the walk between w->x's
  first entry (rank 41) and spr3->h's (rank 76) (or between spr1->h's and w->y's): reason over the relations, not
  over the single sets. The lever was a hand-edit family: `(float)(a / b)` around a float quotient (one conversion
  entry, code-neutral on float operands); `solve --edits` measured 20 such wraps in 15 s and found `hx3 + nx`
  byte. `extra_mutants` now generates these wraps (`fwrap@LINE`) for `solve --generated`.

See notes/vc6-matching.md ("The id oracle", round 45) and notes/tl-layout-deferred.md (round 45).

## mention.py: symbol ids by first mention, the image's strength-reduction lists (round 54)

`c1ids.py` moves optimizer temporaries. The other half of every sort key is a symbol: a local, a piece of a local
aggregate, a global. Their ids are the order of first mention in the function's text, dead code included, and
the terms of a sum sort by the SUM of their symbols' ids (mod 0x400); the sorted order is the order of the
strength reducer's candidate list, which the image shows in each loop preheader as the order of its pointer
differences. `mention.py` (same directory, same proxy and compile path as c1ids):

- `subs NAME`: the preheaders' differences of the image and of ours, per surviving base: the candidate lists
  side by side. Run it before any id work on a function with several arrays under one index.
- `ids NAME`: the symbols in id order.
- `try NAME --block FILE --anchor TEXT`, `climb ...`: an `if (0)` block of mention statements in front of the
  code, scored with frame offsets masked; `climb` searches the block's order (and a filler count).
- `mention.masked(fn, code, rel)`: the instruction diff with `[esp + X]` masked, the measure to use while frame
  slots are still open (dcp's byte count is dominated by them).

Validation: d3anim_WriteVerts (TL). `subs` showed the image's nine lists; the plain term order gives five, one
late mention of S[0][5] (the z line's pk[0][1] product at the statement's end) eight, with all nine base
registers and the image's size; a uniform id shift scan (`C2IDS_IDSHIFT`, every number hex: write `0x`, see tools/c2dag/c2ids.py) then showed a valley that disabled
code behind the switch realizes: all nine lists, 35 -> 9 masked instructions (c1ids diff 249 -> 188). The block search itself was
checked on the same function (a three-statement block changes the lists as the model says) and on
d3anim_CalculateAnimNormals, where it showed the side effect to watch: the fifth statement of a block adds a C1
block and moves every optimizer id by 32. Rules: notes/vc6-matching.md, "Symbol ids are a first-mention order".
