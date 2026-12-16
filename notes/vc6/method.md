# Method

How to work an unmatched function: premise, reading before the first variant, choosing and probing variants, races, and what to check when stuck.

## Premise

- The original is plain portable 2001 C. First remove what nobody typed: `goto`, `volatile`, puns, cast macros, byte offsets, hand pointer walks and copy loops, hoisted deltas, accumulators, guarded do-whiles, renamed locals, defaults overwritten in one arm. Keep an odd form only if no typed form gives the bytes.
- Keep visibly original forms (`strcpy` over a copy loop, a known algorithm's published spelling) even when distance rises. A small distance behind an odd construct is a local optimum; a form hitting the size but contradicting the listing is wrong.
- Distance is not monotone: judge variants by where they differ, not by count.
- Meaning before allocation: a slot hunk in a fill is a wrong field, a store to another local's slot another variable, a redundant test or reload a real statement, two registers with different constants a swapped value, a +4 or one-byte displacement a wrong member or field order. "Allocation only" diffs are usually wrong fields, indices, arguments or variables.
- The lever is rarely in the hunk: look at other returns, scopes, far earlier statements, and outside (macro temps, member/global types, prototypes, callees above, declarations before, unit boundaries). One block compiling differently in two functions → the cause is outside it.
- Match same-unit callees defined above first: VC6 uses their register and escape knowledge.

## Before the first variant

- Port a byte-matched sibling or twin first (loop shapes, which values are locals, flag placement, names); its differing lines are the first variants.
- Rule the outside out: preprocessed text, callee prototypes (a conflicting redeclaration in front compiles in C, so parameter types can be probed in place), the declaration count above (one more include, even empty, moves code; `#define`s do not), cl flags.
- Mask `[esp+X]`, `[ebp-X]` and jump targets in both listings; the rest are the real hunks. Locate the size gap by summing hunk lengths per side before choosing a lever.
- Per hunk write down what the original does (which value where, loaded when), read as unknown code, with esp recomputed for pending pushes.
- Map slots by instruction position: one of ours to several original slots → split per loop or block; several to one → merge. Derive the whole slot table first (a split and a merge can each look worse alone). A fixed-offset array with a non-identity slot map is an operand order.
- Count per-slot references by following push depth over the flow graph, not linearly.
- An `[esp+arg]` read may be an uninitialised local packed into a dead parameter slot: check the writes.
- Grep the whole original disassembly for an odd form and read matched functions with it; a form no matched function shows is an unfound construct.
- Recover straight-line order from live ranges: integer and x87 streams keep their own order (their interleave says nothing); a value held in one scratch register from def to use had no statement between needing it. Never infer store order from scheduled stores: search it.
- A compare load with unrelated stores interleaved → those stores stand next to the compare.
- A load hoisted above a branch and held on the x87 stack across a call is the other path's value: trace each st(i). `fxch` hunks are stack-slot order first.
- Fix order: loop shapes (a sum's operand order follows function-wide state), FPU-side differences (they move the frame packer), then the frame; in a far draft frame size first (conflicting observations: try both). Then the earliest register race: a new candidate shifts the eax→ecx→edx rotation after it.
- Loop IVs differ → check the callee's real parameter types. Unexplained caller difference → an undeclared callee (implicit int).

## Choosing variants

- Try single statement moves, swaps and init reorders first, even under an "allocation only" note.
- Script rounds over one small block, rest fixed: all orders up to 7 statements, else sampling plus move/swap hill climb; exit-form products; block vs function scope per local; named local vs inline; library call vs loop; 2^n subsets of a mechanism over its sites.
- Levers neutral alone often work together: test products, not greedy rounds.
- Block-scope a record before permuting its fill: scope changes which orders the scheduler keeps.
- Reload-order or equal-count slot hunks → sweep `= 0` / `= -1` initialisers per local and pair; swapped reloads at a loop exit → one dead `v = 0;` per local at the start.
- Pushes placed differently → count `return`s; one beyond "guards + one final" is the suspect. Several `ret`s ≠ several returns.
- Block order follows only the flow graph and which edge jumps; spellings of one graph (order, labels, goto vs nesting, `!`/`!=`, `||` vs if/else vs continue) compile alike: change the graph (decided re-tests, duplicated statements, flags).
- Tail merged in one side only → another block precedes the exit label: change the graph so a different return finishes first.
- A typed parameter alias (`T *m = p;`) usually folds but can steer allocation: measure each removal.
- Header drift → prefer: one true prototype; typed locals/fields at callers; a caller-unit-only declaration; K&R; a cast last.
- Write a removed function only from evidence (literal, library pull, import, folding key), with no undemanded literals.

## Probing

Probes are never kept.

- Duplicate, delete or change a constant at one site to see what a hunk depends on; a hit on a duplicate = two uses in the original; a meaning-changing flip names the statement to respell.
- Deleting `v = global;` fixes it → the original reads at each use. Hits on many unrelated statements → a value-numbering tie with no local lever.
- `{ static T *pp; pp = &v; }` or `volatile` removes the hunk → v is memory-homed; find the plain cause.
- Split piece vs two variables: make the variable dead behind a block.
- Locate register hunks by position: a no-code reference (`{ extern int p, p2; p2 = p; }` or `q = V;`, q global) before each statement; where the original's allocation appears, it had one more reference.
- Reference probes must add no temp: `g = k;` is clean, `g = k + 7;` adds a rotating `lea`.
- One copy or register off from a matched sibling → sweep `lbl:;` before each statement (labels survive as block boundaries); `__asm { lbl: }` is mostly neutral and probes asm reference counts.
- Callee knowledge: make it an opaque extern against a declaration-only control. "Callee must be known" → make it unknown and find the plain local that matches.
- Plain-char sign dependences: diff builds with and without `/J`.
- A whole family identical → the mechanism misses the hunk; a moved difference, even worse → right mechanism.

## Register, id and frame races

- V losing register R to an earlier X has three causes: X's priority above V's (add a V reference); X's neighbour needing R (cost 100 × its savings); V's other registers taken (an interference). Check all three.
- Write priorities per block as `a*P0 + b*P1 + ...`; the coefficients say where one more reference or candidate is needed. Measure margins, not instruction counts.
- A meaning-changing edit giving the original's code apart from its own instructions proves the race is the whole difference.
- Whole region off → a reused loop counter live across calls where the original had a second variable; tuning cannot fix it. A `volatile` or cast added for one hunk is suspect when allocation is off later.
- Operand order swapped in a sum, SIB or `test a,b`, every spelling equal → decided by ids: find them and neutral edits that move them. No lever: spelling, grouping, parens, reversed compares, no-op casts.
- Id-decided orders are bounds on walk distances plus a base residue: write pairwise relations, edit entries in one stretch, scan shifts mod 0x400, steps of 32 then 1.
- Ties also follow the count of symbols declared before the function (period 64).
- Frame order is a count question: replay packer and sort over reference counts to find the local needing one more or less. Equal-size records with very different counts → meaning first.
- Extra frame slot holding a compiler temp → map both frames; block-scope the loop's variables.
- Remove earlier fits (dead blocks, size locals) before measuring; compare decision lists. With a wrong frame size, drop the frame term from the climb score.

## When stuck

- "Ruled out" holds only for its base: re-try after any statement or rotation change. An order found under wrong allocation is no evidence. Old mechanisms can be wrong; code-shape claims hold up, declaration claims go stale.
- Judge near-misses and header changes on complete rebuilds: other units flip. A function breaking under an unrelated header change → declaration set: bisect the header.
- Identical instructions, differing bytes → a short vs near jump to another cross-jump copy.
- `sbb`/`inc`/`xchg` after the last `ret` → a switch table. Bytes past a 16-aligned end meet padding: maybe one instruction less.
- One-off `fild`/`fdivp` vs `fidiv` regression → rebuild first.
- Many hunks after a rename → an old-name call compiles as implicit `int f()`; rename all at once. At /W1 VC6 hides C4013 and converts `char *` to `unsigned char *` silently.
- cl.exe spins on rough huge drafts: grow from a stub.
- Return type clash in a unit is C2371; parameter clash only C4028 (later wins); across units nothing checks. `T f();` fits only promotion-safe parameters (no char, short, float); else `#ifdef _MSC_VER` with the conforming `#else`.
- Merging record views: rename clashing fields at other offsets first, then let C2039 list users.
- Never retype a `char *` with `c[k]`, `*c`, `c + n` uses, or `(T *)(i + 0x4c)` without the field in the same edit: arithmetic scales silently.
- Cast stripping: never in a `#define` or before `+ - [`; regexes eat call parentheses; track warnings by line.
- Data: diff raw dwords with pointers as wildcards; byte-compare every named datum; grep code for an address (pushed immediates) before calling a datum readerless; check common groups' start, extent and COMM size.
