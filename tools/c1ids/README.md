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

`solve --map M`: climb.py's mutation operators over the function; each mutant is compiled once through the proxy,
its walk read, the constrained expressions found again by their text and their residues checked against the
allowed sets. Mutants with every residue right are scored against the image and written as a `dcp try` file
(build/c1ids/NAME.solve.txt). The walk count is a cheap predicate only in the sense that it names the target; every
mutant still costs one compile (about 0.4 s, run in parallel).

`score [--map M] [--text FILE] [--show]`: one text (and map) against the image; `--show` prints the differing
stretches.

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

See notes/vc6-matching.md (round 45) for what was solved with it.
