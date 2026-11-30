# VC6 SP5+PP /O2: the deep worker's guide

Read this file whole before the first item; it is the method. The cases behind it (about 1000 rules, each "what
the diff shows -> what the source was", with the functions it was found on) are in `notes/vc6-matching.md`,
grouped by the symptom you see in the diff, with a contents list of sub-symptoms at its top: go to the section
of your hunk class, or search by instruction or construct (`grep -n "fst \|rep stosd\|shrink" notes/vc6-matching.md`). Data, link and layout rules are in
`notes/vc6-data.md` (not needed for matching a function's code). A function named in a note is byte unless the
note says otherwise: `dcp fn NAME` shows the source that matched. Float constants read from 0x5eb780.. (and other
`__real@` runs) are VC6's pooled literals: write `1.0f` / `0.0f` / `0.5`, never an object (vc6-data.md).

## 1. The premise: the original was ordinary code
Every function that an earlier pass had given up on and that matched later had the same history: an earlier pass reached its best
distance with an unusual construct, and the byte match was plainer code. The remaining hunks then looked like
"allocation only, no source lever", and never were. So:
- **List what a game programmer of 2001 would not have typed, and replace that first**: a `goto` (to a shared
  exit, into another arm, past an increment), a `volatile`, a hand-advanced pointer or byte offset, a hand-written
  string copy loop, `memset` of an id array, a local that only renames a global, a "default" assigned at the top
  and overwritten in one arm, two arrays where one would do, raw `(char *)p + n`.
- **A small distance behind an odd construct is a local optimum, not a near miss.** A trick fixes the hunk it
  was aimed at and changes what VC6 sees elsewhere (a block layout, a reference count, an operand rank).
- **The distance is not monotone.** A provably right change can raise it (main_SearchNetworkGame 281 -> 348
  before byte): the scratch registers rotate through the whole function, so everything behind an unfixed spot is
  out of step. Keep what is visibly the original's (copy shapes, frame size, block layout) and go on from there.
  Choose between variants by WHERE they differ, not by the count: the right layout with a wrong detail is one
  step from byte (vfs_Tfopen: the variant that led to byte stood at 98 ins, the dead end at 6).
- **The lever is rarely in the hunk's own statement.** It is another `return`, a declaration's scope, where an
  assignment stands, a statement 60 lines earlier. Variants of the hunk's statement get one generated round.

## 2. Before the first variant
1. `python tools/sweep/twin.py NAME`: a byte function with nearly the same statements (the game is full of
   copies: main_ / lobby_, sv_ / sv_t, the surf_ scalers, per-profession handlers). Its differing lines are your
   first variants. After a match, `twin.py NAME --all` finds the copies still below byte.
2. Same-unit callees first: VC6 knows which registers a function defined above leaves alone and keeps values
   in ecx / edx across the call. A callee below byte moves its callers (gm_PlayerRecord to byte took its caller
   45 -> 12). Check the callees' grades; match them first.
   Layout is deep work and comes first: when a hunk only matches with a callee VC6 does not know (a renamed
   external copy in a scratch unit), first probe what the callee's text tells VC6 (the callee summary in
   vc6-matching.md: escape per pointer parameter, the globals it writes, taken from the text, dead code included;
   `tools/c2dag/unitprobe.py`). A pointer passed as an `int` parameter escapes the caller's local and keeps the
   callee's bytes (cm_SendCutEntry -> cm_FightFrame byte); only when callers on both sides of an
   address need different knowledge is it a unit boundary: split the unit yourself (`dcp unit split`), prove no
   grade falls, commit `layout: ...` as an item.
3. Read the hunks: `dcp asmdiff NAME --changed --lines`, `dcp diffclass NAME`, `dcp frame NAME` when slots or
   the frame differ. Write down per hunk what the ORIGINAL does (which value sits where, loaded when), not what
   ours does wrong.
4. Meaning before allocation. A one-instruction slot hunk inside a record fill is a wrong field index until
   proven otherwise; a store into "another local's slot" is another variable; a redundant test, a reload, a
   second load of a parameter are statements of the original. Section "It was a meaning bug" in the reference.
5. The declaration set is dcp's business, not yours. VC6 breaks some register ties by how many symbols were
   declared before the function (period 64), so headers can move a function's code. dcp sweeps that by itself
   (in `dcp try` on a close row, in `dcp grade`, in `dcp build` for a function that fell) and prints one of two
   lines: "this text is byte under a declaration set: done (proven)" - the item is finished - or "no declaration
   set makes this text byte: the difference is in the text". There is no third case and nothing to
   interpret. A function another function's or header's change moved, with its own text unchanged, is no fall.
6. Read the function's journal (`dcp journal list NAME`): what earlier sessions found and which rounds they ran.
   Do not repeat those rounds. `attempts=N` in `dcp functions` says how many earlier attempts did not finish it.
7. `python tools/search/climb.py NAME --rounds 1`: every single ordinary mutation of the function (a statement
   moved, a named local for a value read twice, a local written out, an assignment moved into its expression, a
   statement in both arms, operand order ..), each measured. About a minute; it found msx_Update's byte and took
   dd_SetMode 68 -> 28 where two sessions had not. Read its best rows before thinking of variants yourself.

## 3. How VC6 decides (read from c2.dll; these predict which lever can work)
**Registers.** Allocation candidates are named locals, parameters, CSE temporaries, a scalar global between its
kills, and constants used more than once (one candidate per value, whatever the spelling). Expression
temporaries are no candidates: they get what is left.
- Candidates are served in descending priority (equal: the later-created first). Priority sums references
  weighted by loop depth (`1 << depth`); a block where the candidate is dead costs it nothing; savings below 1 =
  no register.
- Live across a call: only ebx / ebp / esi / edi. Referenced by a byte-sized operand: only eax / ecx / edx / ebx,
  so a byte value across a call needs ebx, and higher candidates then avoid ebx and take ebp. A pooled constant
  compared with a byte (`kb_Last == 1`) makes every use of that constant byte-flagged.
- When the fourth callee-saved register is taken, everything else live across a call is split; the pieces come
  back with new priorities and can overtake older candidates. A candidate must be served before that.
- Scratch registers (eax, ecx, edx) for temporaries are handed out round-robin in code order through the whole
  function. One temporary more or fewer rotates every scratch register behind it. A local that got a register
  does not advance the rotation; a direct global read does.
  The exact rule (lowering pass FUN_1070a291, after the allocator, before the scheduler; `c2scr.py`): a temp
  takes its PREFERRED register when free (the source register of the mov that defines it: `t = f()` eax; the
  destination of the mov that uses it; a lea's base) and the rover stays; else the next free, conflict-free one
  of eax / ecx / edx from the rover, which is left behind the register taken. One step = one rover pick; the
  rover is per function, the busy table is reset at every label (a temp never crosses a block). A value that
  lives in two blocks is an allocated local, never a temp: it makes no step.
- So a register hunk is never "which spelling" but "which candidate exists, and which must rank above which":
  - a value the original keeps in one callee-saved register through several statements and updates in place was
    a NAMED local; a value in a leftover register for one expression across one call was written inline
    (main_SearchNetworkGame / main_EndRound: the two directions of the same lever);
  - one more or one fewer reference: the expression written out again instead of a temp, a statement written in
    both arms of an if (VC6 merges the code, the references count twice), an extra definition of a flag;
  - spellings that fold before allocation (`x = y` with y known, a named copy of a global, casts, a `const`
    local, a single-use local) change nothing.
  `python tools/c2dag/c2trace.py SRC FUNC` prints every candidate piece with its priority, savings and outcome.
- Priority per block: `+ refcost * P * w` where referenced, `- P * w` where it lives through unreferenced, P = the
  distinct values referenced in that block: a reference in a crowded block weighs more, a value live over many
  blocks pays each one (`c2trace --prio REGEX`).
- The reload of a split piece stands at its first use in the block, wherever the split mark is, and the next
  expression temporary then skips that register. A spilled local reloaded in front of statements that do not use it
  (and the temp behind it "one rotation off") = a named local computed from it stood there: `mask = size - 1;` in
  front of the pointer loads. Such a local has no slot and its statement leaves no code (each piece recomputes it),
  only the reload's place (d3fl_MakeLight; vc6-matching "Where the reload of a piece stands").
- A value spilled to its slot but held in a callee-saved register over a few blocks is a split piece: in functions
  of 100+ basic blocks, when one assignment leaves 3+ candidates without a register, the blocks form regions (each joins its FIRST predecessor's region if a register stays free for both)
  and a piece lives from its first to its last reference in its region. The predecessor order follows the source:
  an extra empty block behind a loop (label, `do { } while (0)`, a goto target) puts the loop's guard edge first
  (ai_FillNearRing; `c2trace --split REGEX`; vc6-matching "Live range splitting, regions and the priority
  terms").

**Stack frame.** After allocation every local in memory is listed by size ascending, then reference count
descending (one per operand naming it, all blocks, no loop weight, counted BEFORE the late passes: a statement in
both arms counts twice). Each joins the NEWEST lifetime-compatible slot (searched from the last slot opened
backward; lc_GebaeudeAusrichten: pz could share best's or sel's slot and joins sel's, the newer) or opens one;
frames above 0x80 bytes are sorted by count * 1000 / size with an unstable sort, the densest slot nearest esp.
- Declaration order, names and types never enter. A slot-order hunk is a count question (which local needs one
  reference more or fewer) or a table-position question.
- Block locals with disjoint scopes share a slot even when their addresses go to calls; function-scope arrays
  never do. A buffer or record used only inside blocks belongs in those blocks: it changes the slot table and
  the scheduler (below). `python tools/sweep/blockscope.py NAME` tries it.
- `dcp frame` "shared in the original" for two arrays plus a hole of their size = ONE array of twice the size
  used for both (main_ChoosePlayer `int row[4]`). An untouched hole behind a small local passed to a call = the
  local is the callee's full record. 4 bytes per vector too many in the original = `D3VECTOR4` locals. A frame
  one slot smaller in ours = a local sits in a dead parameter slot that was not dead yet in the original (its
  first assignment stood earlier). `python tools/c2dag/c2frame.py SRC FUNC --refs` prints counts and the table.

**Instruction order.** Per basic block (a region ends at a jump, a label, or after 81 instructions) VC6 emits the
ready instruction with the highest priority: height (longest path to the block end), plus a bonus for a memory
load; ties keep the order before scheduling. Loads are hoisted; an instruction overtakes an earlier one only
when something later in the SAME block depends on it.
- A pointer load is ordered after every earlier store to an address-taken local whose address already went to
  a call. A fresh block local has not escaped: declare message / vector / buffer locals in the block that fills
  and sends them before any other lever on a store-order hunk (AIMSG msg, pos / rot, key).
- Otherwise an order hunk means: another list order (the expression tree: parentheses, a temporary, an
  assignment inside the expression: `(depth = 2600.0f - f) * t`, `SND_SET(h, n, v = expr, 0, 0)`), another
  dependency (a later statement of the block reading or overwriting it), or another block extent (a label).
- The 81 count the fxch / pops and one node per parenthesised float product (c2dag `op=263`): a macro nested to
  force a multiply order lengthens the region, and what the original hoisted (argument pushes) falls into the
  next one. Unparenthesised float products are ordered by VC6 itself (two globals: the one met later in the
  function first), so the first product of the function decides the rest (ai_StepShot, vc6-matching "Deep s39").
- The priority is `(height << 13) + (memory use << 16) + (x87 store << 16) + (out-degree >> 5)`: an `fstp` carries the bonus of
  a load (8 heights) and 1 more from 32 x87 nodes behind it, an integer store carries nothing, a tie goes to the earlier node. Two
  instructions are issued per cycle when they pair (an x87 op only with fxch; a node without code, 263 or a label, never: it takes
  slot 0 of the first cycle that has no ready instruction above it, and a low load waiting for that cycle sinks behind it).
- A parenthesised member load (`wz = (snow->windz);`) puts a 263 behind the `fld` and takes the latency off the edge from that
  `fld` to the next push: every x87 node in front of it in the region loses one height (an fstp one priority unit above a store
  then follows it). A user label is a node without code and without edges (it counts for the 81). A region ends only at a branch,
  the label of a jump, a switch or the 81 count: tests VC6 decides, equal arms, `do { } while (0)`, one-pass loops and inline
  bodies leave none (d3t_UpdateSnow's note: what an order hunk needs can be proved by patching priorities, latencies and the cut
  in a c2 proxy before any variant round).
- One statement at the wrong place in a long store block rotates the scratch registers of everything behind it:
  run a move-one-statement round (n^2 variants) before judging spellings (main_OpenScreen 66 -> 6).

**Exits and shared tails.** VC6 duplicates a short return block into its predecessors, merges identical
instruction tails after allocation (cross-jumping: up to 30 instructions before a `jmp` against those before its
target, bottom-up), and merges `add esp` along a straight run into the last one.
- Callee-saved pushes sit after the early guards only with `if (..) return K;` guards plus ONE final return;
  every further `return` inside a branch puts them back in the prologue. Count the returns first
  (snd_FindVoiceSample).
- A store before its call's `add esp`, with a label right behind = two cross-jumped copies of that code: write
  the code out at each exit, no `goto` to one copy (d3sndw_Update). Which copy survives and which sites merge
  follows the per-site register and store order.
- One failure block inline at the last failing test, the success path falling into the end = no `goto` at all:
  each step sets the result and the next runs under `if (!ret)` (sb_Play).
- The return block in front of the epilogue label is the first one a depth-first walk finishes that follows each
  test's jump edge first (the code after a goto test / if body / loop, the then-part of an `||`); it absorbs
  the equal endings of the other returns (cross-jumping, no size limit). Two copies both reached by
  fall-through merge only above ~22 bytes. Only the flow graph moves this, never text order or labels:
  `c2tail.py SRC FUNC --tries --il merge` (vc6-matching "How VC6 orders blocks and merges tails").

**Tests that leave no code.** VC6 decides a test whose outcome is known on every path (`if (f)` after f was
dereferenced or just set to 0, a flag set by constants) and emits nothing for it, but the block layout and the
value's lifetime are those of the test. So the original's plain `p = 0;` + `if (p) {..}` + one `return p;` is
invisible; ours with `return 0` at each failure or a `goto` differs in the epilogues, the result's register or
which exit owns the final epilogue (vfs_MemOpen, vfs_Tfopen).
- Traces of a decided test: `xor eax,eax` in the prologue with the early exit joining behind the final `mov
  eax,reg`; a reload `mov reg,[slot]` before a return that "must be 0"; a jump into the middle of a sibling arm
  just behind a test of the same variable; an out-of-line else whatever the condition's spelling (a flag chose).
- Conversely `return f;` where only `f = 0` reaches it is folded to `xor eax,eax`: `mov eax,reg` at such a
  return means the path ran through the shared final return.
- When a shared tail is right in layout but off in detail, sweep the join position: how many trailing
  statements are shared (0, 1, 2, ..) is its own round (vfs_Tfopen: only the counter was shared).

**x87 stack.** Float values live in memory between statements unless the FP allocator (class 1, FUN_1076697d)
lifts them onto the FPU stack; candidates are float / double locals, each field of a local struct or array, CSE
temporaries. Savings per reference times `1 << loop depth`: a float definition +2, a use 0, a dying `fld` +1 (a
double: +4 / +1 / +2), -w per block edge it is live across; <= 0: memory. Highest priority first, a slot only if
its live range nests with the placed ones (born later => dies no later). A dying value pops after its statement's
store; the op pops it (`fld st(0); fmulp`) only when the statement's result goes to a stack local (`d = sqrt(dz*dz
..); m->x = d;`), via the /O2 peephole FUN_10765f00. `python tools/c2dag/c2fpu.py SRC FUNC` (vc6-matching "How
c2.dll allocates the x87 stack").

## 4. Symptom -> what to try first
Section names are those of `notes/vc6-matching.md`.

| The diff shows | First levers | Section |
|---|---|---|
| pushes / pops of ebx, esi, edi on the wrong side of an early exit; an epilogue copy more or fewer; `xor eax,eax` placed elsewhere | count the returns; guards + one final return; `ret = x` per step under `if (!ret)`; `p = 0` + `if (p)` for each `return 0` after a cleanup; the code written out at each exit instead of `goto` | Returns |
| a return's ending merged into another exit (or two copies where the original jumps into one); the default / not-found block in front of the epilogue | `c2tail.py --tries --il merge`: which block falls into the exit label; change the flow graph so the walk finishes the original's block first (`\|\|` guard, goto test, nesting); text order and label moves are no lever | Branch layout (How VC6 orders blocks and merges tails) |
| an arm out of line whatever the condition; a jump into another arm; a redundant re-test; `setne` against a branch | a flag set by separate ifs; a search loop left by `goto` / `break` + re-test as a found flag (`found = 1; break;` .. `if (!found)`: VC6 decides the test per path, no compare); the excluded case in the outer condition; if / else-if with the call in both arms; a ternary against if / else; swap the arms | Branch layout |
| the same instructions with callee-saved registers swapped, or every scratch register shifted from one point on | c2trace; named local against inline expression; an expression written out twice; statement written in both arms; the init order at the top; one early statement moved (n^2 round); count the exit / free statements (one fewer exit block lowers a pointer's priority); a second loop variable as an expression of the counter; clamps as min / max ternaries, not `x = a; if (x >= b) x = b;`; a default assigned first and overwritten in one arm as if / else or ?:; a loop counter set before the invariant pointer | Register allocation |
| a value reloaded into a scratch register at each test where the original keeps it in one callee-saved register over a block (reloads at the loop exits) | `c2trace --split NAME`: which region each test joined; a label / `do { } while (0)` / goto target behind the loop in front of the test | Register allocation (Live range splitting) |
| `[esp+N]` offsets differ, frame size equal or not | dcp frame; block-scope the block-used locals; one array for two; the callee's full record; D3VECTOR4; reference counts (c2frame); one variable for two phases (two counters -> one); a later value kept in a dead parameter (@original) | Stack frame |
| a clamp's `v = -0x7f` arm out of line (`jle` / `jl` to a block far below) | `min(max(v, lo), hi)` with the min / max macros; `max(v, lo)` gives `jle`, `max(lo, v)` gives `jl` (cm_ExRelations) | Branch layout |
| one scratch register for a value stored at every exit, a reg-reg copy in one arm | the arms set only what differs (else-if chain) and fall into ONE shared `store; return;` that VC6 duplicates into each arm (cm_UpdatePointer) | Returns |
| `fdivr st,st(1)` + `fstp st(0)` after the store where ours has `fdivp` | split the expression: `r = a * b; r /= c;` (the product is r's first definition on the FPU) | Floating point |
| a slot pairing that needs a swap temp to share with a counting variable | the counting variable WAS the swap temp (`st = open[k]; .. open[k - 1] = st;`): reuse it (gv_RankCulpritsAll) | Stack frame |
| stores / loads in another order inside a block | block-scope the filled record, then climb `--base FILE:LABEL --ops move,swap` from that variant; permute the fill (720 / 5040 orders in one `dcp try`); assignment inside the expression; a read into a local before the other store; drop explicit `(float)(..)` casts on float stores (each is a scheduler node) | Order |
| a loop with another induction variable, a pointer walk against an index, `dec; jne` against a compare | the plain index loop over the real element type; the callee's real parameter types (a `short` parameter stops strength reduction); the bound in the `for` condition; `break` + one return | Loops |
| callee-saved registers swapped pairwise, the original testing a pointer against a counter's zero register | the counter's `n = 0;` right before its loop, not with the other inits at the top (ai_UseGoodFrameChar) | Register allocation |
| IV inits / temps / saves of a table search one step off, the source a hand pointer walk (`(int)c < (int)end`, `i++, p++`, `do .. while (1)`) | the plain index loop over the table (`recs[i].field`, or `p = &recs[i];` per pass); VC6 strength-reduces it into the same compare (ai_PickBuildingChar, amt_AcceptApplication) | Loops |
| a field load / argument push sunk after a struct copy or the stores of a record whose address went to a call in another arm or an earlier pass | the other arm's (or the loop body's) records as block locals of that block, then permute the fill (ai_DecideUseMilitaryObject, ai_DungeonBribeWindow) | Order |
| copy temps in esi with the pops at the end, ours copies through ecx and pops early | the statement stored before the copies stands after them (its load is hoisted and keeps a scratch register busy): move it, one round of positions (cm_SendFightCommand) | Register allocation |
| a ternary argument (`neg; sbb; add eax,K`) computed before the call's other argument loads | an int local set by if / else right before the call (`if (s) type = 6; else type = 7;`); `type = s ? 6 : 7` is forwarded (cm_ExCreateNamedCharacter) | Calls |
| the stores of a record fill issued in another order (two constant stores first, the byte stores later between a lea chain), every register right; a named temp fixes the order but shifts the rotation | the record is a BLOCK local of the block that fills and sends it, also when that block runs to the function's end (`{ G28REC party; int list[16]; .. cm_SendNewParty(&party); return 1; }`): no alias edges to the later pointer loads, the stores become fillers in source order; then the plain field order (ai_CommandExecution) | Register allocation (How the scratch registers are picked) |
| two 4-byte slots swapped on a count tie (equal density), every instruction the original's | before hunting invisible references, replay the table with each slot OPENED at another list position: a slot enters the B table where its first member stands in the list, so a struct / scalar used in two disjoint blocks with one function-scope declaration opens its slot at its summed count, two block locals (one per block) open it at the half count, later in the table; the weight stays and the unstable quicksort resolves the tie the other way (lc_GebaeudeAusrichten byte: `D3TEXFLAGS tf;` declared in the site loop block and in the fade block, 8 -> 4 + 4). Invisible references that do exist: one store per loop EXIT EDGE of a register-resident counter (merged at the join afterwards; one more `break` = +1) and the load + store of `x++` on a memory local (one `inc [x]` in the listing); dead stores, re-inits, folded tests and repeated uses from a register are not counted. `c2frame.py --names` (P rows) shows which member opens each slot | Stack frame and slots (How the frame is laid out) |
| a kept `mov A,B` in front of `mov A,[A]` with an unrelated `mov B,imm` between (sv_UpdateBand, open) | the immediate is (inferred) the scheduler filling the address-generation gap, not an eviction: the IL is a kept copy `v = info` + `v = [v]`; value numbering (FUN_1073e1a3) forwards every written copy, kills and stores included, and no single C2 decision gives it (c2fuzz, 15353 sites): look for a join that makes the walker and the pointer read through one candidate | Register allocation (Register-to-register copies VC6 keeps) |
| two field loads through one pointer swapped in a sum (`w->x + w->w`), no spelling of the sum and no dead code moves it | after CSE each load's key keeps only `id & 3` of its ADDRESS temporary (`w + off`); the id is the rank of the address's first occurrence among the function's distinct expressions (`c2ids.py --vn`), larger `id & 3` first, tie: larger offset first. Change the number of distinct live expressions between the two fields' first uses by the needed amount mod 4 with a code-neutral spelling: `(float)(x * 2.0)` for `x * 2.0f` (+3), one loop variable for two loops (-1). `c2ids.py --line N --keys` shows the keys (d2_DrawSlider byte) | Register allocation (The hash in a commutative operand's sort key) |
| a load in the next rotation register (edx, the original eax) in one arm of two that end in the same store + call; a probe temp in front of it "fixes" it | the load was no temp: the arm assigns the variable the other arm uses (`list = ai_Objects;`) and both fall into ONE shared tail (`else if (list == 0) return 0; cursor = list; return next();`), which VC6 duplicates (gm_Query) | Register allocation (How the scratch registers are picked) |
| every scratch register right, or all one step off from one point: which temp stepped | `c2scr.py SRC FUNC --uses`: each pick with busy{}, the rover and `rover` / `pref`; compare the pick sequence the original's registers need (a preferred pick and an allocated local make no step) before any spelling round | Register allocation (How the scratch registers are picked) |
| a kept `mov A,B` with B redefined right behind | never an unforwarded `x = y;`: a join of two definitions, a two-address op (`d = a - b`), a physical register (div, shift, byte), a value kept across its own update (`buf[n++]` twice), an allocator split, or a lowering EVICTION (`mov eax,esi; mov esi,1`: a scratch temp loses its register to a constant / counter defined during its life; `c2scr.py` prints an `E` line; `x - y != 1` ai_DecideBuildResidence) | Register allocation (Register-to-register copies VC6 keeps) |
| a chained `a = b = c = x;` message fill that no order round moves | the chain as separate stores, then the order round (in a loop: the record block-scoped first) (ai_DenounceWindow) | Order |
| two calls of the same cleanup where the jump table sends two cases into one call block | the case falls through into the next case's code (`/* fall through */`) (he_RunTutorialBuildingTour) | Branch layout |
| a stored float reloaded from a spill slot where ours keeps a named float on the FPU | no named float: `x *= k; if (..) x += y;` on the element itself (cm_InitOrderChances) | Floating point |
| zero stores of a local array from two scratch zero registers (first element an immediate), ours a callee-saved zero register all through | the arrays with `= {0}` initializers (`int a[4] = {0}; int b[6] = {0};`): the initializer zeros never join the constant-0 web (ai_PokerOpenCounts) | Copies |
| 0 in a callee-saved register from the prologue (`push esi` for each 0 argument, `cmp eax,esi`), the original pushing immediates and clearing a small array from a scratch zero | unrolled clears `a[0] = 0; a[1] = 0; a[2] = 0;` as an element loop (or memset): they were the 0 candidate's references (ai_TradeSearchWindow) | Copies |
| a ternary text id (`neg; sbb; and; add 0x114`) computed into a callee-saved register before the call's argument loads | the base as an int local before the call, `text = (sex ? 10 : 0) + 0x114; f(text + b00d, ..)` (ai_DivorceDialog) | Calls |
| a table record address computed into a register before its field tests where the original forms it in place (`lea edx,[eax+ecx]; mov cl,[eax+ecx]`) | no record pointer local (`AIGOOD *g`): `ai_GoodsT[e->item].field` at each use (ai_EvaluateProductionGraveyard) | Register allocation |
| two values re-read after a memset / rep stosd, the original comparing two registers and reusing them in the fill | the values as locals read once before the fill (he_RunGathering) | Register allocation |
| `call f; fmul K; add esp; fcomp [param]` where the original has the fcomp before the `add esp` | the scaled result as a named float compared from the parameter's side: `half = f(c) * 0.5f; if (value < half ..)` (he_CharAccident) | Floating point |
| an init the original stores before an early guard; moving it there costs the zero register (esi -> ebp) | the loop counter's `i = 0;` right before its `while`, not with the other inits at the top (sv_MessageBoxGreen) | Register allocation |
| two callee-saved registers swapped through a whole handler, sex-dependent text ids `(c->sex != 0 ? 10 : 0) + K` in several calls | each id as an int set by if / else before its call, a subset round over the sites (he_RunTitleCeremony) | Register allocation |
| a table record's byte offset kept across a memset / rep stosd (`shl edx,2; mov al,[edx+X]` .. `mov eax,[edx+Y]`) where ours forms a record pointer | an int index local read at each use, `o = b->owner; ai_CharsT[o].kind .. ai_CharsT[o].netId` (he_RunProtection) | Register allocation |
| `fld K; fdiv b; fmul a` where the original has `fld a; fmul K; fdiv b` (float context) | parenthesise the product: `(a * K) / b`; `(m * k1) * (d * k2)` against a flattened chain (he_RunMarketSupervisor) | Floating point |
| a call's `add esp` issued in the fmul -> fadd stall (`fmul; add esp; fadd`) where the original has `fmul; fadd [x]; add esp` | the product parenthesised and no outer cast: `x += (g * 0.5);` (the 263 node takes the fmul -> fadd latency off; an outer `(float)(..)` adds a second 263 that sinks the add esp behind the next statement) (he_RunMarketSupervisor byte) | Order |
| `lea edi,[esi+1]` spilled, `mov esi,edi` at the latch: the counter not strength-reduced | the counter advanced in the body after its last use (`sprintf(.., i + 1); i++;`, the header without `i++`) (cm_SetupFightScene) | Loops |
| a later exit jumping back into an early guard's `free; return` block | the late exit as the else arm: `if (ok) { .. } else free(ev);` (he_RunMarketSupervisor) | Returns |
| a handler far too long, return blocks and news tails duplicated, the source full of `goto fail` / `goto done` to one cleanup | the cleanup written out at each exit (`if (x == 0) { if (e->slot) release(ev); free(ev); return; }`): VC6 cross-jumps them itself (he_RunFeastExam 186 -> byte) | Returns |
| a constant 1 in its own callee-saved register (`mov edi,1; mov ebp,edi`) where the original has one register for the flag and every `push 1` | the flag (`idle = 1`) set right before the loop that clears it, not in its declaration at the top (he_RunRaid) | Register allocation |
| `-1` in a callee-saved register for a run of `a[k] = -1` stores and later compares | the stores as an element loop `for (i = 0; i < 3; i++) a[i] = -1;` (he_RunRaid; the s47 zero-clear lever for -1); eight `mov [..],ebx` at the top before the first statement's store = array initializers `int a[4] = {-1, -1, -1, -1};`, a refill of two arrays = ONE element loop over both (`a[i] = -1; b[i] = -1;`); memset and one loop per array never join the constant (ai_NoticeBoardWindow) | Copies |
| `cmp reg,-1; jle` with -1 held in a register, the original `test reg,reg; jl` | the test as `>= 0`, not `> -1` (rd_PathToRoad) | Branch layout |
| a count global's value in a scratch register between calls, the slot offset recomputed after the call, ours a named copy `n = G;` in a callee-saved register | no copy: `T[G].f` / `i < G` at each use, `G++` (the global is its own candidate between kills) (ai_FillSlotTable) | Register allocation |
| frame 4 bytes larger in a long handler of themes / cases, one original slot holding variables of several themes | each theme's locals declared in its own block, address-taken send ints block-local in the send block (he_SpawnFounders) | Stack frame |
| frame 4 bytes larger, an address-taken int (a field delta value) with its own slot | that int as a block local of the block that fills and sends it; the dead parameter slot then takes the later locals (cm_RunBirth, gm_PartnerStep) | Stack frame |
| `push 0` / `push K` hoisted above the tests that pick a call argument, one `add esp` at the join | the call written out in each arm (four nested arms): VC6 hoists the common pushes; a ternary argument is evaluated first (cm_RunBirth) | Calls |
| `push 1` / `push 0` where ours computes the flag | the call written in both arms of an if / else, not `c ? 1 : 0` as the argument (ai_OfficeApplicantsWindow) | Calls |
| an order hunk at the start of a long block, nothing in its own statement moves it | c2dag: a block cut at 81 instructions just before it; one parenthesised product more or fewer above moves the cut (d3_ClipPoly) | Order |
| a temp spilled and reloaded inside one expression, slot order one local off | named pointer locals (`fr = &a->frames[k]`) written out at each use: CSE temps take the registers, the pressure spills (ch_CheckAniMorph) | Register allocation |
| a handle or value loaded "too early", kept across the float code | no statement boundary there: `v = expr` inside the consuming expression or macro argument | Order, Floating point |
| `fld a; fmul b` against `fld b; fmul a`, `fst` against `fstp; fld` | init order of the two locals; a fully nested chain; assignment inside the product; an own local per branch; parenthesised member copy (`v.x = (p->x);`) | Floating point |
| `fmul st,st(1)` + `fstp st(0)` after the store against `fmulp`; a value in memory the original keeps on the FPU (or the reverse); an extra 4-byte float temp slot copied with `mov` | c2fpu.py: which candidate got no slot and why (savings, nesting); the result into a float local before the store; a `double` local for a value kept across a loop; the copy written as the same expression (a CSE temp) instead of a copy of the stored vector | Floating point (How c2.dll allocates the x87 stack) |
| arguments pushed before the test that picks one; a call "sunk" or doubled | the call written in both arms; the callee's prototype (char / short / unsigned char parameters); two calls assigned to named locals in call order | Calls |
| `movsx` / `and 0xff` / byte RMW differences, `lea` against `add; add` | the real type of the field, parameter or return; bitfields for byte RMW; `(c ? A : B) + x` against `(c ? d : 0) + A + x` | Types |
| `rep stosd` / inline copy shaped differently | the element loop against `memset`; `strcpy` against the hand loop; one array reused; struct assignment against field copies | Copies |
| a register used uninitialised on one path in ours (a reload from a home slot, one frame slot too many), the original's register holding the zero of the top there | the local starts at 0 (`int line = 0;`): the original's zero register was the variable's first value, and ours read it uninitialised (cm_FightStartDialog 276 -> byte; a meaning fix too) | Register allocation |
| two callee-saved registers swapped (k first in ours), a flag set in both arms of a roll | the flag set by the if / else and the work under a second test of it (`if (r > t) hit = 1; else hit = 0; if (hit) dmg = ..; else dmg = 0;`): VC6 threads the second test, but the blocks and priorities are those of two tests (cm_Attack byte) | Register allocation |
| a split piece in a register after a loop where the original reloads from the slot; the tail cross-jumps into another arm's | no `continue` in the loop body (`if (id != -1) { .. }`): `continue` makes the loop head the latch's first predecessor, so the code after the loop joins the head's region (cm_FightEndDialog 161 -> 28) | Register allocation (Live range splitting) |
| one shared loop (a pump) reached by `goto` from several arms, laid where the original has it but rotated | `while (flag && f())` at the end with the flag set in each arm: `&&` keeps it top-tested and VC6 threads the flag; `if (flag) while (1) { if (!f()) break; .. }` is the same (cm_FightEndDialog) | Loops |
| an index expression reassociated into `base + x` / `y * size` CSEs where the original keeps `x + y * size` whole in one register | the index read once through the table and once through the record pointer (`T[i].x + rec->y * size`): the mixed spelling keeps one CSE (cm_UpdateGrenades byte) | Register allocation |
| `fimul [tmp]` against our `fild [tmp]; fmulp` for a double times an int expression | a `(float)` cast on the double factor (no code of its own) (cm_FightEndDialog) | Floating point |
| a byte load into a register ahead of a branch (`mov cl,[ebx+0x7c]; cmp; jne; test cl,1`) where ours tests memory in the arm | a test of the same value with identical arms in the sibling branch (`else if (a->flags & 1) print(X); else print(X);`): VC6 merges the arms, the load stays in the dominating block (cm_FightEndDialog, @original) |  Order |
| a field reloaded after each call of a leaf defined above (the caller does not know the leaf) while earlier callers keep it | a unit boundary between the callers: `tools/c2dag/bprobe.py . UNIT ADDR` (only the callers above the boundary change), the strings' runs agree; split (cmorders from cmfight, cm_RunCutOrders 949 -> 436) | Declaration set |
| a frame one slot short and a loop IV (column offset) in a callee-saved register where the original keeps it in a slot and a parameter in that register, in a 100+ block window pump | a `continue` in ANOTHER, later loop (`if (in[k] == 0) continue;` in the column loop) written as `if (in[k] != 0) { .. }`: the region split of the whole function changes; `flip.py --want 'sub esp, <frame>'` finds it (ai_ProductionWindow, ai_SearchResourceWindow, ai_ProductionGoodsWindow's `if (type == 0x17) continue;`) | Register allocation (Live range splitting) |
| a zero register (`cmp edi,ebx`, `push ebx`) through a job / bar block and a constant (0x54) in ebp in an earlier block, ours a local in ebp and immediates | the local's `= 0` default at the END of the arm that needs it (`} else { ..; amount = 0; }`), not before the test: the early store made it outrank the constant (ai_UpdateResourceColumns, ai_UpdateProdColumns) | Register allocation |
| a dead read of a local (`mov ecx,[cls]` overwritten before use) and a slot ours lacks | the local tested with equal arms (`if (cls == K) f(X); else f(X);`): VC6 merges the arms, drops the compare, keeps the read (@original; ai_UpdateProdColumns) | Stack frame |
| a 64-bit argument pushed from `mov eax,imm` / `xor ecx,ecx` (the zero reused for other zero arguments) where ours pushes immediates | the mask through a `LARGE_INTEGER` set by halves (`mask.LowPart = K; mask.HighPart = 0;`), as the am / amr callers (ai_KidnapWindow) | Calls |
| two halves of one value in two locals (`half` in a slot, `x = half - ..` in a register) swapped | x computed from the source expression itself (`x = w / 2 - ..`), not from the other local: both share the CSE and x keeps its own priority (ai_DarkCornerBuy) | Register allocation |
| a wait loop's whole function one scratch step off from its prelude (`mov eax,[clock]; mov ecx,[wait]; .. add eax,ecx; mov ecx,[clock]`, ours `wait` in edx), the deadline in a frame slot; every spelling of `end = clock + wait; while (end > clock)` = control | the loop tests `start + wait > clock` with `start = clock;`: VC6 keeps the invariant sum as a spilled CSE (no split candidate piece), and wait gets two references (guard and latch). Locate such hunks with dead `clock;` read probes per position (h03), `{ static T *pm; pm = &x; }` and a second read of a parameter (ai_DuelDiceAnimation) | Register allocation |
| small slots paired differently in a frame > 0x80 (one local sharing with another the original keeps alone, a float pair in one slot) | replay the packer from `c2frame --names` (list by size / count, each local joins the NEWEST compatible slot) and search counts x conflicts for the original's pairs: two floats of disjoint phases were ONE variable (a letter loop counter reused as a fade value), address-taken out-params (`&px, &pz`) block locals of their block, a buffer `char x[MAX_PATH]` (lc_GebaeudeAusrichten) | Stack frame |
| a field store kept before a load through the same object where ours hoists the load (`mov [esi+0x211],cl; mov eax,[esi+0x1cc]`) | the object read through the array element each time (`flags[i]->objectFlags &= ~2; f(flags[i], flags[i]->info, ..)`), no copy into a local pointer: VC6 cannot prove the two accesses apart (lc_GebaeudeAusrichten) | Order |
| a flag in esi where the original has edi (and the pieces it races with swapped) | the flag's priority: `c2trace --prio NAME` per block; a statement written in both arms of the flag's test (VC6 hoists it back) lowers it below the candidate it must follow (lc_GebaeudeAusrichten: `model->stateFlags \|= 2` in both colour arms) | Register allocation |
| a counter of a list loop in a scratch-rotated callee-saved register where the original keeps it in ebp and the strength-reduced walks in slots (a byte temp spilled for want of a byte register) | the counter's `n++` written at the end of each arm that adds a button, not once after the if / else chain: the two references outrank the walks; then the loop inits as `for (i = 1, n = 0; ..)` and a pointer local computed BEFORE the call that may change its base (`type = ai_BTypes + kind; ok = gm_MayTakeJob(..)`); x / y places written inline as CSEs, not locals (ai_ConstructionWindow 309 -> byte) | Register allocation |
| the original pushes the callee-saved registers after an init loop, keeps 0 in a scratch register there and pushes every 0 as an immediate, reloads several handles into ebx / ebp / edi at the loop head (ours: a zero register from the prologue) | the bulk split runs in regions only from 100 basic blocks on: find the blocks the original has more (a picture set after an if / else chain by a second test of the same flag, `if (side == 1) .. else if (side == 2) ..`, whose arms then cross-jump; a `__min` clamp instead of `x = a; if (x >= b) x = b;`); flip --want on the prologue finds where blocks can come from (ai_ExchangeWindow 547 -> byte) | Register allocation (Live range splitting) |
| two row loads at a branch head in other scratch registers (the original computes both row offsets, then loads both goods; a reload of the other index in edx / eax) | the equality test on the rows themselves before the assignments: `if (own[idx].good == bank[sel].good) refuse; else { sold = own[idx].good; bought = bank[sel].good; ..}` (VC6 reuses the loads); per-side block locals for the side's floats and amounts, a separate local for a second result instead of writing it back (`cost = f(amount, ..)`) (ai_ExchangeWindow) | Register allocation |
| a down-counter `dec reg; test reg,reg; jne` (the test kept) and the 0 arguments after the loop pushed from that register, ours `jg` or the counter in memory (`dec [mem]; jne`) | `left--;` as a statement before the last statement of the body, the loop testing `left != 0`: the separate test is one more reference (the counter outranks the other locals), and the exit knows left == 0 (he_RunConversion: `left--; ring = (ring + 1) % 0x300;` in a `while (left != 0)`) | Loops |
| a field reloaded after an inlined strcpy into a local buffer where the original keeps it in al (`rep movsd; cmp al,1; movsb`), ev / the character swapped between ebx / ebp | the buffer as a block local of the block that fills and sends it (`if (c == own) { char voice[0x200]; ..}`): before its address goes to a call VC6 keeps the field's CSE across the copy; with it, the default-first chain (`officeNews = 0; if .. else if ..`) is the original's in both arms (he_RunOfficeAward) | Order |
| the argument registers of a call whose last argument holds a call (`util_Random(3) + K + x * 3`) permuted (ours the pointer of an earlier argument in ecx, the original pushes the computed argument first, then xor ecx / eax = pointer / edx = buffer) | that argument computed into a local in the statement before the call (`verdict = util_Random(3) + K + d * 3; txt_Format(line, K2, ch->id, verdict);`) (he_RunFeast; there also the AIGRP record as a block local of its case: the field loads before its stores) | Calls |
| the strength-reduced record pointer on another field (ours `ai_Chars+0x184`, the original `+4`, the netId) in a loop that tests several fields and then sends through the record | the tests read `ai_CharsT[i].f` and the record pointer `c = &ai_CharsT[i];` is taken only inside the then-block for the sends: a 2^n mask round over the `c->` uses (`dcp try` 1024 variants) finds it; each extra test reference on a field pulls the base to it (he_RunSendHomeEvent) | Loops |
| a cancel `stage = -1; return;` of an `||` guard kept inline behind the last test (`je rest` falling into its own epilogue copy), ours jumps to an identical copy far up (c2tail: merge by pair) | the guard as a flag set by if / else and a second test `if (cancel) { ..; return; }`: the single test lays the cancel behind it, VC6 threads the decided flag and the copy is reached by fall-through, so the pair merge leaves it (he_RunKidnap); its message fill as a block local AIMSG, type / to / fromId / time / flags / arg[0] / arg[1] (5040 orders) | Returns |
| a call's pointer argument (`&ai_CharsT[b->owner]`) computed after the next argument's load in ours, the original loads the owner index first (`xor eax; xor ecx; mov ax,[edi+0x27]; mov cl,..`) with the next arguments in other scratch registers | the pointer as a named local assigned in the statement before the call (`owner = &ai_CharsT[b->owner]; cost = gm_JobCost(owner, b->type, h->job, -1);`), also when it is used once and recomputed for the next call (he_RunHire) | Calls |
| a block-local buffer at the offset of another block's array (shared slot) with an unused hole of its size behind that array, frame equal | the buffer was bigger: `char name[0x100]` joins the 192-byte array's slot and grows it to 256 (he_RunBurn) | Stack frame |
| two 4-byte slots swapped (a pointer o and a float), the original's top-of-function zero store in o's slot | the zero init belongs to another local of a later case (`AIOBJ *o, *room = 0;`, stage 5's room separate): VC6 packs room with o, and o's count / joins change (he_RunAttack) | Stack frame |
| a value stored to a local's slot and reloaded into a callee-saved register for its one use (`mov [budget],eax; .. mov edi,[budget]; idiv edi`), ours keeps it in a register; that local is also passed by address once | the out-parameters were their own block locals of the block with the call (`int bldId, objId; he_PickNearBuilding(.., &bldId, &objId)`), not the function's locals reused: those are then no longer address-taken and the slots / priorities follow (he_StepWalk) | Register allocation |
| a pointer tested again (`mov eax,[o]; test eax,eax; je`) inside a block ours only reaches with it non-null, two slots swapped, a local in memory where ours has a register, all at once | a meaning bug: read each `[esp+N]` of the original with the pushes still pending (a load between a call and its `add esp` is N - 4 * pushes): the outer test was on ANOTHER local (he_RunAmbush: `n != 0`, not `o != 0`; asmdiff had paired the two slots as a renaming). VC6 drops a second test of a local only when the first one dominates it | It was a meaning bug |
| a loop's latch jumping to the SECOND test of the loop head, ours to the third (or the first) | the loop-invariant flag as the first term of the condition, `for (; all != 0 && o != 0 && t != 0 && n < 3; ..)`, not `if (all) for (; o != 0 && ..)`: VC6 threads one test per edge (he_RunAmbush) | Loops |
| an else-if chain of bands whose hits read `jge end; jmp take` where ours has `jl take; jmp end` | the bands set their own flag (`rich = 1`), tested with the other one behind the chain (`if (rich != 0 \|\| nearby != 0)`): VC6 decides the flag per path (he_RunAmbush) | Branch layout |
| `mov eax,[esi+0x3b]; .. mov eax,[eax+0x34]; add eax,0x4c` (the chain in place) where ours takes a new temp, every scratch register behind one step off | the first link as a named pointer local in the statement before (`task = (AITASK *)cart->sceneObj; if (d3_VecEqual(&task->body->pos, ..))`): a local with a register does not advance the rotation (he_RunAmbush 203 -> 14) | Register allocation |
| a loop's latch `inc; cmp; jl top` + a duplicated epilogue where the original has `inc; cmp; jge exit; reloads; jmp top`, table values cached in other registers through the loop | the last statement of the body is a `do { .. } while (0)` macro (a send / message helper): its end is one more block in front of the step, the split regions change. As a plain `{ .. }` block macro (used without `;`) the loop is the original's; flip.py found it (deleting the `continue` in front of the macro gave the wanted latch) (he_SpawnFounders 147 -> byte, all five themes at once) | Register allocation (Live range splitting) |
| several `return`s with one cleanup call merged into ONE copy, and the copy that stays (the others `jmp` into it) is the early guard's, laid out of line behind the switch dispatch; ours keeps a later case's copy and lays the guard's tests inline | the pair merge keeps the LAST return jmp of the block order: the guard's wait is the function's last statement, `if (!(guard)) { whole body; free; return; } wait();` (he_RunHerbGathering: c2tail --tries names kept / deleted) | Returns |
| two arms `amount = (int)(k * n * rate)` whose `fmul qword [tmp]` stays in each arm, the join at `add esp; call _ftol` (ours: the fmul sunk into the join) | no named double: the factor's expression inside the product, `amount = (int)((random(6) + 9) * h->n * (skill(b, K, 1) * (1.0 / 90) + 1.0))` in each arm (the 8-byte slot is a compiler temp) (he_RunHerbGathering) | Floating point |
| a pointer local sharing a slot ours gives it alone, two buffers in the other frame order, callee-saved registers swapped through every case (a 0 / -1 register from the entry in ours) | c2frame counts: a local counted once more than its uses = its test exists twice before cross-jumping: the closing block (test + message box) written in both arms, the first arm ending in its own `break` (`if (got) { ..; if (c) box(); break; } fmt(); if (c) box(); break;`): VC6 merges the copies into the second, and the extra references lift the building pointer above the other cases' candidates (he_RunHerbGathering 167 -> 56) | Stack frame |
| a zero in a callee-saved register set before a call (`xor ebx,ebx` between a result's `mov` and the next call), used for the 0 stores / pushes / a pointer test behind it, the same register then holding a pointer local of the loop below; in another case a `mov [slot],0` at the top for a pointer that lives in memory | the pointer local starts at 0 (`b = 0;` at the top of the case): the 0 is the pointer's first value (he_RunPopulation 192 -> 62, both cases at once) | Register allocation |
| send / return tails of a switch handler: some exits `jmp` into one shared `call; add esp; mov; epilogue`, others with the same ending keep their own copy | `break` against `return` per exit, a 2^n round over the exits (returns pair-merge in text order, breaks behind them in reverse order; the kept copy is the first of the list): he_RunPopulation, 7 + 11 exits in two rounds, 62 -> 5 | Returns |
| `dec n; test n,n; jne` (the test kept) with the index step's `idiv` in front of the `dec` | `n--;` before the index step (`n--; i = (i + 1) % K;` .. `while (n != 0)`): the scheduler moves the step up, the test stays (he_RunPopulation) | Loops |
| a short `send(-1); return` block kept inline behind its test (`jne over; push; push; call; add esp, 8; mov; epilogue`) while equal blocks of other cases `je` into one copy that follows a case's end; ours merges all of them (c2tail: merge by pair, kept the after-switch send) | no shared code after the switch: every exit writes its `e->exSlot = send(-1); return;`, and the case whose end holds the kept copy ends `send(-1); break;` (the break's retargeted jmp is the newest reference, so its copy is kept and is entered by fall-through; two fall-through copies below 22 bytes stay apart): a 2^n round return / break over the sites, then this (he_RunDarkCorner 134 -> byte) | Returns |
| a dead `lea eax,[ebx+eax*4]` behind a table field read, the table base reloaded per pass and a mask half (`lo`) in memory where the original has it in a register | the record pointer is a named local between the two zero inits (`lo = 0; bt = &ai_BTypesT[bld->type]; hi = 0; if ((unsigned char)bt->kind > 0x1f) ..`), as the ai / amr siblings (he_RunDarkCorner) | Register allocation |
| a failure arm `gm_AddTime; send(-1); return` cross-jumped whole into an equal earlier one where the original keeps its pushes (another scratch register) and joins at the call; the success path one scratch step off | the arms the other way round: `if (c != 0) { ..success..; return; }` and the failure after it (the arm's temps come later in IR order) (he_RunDarkCorner) | Register allocation |
| two float temps of two cases in different slots (one with a counter, one with a step local), ours both in one | each case's locals as block locals (`float s` in the loop, `int w` in the proof block): equal counts join the newest compatible slot in creation order (he_RunDarkCorner) | Stack frame |
| `lea eax,[text]` hoisted above the test that picks a text id pushed in each arm, one `push eax; call` behind | the whole tail (txt_Format + the message call) written in both arms; VC6 cross-jumps them when the arms' scratch rotation agrees (he_RunDarkCorner case 4 against its case 3) | Calls |
| an ebp frame (inline-asm macro) with a record at the top end of a text buffer's 0x200 slot (the buffer "0xec" long in ours, record and buffer in swapped order) | the buffer is `char line[0x200]`, a block local of each branch that writes it, and the record a block local of the block that fills it: disjoint blocks share one slot, the smaller object sits at its top end (he_RunCourtship) | Stack frame |
| five 4-byte ebp slots, a parameter slot reused for a local of ours where the original keeps `a` there, out-params `&yard, &entry` sharing with pointer locals of other branches | the pointer locals as block locals per branch (`AICHAR *c1, *c2;`), the out-params and the later locals declared in ONE block around the path that uses them (their scope covers the macro temps, so those open their own slots) (he_RunCourtship) | Stack frame |
| a case's code laid behind a later case (jump table entry to the end), ours in source order, one scratch step off | the cases stand in that order in the source (`case 5:` .. `case 4:`): the block walk visits the table's successors last case first (he_RunCourtship) | Branch layout |
| an else block `e->end = ai_Time; gm_AddTime; send(-1)` kept whole (own registers, own epilogue) where ours merges its tail into the equal after-switch block (c2tail: merge by pair, the else block is behind a jmp so any size merges) | the block is a guard with its own `return;` in front of the switch (`if (a == 0 \|\| b == 0 \|\| ..) { ..; return; }`, as the alloc handler has it) and the function's outer test reads `if (stage == -1 \|\| stage == -2) { free } else { .. }`; a grid outer form x guard / else x trailing return finds it (he_RunCourtship 26 -> byte) | Returns |
| `goto delay` into the after-switch code's second half (one site sets `e->end` itself) | every break site sets its own `e->end = ai_Time; break;` and the code behind the switch only posts: the same code, no goto (he_RunCourtship) | Returns |
| a string copy as `repne scasb` (length of the source, `not ecx` without `dec`) + `rep movsd` / `rep movsb`, ours the inline strcpy's byte loop; with it the whole allocation off (the event in esi where the original has ebp, no zero register in ebx: esi / edi are not free for a candidate that lives across the copy) | `memcpy(dst, s, strlen(s) + 1)` with the source in a block local (`char *s = e->text + strlen(e->text) + 1;`): the rep-movs form exists before allocation and keeps esi / edi (he_RunMessageBox 375 -> 9) | Copies |
| `jne ret; jmp into the next if's second test` behind an `a == K && (b == 0 \|\| c != d)` guard, ours `je there` + an own epilogue copy | the guard is the nested form `if (a != K \|\| (b != 0 && c == d)) { ..rest.. }` with the return behind it, not `if (..) return;` (he_RunMessageBox) | Returns |
| a parameter's head piece in a scratch register (ecx) where the original has ebx, every scratch register of the later cases one step off; c2trace: the piece that could take ebx is `memory: savings 0 < 1`; flip.py `--want 'mov ebx, DWORD PTR _ev'` hits a DUPLICATED `he_FreeEvent(ev)` | one more reference that VC6 merges away: `case -2:` and `case -1:` each with its own `he_FreeEvent(ev); return;` body (cross-jumped after allocation, the reference counts) (he_RunRoutine 40 -> byte) | Register allocation |
| out-parameter ints of several loops in swapped / shared slots (one loop's `bld` in another's `contact` slot, a counter's slot reused by a later loop), a counter in memory where ours has a register | `int bld, contact;` / `int place, obj;` as block locals of EACH loop body, not function locals; the vectors of a distance test `D3VECTOR4` (he_RunRoutine 443 -> 106) | Stack frame |
| a row walk's strength-reduced base on the inner loop's field (`cmp [esi-0x88]; mov eax,esi`) where the original has it on the tested field (`cmp [esi]; lea eax,[esi+0x88]`) | the field is referenced twice: the test written twice (`if (r.id == -1) continue; if (r.id != -1) {..}`, VC6 drops the second); flip.py hits the DUPLICATED test (cm_ResetCutInfos, @original) | Loops |
| a down loop `mov edi,4 .. sub ecx,4; dec edi; lea eax,[edi-1]; test eax,eax; jne` (the step at the body's end, the test on index + 1) | the counter runs n = 3 .. 1 and the index is its own local in the body (`for (n = 3; n != 0; n--) { i = n - 1; ..}`); `i--` forms and `i + 1 != 0` are other code (hmt_FillCouncils) | Loops |
| x / y of an inline control row swapped between a callee-saved register and a slot, the scalar frame one pairing off all the way down | no stepped locals (`px -= 0x36; y += 0x44`): the offsets inline at each call as in the factored callee (`f(px - 0x36, y - 0x11)`, `f(px - 0x36, y + 0x44)`), y read back from the record (`rows[i].y = ..; y = rows[i].y;`) (ai_HelperBook 322 -> 226) | Stack frame |
| `shl ecx,2; movsx eax,[ecx+X]; movsx eax,[ecx+X+2]` where the original has `movsx eax,[ecx*4+X]; lea ecx,[ecx*4+T]; .. movsx eax,[ecx+0xa]`, every scratch register behind it one step off | the table record as a pointer local for both reads (`w = &d2_Wins[d2_LastWindow]; halfW = w->w / 2; halfH = w->h / 2;`) (ai_HelperBook 224 -> 100) | Register allocation |
| `neg; sbb; and; add K` for a text id where the original has `jne; push A; jmp; push B` with the other pushes hoisted above the test | the call written in both arms of an if / else (`if (kind == 0x21) print(A, ..); else print(B, ..);`), also as the argument of an outer call (ai_BuildingWindow 451 -> 156) | Calls |
| one shared `f(win, 1); redraw = 1` behind an else-if chain with `add esp,0xc` before it, the original `add esp,0x14` after it and own copies in the arms that end otherwise | every arm writes its own closing statements, nothing behind the chain: add esp is merged per arm first, then the equal arms cross-jump (ai_BuildingWindow) | Returns |
| a record fill's `-1` stores (`or edx,-1` before the record address, four `mov [esi+X],edx`) ahead of an `fstp` field where ours schedules the fstp and a pointer load first, no store order of the unrolled stores moves it | the unrolled stores as an element loop `for (j = 0; j < 4; j++) e->slot[j] = -1;` (VC6 unrolls it itself, and the stores come out as one group in front of the rest; ai_BuildTradeOffers 14 -> byte, the s47 zero-clear lever) | Copies |
| a search loop's exhausted `jge` jumping back into the other arm's `test eax,eax; je ret0` (found kept in eax over the loop head), ours threaded straight to the return 0 | the loop as `while (1) { if (j >= n) break; ..; j++; if (found) break; }` (do / while (!found) is threaded) and `if (!found) return 0;` written in each arm, the recursive arm as `if (!f(..)) return 0;`: the post-loop copy is cross-jumped into the first arm's test (ai_HasMaterials 25 -> byte) | Returns |
| a frame > 0x80 whose packing (c2frame P rows) differs while every instruction is the original's, one local needing one reference more than the listing shows | a `for` loop with a `continue` written as `x = first(); while (x) { ..; x = next(); continue; } ..; x = next(); }`: the two latch copies are cross-jumped into one, but the frame counts both (car +1); with a separate local for a reused limit and the price read into the spare float (`g = price(); f = g / ..`) (ai_MeisterTradeAllgemein 240 -> byte; c2frame + a packer replay named the counts) | Stack frame |
| `lea ecx,[eax+eax]; mov eax,[budget]; cmp eax,ecx` (a call's ftol result doubled into a new register) where ours adds in place (`add eax,eax`), every scratch register of the arm one step off after it | the call's result as a named int local, `price = (int)gm_ItemPrice(k, 100); if (ch->budget <= price * 2) return;` (the call repeated for the send): a local's register is not reused in place for the product (ai_MeisterCollectTrans) | Register allocation |
| a purchase tail (sprintf + flag set + return) owned by the first arm, the later arms jumping into its middle at different points, ours one shared tail after the if / else | the tail written out in each arm with its own `return;`: VC6 cross-jumps the copies itself, and the copy it keeps follows the arms' order (ai_MeisterCollectTrans) | Returns |
| `mov edx,edi; sub edx,eax; jne` for an equality test of two counts | `if (n - n136 == 0)` (ai_MeisterCollectTrans) | Branch layout |
| an owner-chain walk `while (!own) { if (v == -1) break; ..}` laid with the found test at the bottom and the -1 exit testing `own` again | `while (!own && v != -1) {..}` + `if (own && own != x)`; a `do { if (v == -1) { if (!own) goto next; break; } .. } while (!own)` is other code (ai_MeisterCollectTrans) | Loops |
| a success block of a search loop one scratch step off (`lea edx,[eax+ecx*2]` where the original reuses eax), everything behind it rotated | the record index re-read into the index local before the call: `k = info.perm[i]; ai_StartProduction(ch, &ai_Entries[k]); e = &ai_Entries[k];` like the sibling loop, not `e = &ai_Entries[info.perm[i]]; f(ch, e);` (ai_EvaluateProductionGraveyard, ai_EvaluateProductionFlags) | Register allocation |
| a flag (found) not in its prologue register / a 0 constant in a callee-saved register in a 180-block function, the bulk-split regions differ | statements that only change the flow graph near the region boundaries: a call written in both arms of an if (`if (w != x) f(); else { loop; f(); }`), the first tests of a long condition as an outer if, a loop's last && term as its own nested if, loop guards (`if (0 < n)` wrapping two loops: the original tests n again before the second); find them with flip.py --want on the wanted register, then look for the plain spelling with the same graph (ai_EvaluateProductionFlags) | Register allocation (Live range splitting) |
| a return-0 block laid inline after an `a != K1 && a != K2 && a != K3` test (the last compare `je` to the rest), ours jumps to a shared return 0 at the end | the test as a flag on the pointer: `if (p) { bt = &T[p->type]; if (bt->kind != ..) p = 0; } if (!p) return 0;` (ai_CalcAngriff) | Branch layout |
| a pointer in a scratch register where the original has a callee-saved one (c2trace: no RESTRICT byte pressure on it), a byte flag in bl through a filter loop, every equivalent flag spelling = control | the flag's clear written at each failing site (`else { ok = 0; match = 0; }` per filter, not one `if (!match) ok = 0;` at the end): the extra references lift the byte flag above the pointer, and with the byte temp held the pointer is restricted to esi / edi / ebp (he_NextEvent 58 -> byte) | Register allocation |
| SIB base / index of `d2_Objs[f.ctrl]` stores swapped at some boxes only, no spelling of the store moves it; dead `if (0) strcpy(..)` probes (a band of counts) give byte | the operand order follows the CSE temps' numbers (c2trace: `temp#7xx`; the original's straddle 0x800): the original had more expression text that folds, written as the boxes are positioned: `mid` written out at each use as `(row[2].y - parents[0].y - h) / 2 + parents[0].y + h`, the line loops' `x` written out as `row[i].x`, the inner picture's y as `row[i].y + 2`; measure each spelling with c2trace's temp numbers, not by ins (ai_FamilyTreeWindow 12 -> byte) | Register allocation |
| every case of an if / else-if chain one scratch step off from its start (`lea ecx,[text]` where the original restarts at eax), and the shared tail's inline strcat with `xor eax,eax` first | the tail's first statement (`strcat(title, text);`) written at the end of each case: VC6 allocates every copy (the rotation advances) and cross-jumps them into one, scheduled the original's way; only the loop stays shared (ai_Miracle 76 -> byte) | Returns |
| `add ecx,edi; mov ebp,ecx` where the original has `mov ebp,ecx; add ebp,edi` after a `setne cl; inc ecx` count, every spelling of `n = i + (t ? 2 : 1)` / `n = k; n += i` one code | the count as an if / else into the variable, then the add as its own statement: `i = cur; if (t) n = 2; else n = 1; n += i;` (VC6 if-converts it back to setne / inc into n, and the add stays n's own) (ch_GetWaypoints byte) | Register allocation |
| a list walk that compares `[p+off]` in memory, keeps `lea ecx,[p+off]` and reloads the next index through it (`mov dx,[ecx]`), ours CSEs the value into a register (and every register of the function rotates) | the walk tests the index's record, not the pointer: `while (map->entries[q].next != 0xffff) { p = &map->entries[q]; ..; q = map->entries[q].next; }` (path_Expand 159 -> 14, then a store-order round) | Loops |
| SIB base / index swapped in one late `[a+b+off]` access, nothing in its statement moves it | a cast that only adds a node earlier, e.g. `(double)(abs(dx) + abs(dy)) * w` for `(float)(..)` (same x87 code, other CSE temp numbers) (path_Expand byte) | Register allocation |
| `fld [mem]; fmul st,st(2)` with the copied x / y kept on the FPU and popped after the y store, ours `fxch; fmul [mem]` (the copy consumed) | the member operand parenthesised: `s1.x = (sl->weight) * s1.x;` (d3_TransformVerts weight block; a volatile pointer had faked it) | Floating point |
| a shared block (a credit / failure tail) laid behind the FIRST arm's test, a later arm jumping back into it, ours lays it behind the later arm (with a `goto` it always lands in the later arm's subtree of the jump-first DFS); two literal copies wreck the allocation | one block behind both arms reached by a flag VC6 decides per path: `credit = 0; if (..) { ..; if (n > money) { amt = n; credit = 1; } } if (credit == 0 && f(..)) { ..; if (amt < money) credit = 1; else {..; return n;} } if (credit != 0) { tail }` (ai_DecideUpgradeGuild 108 -> byte) | Branch layout |
| a global pointer's candidate takes a scratch register (edx) that the original gives a byte value, the pointer in esi and loaded once right before its uses | the pointer's range starts earlier in the original: a seat pointer taken at the top of the loop body (`st = &T->seat[s];`, the stores through it), which makes the global live across the counting loops and serves the byte first (ai_PokerPickStrategies) | Register allocation |
| two parameters (address-taken out-params) in swapped scratch registers after the call that fills them, equal priorities | the tie is broken by the blocks' weights: a statement written in both arms of the if that tests one of them (`b2.arg = 1;` in both arms of `if (a != -1)`, VC6 merges it back) raises that one (ai_DecideUpgradeGuild: a eax, f ecx) | Register allocation |
| one `fstp` and the integer store / load of a float copy swapped at the start of a block cut at 81, nothing else | c2dag: the two priorities differ by 1 (the fstp's x87 store bonus against 8 heights of the copy chain); one latency unit decides it: a parenthesised member load behind the fstp (`x = (p->f);`) lowers it by one height, but its 263 node costs a cycle: check where it is issued (d3t_UpdateSnow: head right, two loads sink; still open) | Order |
| the two loads of a sum `x = p->a + p->b` in swapped registers: the original loads one field into a scratch register and the other (a CSE temp's reload) into x's register (`movsx edi,[h]; movsx eax,[y]; add eax,edi`), ours loads the first straight into x; no operand order, paren or single-use named local moves it | the field went through a local that is LIVE OUT of the block, i.e. an existing variable reused as scratch (`v = o->h; bottom = o->y + v;`, v read again behind a later test): VC6 forwards a local that is dead after the block into x (`x = load; add x, temp`), a live one stays its own candidate and the sum is a 3-address `lea x,[temp + v]`, so the temp's reload piece no longer interferes with x and takes x's register. Read the IL with `C2TRACE_IL=1 c2trace --raw` (op 2d against op 12). The same scratch use in the test before it (`v = o->y; if (py > f6->h + v)`) replaced a no-code initializer hack; try each existing int local as the scratch (d2_SliderInput byte) | Register allocation |
| SIB base / index of a `global + index` access swapped in ONE loop (ours `[iv+base]`, the original `[base+iv]`, or the other way), every spelling one code | C2 sorts a commutative tuple's operands by descending key, again after strength reduction; two leaves: key = hash of the symbol id, `(id << 6) & 0xffff` for an optimizer temporary (IV, CSE temp: period 0x400 in the id), `id << 5` for a global (id 0x20 + its rank of first use): `python tools/c2dag/c2ids.py SRC FUNC --line N` prints both, `--acct` where the ids go (32 per block: C1's expression temps, `if (0)` bodies / code behind a `break` / `do { } while (0)` included; one per distinct expression; one per SR temp). Spellings C1 folds (casts, NULL, `++`, parentheses, `1 ? (void)0 : f()`) move no id; only another statement structure does (an index loop for a hand pointer walk +7..38). Base first is the rare outcome (id & 0x3ff below the global's id / 2): the original then holds IL that leaves no code (init_OpenTown: +263..279 ids needed, no ordinary text gives them). Accepted form, only where the id-hash wrap is proven (the predicted id boundary measured, a dead-probe variant byte): ONE compact `if (0) { .. }` block of plausible disabled code over the function's own data, with an `@original` comment saying that its text is ours and which id it sets, sized with `c2ids.py --acct` / `idmeter.py`; never a run of probe lines (init_OpenTown byte) | Register allocation |
| a compare of a field with a stack local, both loaded: the original loads the local first and compares `cmp field, local` (`mov eax,[cx]; mov ecx,[edx]; cmp ecx,eax`), ours loads the field first with `field == local` or compares `cmp local, field` with the operands swapped; the same compare with another local (`== cz`, `== bx`) has the original's form | the local's address goes to a callee VC6 does not know somewhere ELSE in the function (`d3_GetHeightAt(.., &sx, &cx, &y)` 150 lines below): an escaped local is loaded second. Probe: write the compare against other locals; when only this one differs, the later use was another variable, a block local that shares the slot (`sz` for the start cell, `fx` for the free cell instead of reusing cx / cz). The same split settled the frame ties (slot weights) that no reference probe could (ch_GetNewPath byte) | Register allocation |
| a product of two locals formed in a fresh register (`mov ebx,[steps]; imul ebx,eax`) where ours multiplies in place (`imul eax,[steps]`), and only reusing a parameter as the factor gives the original | the commutative sort again: both operands are leaves, the larger symbol id is the first operand. Local ids go by FIRST REFERENCE in the text (a declaration's initialiser counts, a bare declaration does not; parameters come first): the factor was referenced before the other local, i.e. declared with an initialiser that leaves no code (`int res = 0, m = 2;`). `c2ids.py --line` prints both ids; a reused parameter has a low id too but moves its own pieces (ch_GetNewPath: the load order of n / others in a later block) | Register allocation |
| the term order of float rows (`vx * m->_12 + vy * m->_22 + ..`: which product is loaded first, `fld [sp]; fmul [m+4]` against `fld [m+4]; fmul [sp]`, `sp->x + v->x`) differs in several loops at once, every spelling round one code or "ranks moved function-wide" | the commutative sort over the whole function: the products' operands are a local (key `id << 5`) and a CSE temporary of the matrix load (key `(id << 6) & 0xffff`, period 0x400), so the IL volume decides all rows together. Scan it before any spelling: N dead `if (0) f(a, b);` lines at the top (about 3 expression temporaries each) x M dead `int q = 0;` locals, `dcp try` on the grid; plateaus of one code show the windows (d3_TransformVerts: byte for 31..46 expression-temporary blocks against 20, with exactly 2 more local ids in front of the loop variables; the parenthesised operands an earlier session needed fall away). `c2ids.py --acct` prints the blocks. Then one disabled block of that volume and those locals under `@original` (a for-loop rewrite of the same statements has another volume and other windows: scan it too) | Floating point |
| the SIB base / index of `glob[t].f` stores swapped in some blocks only (a first panel) while a copy of the same statements (the loop's rebuilt panel) matches, nothing in their text moves it | one value-number temp for `t*K` serves every copy (idmeter shows one `temp#N` for all), so the copies need their own variable (`u` for the first panel); dead text adds whole blocks of 32 C1 ids, so the temp's id & 0x1f never moves (dead code adds no value numbers): the lever is the global's id, 0x20 + its rank of first use, which a disabled block raises by one per string literal or global met before it (functions do not count). Aim with idmeter: temp key `(id & 0x3ff) << 6` below the global's `id << 5`, the copy's temp above (ai_AlchemistWindow byte: 11 trace lines, 3 blocks, d2_Objs 0x2a -> 0x38) | Register allocation |
| two equal fall-through tails (a compare + `or reg,-1`) merged in the original, apart in ours (pair run 20, needs > 20), or merged into the other copy | a third copy that matches one of them over > 20 bytes (the original runs that check twice on one path: write it in that branch): its merge sets the anchor's counter and every later jmp of that anchor then merges; the anchor is the newest jmp (threading-retargeted jmps in reverse layout order first), so the copy that must be kept needs the front: give the other copy's exit a jmp that needs no threading (`if (slot == 1 && f()) slot = -1; else if (slot != -1) {..}`) (ai_RegisterSaveSlot) | Branch layout (How VC6 orders blocks and merges tails) |
| a loop's walk pointer kept in memory where the original holds it in a callee-saved register over the head and tests (a split piece with savings exactly 0 in `c2trace`), and the scratch registers of the next test one step off; a probe test `x->arr[i] == 0` in the test chain gives both but leaves its own `cmp` | an equal-target test VC6 threads after lowering: `if (c == 0 && party->members[i] == -1) continue;` in front of the chain that tests `c == 0` again (its load is a separate temp: a rover step and one more IV reference, no code); a decided `&&` right side, identical-arm ternaries (a CSE, no rover step) and repeated tests do not do it (cm_RunSceneParty byte after three sessions) | Register allocation (Live range splitting) |
| a frame one slot larger with the int-to-float temporary in its own slot where the original puts it into the first field of a record filled by an out-parameter call, and a field of the loop's record kept in a callee-saved register across other calls | the out-parameter callee is defined ABOVE in the original's unit: VC6 then knows the record does not escape (fields split, slots shared, values kept over calls). unitprobe.py with the callee's text pasted above the caller; when only that caller changes, `dcp unit move` the boundary (gm_FindHome: ord_GetKindRecord 0x4f8890 and the grid statistics moved from ord to f3gm, 23 -> byte with `ord_GetKindRecord(1, &pickKind)` and `pick = b; pickKind = kind;`) | Declaration set |
| a knife-edge global allocation flipped by any one-id or one-reference change (a literal merge, `& 3` for `& 1`) | a statement written in both arms of the nearby if / else instead of once before it (`plan.mode = 4` in both plea arms, cm_RunTrial 130 -> 4); then a sum's SIB order at the 0x400 id wrap (c2ids `temp#3fe`) by one disabled line under `@original` | Register allocation |
| a record store block `mov ecx,eax; shl ecx,4; shl eax,4; ..; lea ecx,[esp+ecx+H]; mov [ecx+8],edx; mov edx,[f]; mov [ecx+0xc],edx` (the index shifted twice, a lea to the struct base, a float copied by int mov), ours one `k*16` temp and `fld f; fstp` | the local struct reached through a pointer, `GVEFFARG h, *arg; arg = &h;` and `arg->recs[k].f` (h.recs[k] directly, `&h.recs[k]` / `r = h.recs + k` give lea [h.recs+k*16]); then the store order (gv_ExplodeShot byte) | Register allocation |
| a float struct's x / z on the FPU (`fld x; fld z; fld s; fmul st,st(2)`), the scale int-copied to the slot right behind the vector | the vector and its scale are one struct local filled field by field (`EFFECTREC wind; wind.pos.x = ..; wind.pos.z = ..; wind.scale = ..; wind.pos.x = wind.scale * wind.pos.x;`), block-local so it shares a slot (gv_ExplodeShot) | Floating point |
| a loop's whole register assignment off by one candidate (sel in another callee-saved register, the zero in ebx where the original has ebp) and an IV for `sel*16` (`mov esi,-16`) | `if (a && (sel == -1 \|\| b)) sel = k;` as `if (a) { if (sel == -1) sel = k; else if (b) sel = k; }`; the per-record test as an enclosing if instead of `continue` (gv_ExplodeShot) | Register allocation |
| a counter's home store at the entry (`xor ebx,ebx; mov [n],ebx`) and at the loop exit, where the original stores it once at the join behind the loop (`cmp esi,8; mov [n],esi`, the guard's jle landing on the cmp), the counter / pointer pair in swapped callee-saved registers | the loop counts in another (reused) local and the variable is assigned behind the loop: `k = 0; for (..) { items[k] = ..; k++; } n = k;` (a home store follows each def: n's only def is then at the join) (ai_RentGraveDetail byte, ai_GraveDetail 20 -> 2) | Register allocation |
| a loop over a local struct's 4-byte array indexed (`cmp ecx,[esp+eax*4+0x6c]`) where the original walks a pointer (`lea ebp,[esp+0x6c]; add ebp,4`), no IV candidate in c2trace at all | the struct reached through a pointer to it (`GVWIN w, *pw; pw = &w;` and `pw->sizeBtns[i]`): VC6 then strength-reduces the loop (ai_GraveWindow byte, after the fill-order rounds); a `wait + 0x96` deadline as `d3_Time > next + 0x96` (no `next += 0x96`) gave the loop-top zero register | Loops |
| a search loop's `je` jumping to its own re-test (`cmp eax,esi; jge`) where the original jumps straight to the found code, and the whole function's registers off | `found = 0; for (..) if (..) { found = 1; break; } if (found)`: VC6 decides the flag per path (amt_ExecuteMayorPowerMessage 320 -> 54) | Loops |
| the kept return tail (`mov eax,[ret]` behind `add esp` in one copy, before it in the others) in the wrong arm of an if / else-if chain | the arm whose return must be kept stands LAST in the text; to keep the compare order write the chain as `else if (kind != A && kind != B) { if (kind == C ..) {..} } else {..A / B arm..}` (amt_ExecuteMayorPowerMessage byte) | Returns |
| a spilled float slot `fstp [f]` .. `fmul [f]` around a second call, a frame tie with a named float | no named float: `(int)((gm_GetSkill(c, 4) * (util_RandomF() + 1.0f) * 15.0f + 5.0) * 2.55f)`, the spill is a compiler temp (amt_ExecuteMayorPowerMessage) | Floating point |
| a pointer-table loop whose strength-reduced IV the original stores as an immediate and reloads at the head (`mov [slot],imm; L: mov edx,[slot]; mov esi,[edx]`), ours carries it into the head in eax, every scratch register of the body one step off | `ch = T[i]; if (ch != 0) { .. }` around the body, not `if (ch == 0) continue;` at its top (ls_ReadSceneRecords 324 -> 86) | Loops |
| a byte field kept in bl across calls of a same-unit leaf and widened `mov eax,ebx; and eax,0xff` for an index / argument, ours spills a byte local (an `unsigned char` local was no allocation candidate at all; a `char` one widens with movsx) | no local: the field read at each use (`a->type`); VC6 CSEs it across the leaf calls it knows (ls_ReadSceneRecords) | Register allocation |
| a loop latch `mov eax,[off]; add eax,K; mov edi,eax; mov [off],eax; cmp edi,N` (the head's piece reloaded at the latch), ours updates in edi, and the IV slot packed with another local | the `continue` path advances the counter itself: `do { ..; if (x) { memset(a, ..); i++; continue; } ..; i++; } while (i < N);` (a for-loop `continue` makes its block the latch's first predecessor and the latch joins the head's split region) (ls_ReadSceneRecords 39 -> 4) | Loops |
| SIB base / index of an inline strcpy store swapped in every copy (`[eax+edx]` against `[edx+eax]`), c2ids: the SR temp's id just above 0x400 | copy locals of one `void *` (`c = own; o = own;`) cost value numbers: one typed local `c = ch->owner; .. o = (AIOBJ *)c;` moved the ids 21 down (ls_ReadSceneRecords byte) | Register allocation |
| every register behind one arm one rotation step off; a probe store right after that arm's null test (`cm_LastObjectId = o2->objId;`) gives the original's code except its own two instructions, and the original's paths of that arm jump straight to the shared store after the chain | the arm's early path did the store itself and jumped PAST the shared one: `if (y2 == 0) { cm_LastObjectId = o2->objId; goto price; }` with `price:` behind the shared store; VC6 cross-jumps the copy into the shared store after lowering, but its pick stays (cm_ExSellObjekt byte, @original; arm B then `if (x2 != 0) {..} else return 1;`) | Returns |
| the inline strcpy's dst address CSE'd (`lea edx,[eax+0x70]; add ecx,0x3d; sub edx,ecx`) where the original computes `sub; lea [..+0x70]` | a decided test before the first queries (`} else if (m->go.bldId == -1) to = from;`; a duplicated field test does the same) (cm_ExChrGotoBuilding 275 -> 8) | Register allocation |
| SIB order of the strcpy copies of two branches the opposite way (c2ids: one shared delta temp against each copy's C1 source temp) | the branch whose copies need the higher C1 ids stands later in the text: `if (cb == 0 || !home) { if (..) {..} } else {..}`; then the C1 block count (here an @original disabled block, 4+ lines, 26 -> 27 blocks) (cm_ExChrGotoBuilding byte) | Register allocation |
| a string table entry read twice (`mov eax,[idx*4+T]` for a test, `sub edx,[idx*4+T]` with the index recomputed for the inline strcpy's delta), a pointer / loop counter race lost by a few points | the twin's form: the copy buffers as block locals of the block that tests and copies (`if (*src != 0) { char one[0x100]; char text[0x200]; strcpy(one, txt_Ptrs[..same index..]); ..}`); grep_orig on the reread found the twin (gm_CreateBuilding) (init_NameBuildings 53 -> byte) | Copies |
| a pointer held in a callee-saved register over a few statements and reloaded from its slot elsewhere (`mov esi,eax` after the query, later `mov esi,[rec]` before a loop, `mov ebx,[rec]` at the final test), ours keeps it in memory / eax everywhere; c2trace says `99 basic blocks < 100`, a nonsense probe that adds one block gives the original's pieces | the bulk split runs in regions only from 100 blocks: find the one block the original has more in plain code, e.g. a default written in both else arms (`if (c == 6 || c == 2) { if (fb) { if (perm) m = 1; } else m = 0; } else m = 0;` for `if ((c == 6 || c == 2) && fb) {..} else m = 0;`); check each candidate's block count with c2trace before reading its bytes (init_SyncSceneObjects 148 -> byte, with rec->type read at each use instead of a type local and the effect's `D3VECTOR4 center` / `radius` block-local) | Register allocation (Live range splitting) |
| a one-array read-modify-write loop over a stack array strength-reduced to a byte offset in the original (`mov edx,[esp+esi+0x2c]` .. `add esi,4; cmp esi,0x78`), ours `[esp+esi*4+..]`, `inc esi`; every loop form, type and variable = control | VC6 strength-reduces a stack-array index only with two or more array uses per pass (a toy with `t[i] = s[i] + f()` does, `t[i] += f()` never does; c2trace: the SR temp is dropped behind i); the original walked the bytes itself: `for (i = 0; i < 30 * 4; i += 4) { int *age = (int *)((char *)t + i); *age += f(); }` under `@original` (init_CreateStartCharacters). Probe such questions with a stand-alone toy file and `tools/c2dag/vlist.py TOY FUNC` (seconds per form) | Loops |
| one byte field indexing two stack tables after a call: the original loads it once, copies it and masks both copies (`mov eax,[f]; mov ecx,eax; and ecx,0xff; and eax,0xff`, `[esp+ecx*4+A]`, `[esp+eax*4+B]`), ours one masked value and a shared `shl ecx,2`; casts on either index fold (64 products) | the two indices are differently typed conversions of one load (CSE'd load, two conversions): `x = f() + a[k.level]; w = b[(unsigned)(char)k.level & 0xff];` under `@original`, with the call and the first index in ONE expression (the level CSE'd from an earlier read and rematerialised at the reload) (init_CreateStartCharacters) | Register allocation |
| an outer compare's loads in other registers and a flag store issued after the cmp in the original (`mov cl,[b]; mov dl,[a]; and al,..; cmp dl,cl; mov [x],eax; jae`), ours stores the flag first | the store written at the head of both arms of that if, not once before it: VC6 hoists it back and it joins the compare block behind the loads (ai_SendFreeSpies 25 -> 13). Push hoisting above a jcc, measured on toys: a push of the same LEAF (register variable, immediate address) in both arms is hoisted over independent IR before it; a `lea &local; push` pair only when it is the first IR of both arms | Branch layout |
| two parameters swapped between esi / edi through a switch, c2trace: equal prio, the later-created one pops first; every code-free reference (`y += 0`, `(void)y`, `if (y) ;`) folds in C1 | find the asymmetry with a probe that costs code (`if (y == K) return;` before the switch fixed every register), then a test of the other parameter with identical arms at the first site in the walk (`if (x < 0) f(..); else f(..);`, @original): VC6 merges the arms and drops the compare, the block that references x alone sets the creation order (d2_DrawPic byte) | Register allocation |
| a sum's operands in another order in a copy loop (`bytes + rowbytes*i + so`), every spelling, id shift and declaration order = control | flip.py --want on the original's two instructions: a DUPLICATED guard (`if (h <= 0 \|\| w <= 0) { if (h <= 0 \|\| w <= 0) return 0; }`, @original) is byte; consecutive copies are not (d2_BlitPartMode). A whole-function copy (`row = v;` one statement after `v = &..`) did the same for a head's scratch picks (d3s_MeshFromMap) | Register allocation |
| nothing in the function's text moves it | callees above; a struct or extern in a shared header (put views in the unit); a macro body or type the function uses; `climb.py` with more rounds | Declaration set |
| the values set up in front of a list-building loop (fill destinations `out + 4`, `out + 0x64`) in esi where the original has ebx / ebp and `mov esi,OFFSET table+k` at the very top; a record pointer in ebp where the original keeps it in a slot (`mov ecx,[slot]` per pass) and a list pointer in ebp | the lists as index counters (`out[1 + n1++] = ai_Chars[i].id`, `n1 = 0` behind the fills) and the table fields by index (no `c = &ai_Chars[i]`, no pointer locals): the reduced temporaries are initialised in creation order, the walk first, so the fill temporaries live across its definition (gm_ListWorkers 54 -> byte) | Loops (How c2.dll picks the base of a strength-reduced pointer) |

## 5. Tools
- `python tools/exe/exemeasure.py`: the whole exe against the original (sections, functions at their address,
  the first size mismatches and link-order pairs). `--queue` / `--unit U`: the size queue, functions whose padded
  size (distance to the next function, 16-byte alignment) differs, lowest address first. A size fix lines up
  every function after it; the right instruction lengths are enough, byte is the usual way there.
- `python tools/exe/datameasure.py [--steps --section data --unit U]`: the data side: each data symbol's shift
  against the original and the STEPS where the shift changes (size < room, wrong unit, wrong section, definition order).
  Locate a size gap before any variant: sum each asmdiff hunk's byte lengths on both sides (ours from `dcp disasm
  --ours`, the original's from `dcp disasm`); the hunks with a net difference are the work (dd_SetMode: all 10 bytes in
  one expression, so no statement was missing; evt_DeclareLocal: the failure tail). A variant's raw size without
  applying it: compile the unit with the variant (vdiff.py's build) and measure the function's COMDAT (trailing
  int3/nop stripped; a switch table counts).
- `dcp try NAME FILE`: one row per variant. Read the `ins` column yourself: `best:` says "none closer" when a
  variant has fewer instructions at a lower grade. `= control` means that source change is no lever for VC6.
  An empty replacement (`===` directly followed by `>>>`) swallows the next block: put a comment in.
  `--move-line N --to A..B` generates declaration moves. A whole-function variant starts with the function's
  comment (at least the `/* 0xADDR, ... */` line): without it `--apply` drops the comment
  and the function leaves the grades ("neither a unit nor a graded function").
- `uv run --with capstone python tools/c2dag/vdiff.py SRC FUNC VARIANTS LABEL`: the instruction diff of ONE
  variant against the original without touching the tree. Use it on every variant that changes the layout,
  whatever its count. x87 register forms, `-1` and `rep movsd` are compared in one spelling: a `-`/`+` pair is a
  real difference. vdiff, c2trace and c2frame read a variants file exactly as `dcp try` does.
- `python tools/c2dag/c2fpu.py SRC FUNC [--variants FILE --label L] [--cands | --code] [--lines A-B]`: the x87
  allocator's candidates (float locals, struct / array fields per definition web, CSE temps) with their def / death
  lines, prio / savings and outcome (stack, memory: savings <= 0, memory: no fit with the pieces it does not nest
  with), then each x87 instruction under its own source line with the simulated stack (st0 first) and its pops
  (`pop`, `dead pop` = `fstp st(0)`, `into st(k)`).
- `python tools/c2dag/c2trace.py SRC FUNC [--variants FILE --label L]`: per source name (temporaries with their
  first line) each candidate piece `NAME#N` with its pass, reference lines, prio / sav / avail and its outcome
  (register, memory, cut by pressure where X took R, split alone / in regions), the final registers, and whether
  the bulk split ran (regions need 3+ candidates at once and 100+ basic blocks). `NAME#N` is the same in every
  mode of one text. `--prio REGEX`: each block's priority term with its source line (why a candidate ranks above
  another); `--split REGEX`: cuts, AF7 restrictions with their reason, the bulk split's calls and region per block
  with its predecessors in list order. REGEX takes `map`, `^_map$`, `t|npoints|map`, `map#2` (whole names first,
  then a search; no match: an error listing the names). `--seq`: the events in order; `--raw`: the proxy's lines.
  Line numbers are file lines of the traced text.
- `python tools/c2dag/c2scr.py SRC FUNC [--variants FILE --label L] [--uses] [--lines A-B]` (proxy c2scr.c): the
  scratch-register picks of the lowering pass in the order VC6 makes them: `P line L op X tID [pref R] busy{..}
  rover R -> R (rover | pref | list)`, `L` at each label (table reset); `--uses` adds every tuple with its
  operands (`sym@register`, `!` = last use); FUNC `"*"` traces every function of the unit; an `E` line = a
  temp evicted from a register the tuple defines. Line numbers count from the function's first line. Use it on a
  rotation hunk before any round: write down the pick sequence the original's registers need, then look for
  the pick that differs. `python tools/c2dag/c2watch.py FILE.c [FUNC] [--lo RVA --hi RVA] [--seq]` (proxy
  c2watch.c): which code of c2.dll reads / writes a data range while a probe compiles (a PAGE_NOACCESS watch;
  default the eax / ecx / edx register table entries): how the lowering pass was found, for the next unknown table.
- `python tools/c2dag/c2base.py SRC FUNC [--variants FILE --label L] [--temps]` (proxy c2base.c): how VC6 picks the
  base of a strength-reduced pointer: per loop the walk over the address expressions (LEADER / CAND, use counts,
  file lines); the last LEADER of a family is the base. The rule (the survivor of a walk in last-occurrence order,
  a tie to the later expression, pointer-derived forms first) is in vc6-matching "How c2.dll picks the base of a
  strength-reduced pointer": use it on any "IV base on the wrong field" hunk before a spelling round.
- `python tools/c2dag/c2ids.py SRC FUNC --line N [--variants FILE --label L] [--acct]`: the commutative tuples of
  file line N before and after each simplification, each operand with its symbol id and sort key (the larger key is
  the first operand = the SIB base, the destination of `add a,b`); `--acct`: the function's id blocks and optimizer
  temporaries. Use it on a base / index or `add` operand swap before any spelling round: when both operands are
  leaves the order is a function of two ids, and only a change of the function's IL volume moves it.
- `python tools/c2dag/idmeter.py SRC FUNC --stmt "TEXT" [--nth N] --variants FILE [LABEL ..]`: per variant the ids
  and keys of that statement's sum in C2's order, and `code: same` when nothing but the ids moved. Aims a
  code-neutral change of the IL volume at the id window before `dcp try` confirms the bytes.
- `python tools/c2dag/c2sched.py trace SRC FUNC` / `hack SRC FUNC SPEC.. [--show N] [--want FILE]` / `wall SPEC
  [UNIT..]` (proxy c2sched.c): the cycle scheduler's picks of one function, and the function compiled with patched
  decisions: `81,5` region lengths, `hR:I:D` a node's priority, `lR:I:J:D` an edge's latency, `gN` the processor
  model, `f` the x87 pre-pass off; `wall` a weight of the Pentium table over all units, with the grades of the
  functions it changes. For an order hunk no variant moves: patch until the listing is the original's, then look
  for the text with that effect (d3t_UpdateSnow). All proxies build on first use into build/c2dag/.
  `python tools/c2dag/c2dag.py SRC FUNC [--alloc]`: the scheduler's graph per block; the candidates with
  priority and final register. `python tools/c2dag/c2frame.py SRC FUNC [--refs]`: the frame packer's counts and
  slot table. `--names` names every temporary by the first source line that uses it (`tmp@8208`), lists each
  slot member's lifetime conflicts (X: never share a slot) and replays the packing (P: each local joins or opens
  a slot, with the conflict that made it pass each newer one): no hand simulation of the packer.
  Slot order wrong in a frame > 0x80: `c2frame --names --variants FILE --label L` gives the counts each local
  needs; references come from code VC6 later merges (a case body written as two case groups with the same body,
  each arm written out) without changing the meaning (ai_DecideUseMeanObject).
  `c2dag.py SRC FUNC --alloc --variants FILE --label L`: one variant's graph / priorities; diff two variants'
  `P blk` lines to see which block moved a priority.
- `python tools/c2dag/flip.py SRC FUNC --want REGEX [--try OUT.txt]`: mutates every statement (delete,
  duplicate, swap, change a constant) and reports the mutants whose listing has the wanted instruction, each by
  FILE:LINE and the changed source line. The
  mutants are not kept; they name the place the wanted code depends on. A hit on a DUPLICATED statement = that
  value has two uses in the original (a loop, the expression written again, a macro expanded twice); a hit on a
  changed constant at one site = that block is not shared with its twins in the original. REGEX is matched
  against VC6's /FA listing (tabs, upper-case `DWORD PTR`, frame symbols): `--want 'mov\s+edi, DWORD PTR _a\$'`
  asks "what puts parameter a in edi", the quickest way to a callee-saved register swap.
- `uv run --with pefile python tools/c2dag/c2pass.py ..`: compile with one back-end pass skipped (cross-jumping
  off: `--skip 0x1070a91d`) to see which pass makes a layout; `--list` names the known sites (block order,
  the three tail mergers, add esp merging).
- `python tools/c2dag/c2tail.py SRC FUNC [--tries] [--il merge] [--variants FILE --label L]`: which tails were
  merged into which copy (with source lines), what was compared, the IL with the block in front of the exit.
- `python tools/search/climb.py NAME [--rounds N --beam K --width W --ops a,b]`: a beam search over source
  mutations, each mutant measured with `dcp try`; round 1 is exhaustive (every single mutation), later rounds
  mutate the best texts again. It prints the best text's diff against the start (kept in build/climb/NAME.diff)
  and writes nothing into the sources. move and swap never cross an exit, a label, a statement sharing a written
  access path, a call against a call or a store through memory, nor land in a braceless `if` (`--unsafe` drops
  the check). Other operators can still change the meaning, and a pointer alias the check cannot see can too:
  check a lead against
  the original (`dcp disasm`) before applying it, and apply it as the plain code it suggests. A mutant whose
  frame size differs from the original's (`frame X vs Y (stack offsets aligned)`: its distance is not
  comparable) never wins: dropped when the start's frame size is right, ranked last otherwise.
  A short run of stores (a message or record fill, the inits at the top) left at a few instructions:
  `--ops move,swap --rounds 4` (the move-one-statement round, repeated); it matched several record fills that
  round 1 left at 2-8 instructions. `--base FILE:LABEL` starts from one of your `dcp try` variants.
  `python tools/search/sweep.py` runs it over every function below byte (results: `sweep.py --report`).
- Generators are script files (`python gen.py > v.txt`); `python -` with a PowerShell here-string hangs.
- Store / clear / init orders: `python tools/search/permute.py NAME A B` writes every order of file lines A..B
  (whole-function variants, up to 5040; `--sample S` beyond), then `dcp try NAME FILE`. It does not check
  dependences: read the run first. Up to ~7 statements a full round; more: climb `--ops move,swap` from the
  sibling's order.
  `dcp try` takes about 1 s per 17 variants (5040 variants: 5 minutes) and holds the daemon meanwhile: other
  dcp calls wait; split big rounds or narrow them first.
- `flip.py --want` with a regex spanning two calls (`call A[\s\S]*call B`) finds what decides the code between
  them when a single wanted instruction is already in the base. The scratch registers rotate through the whole
  function, so a change far up (a named pointer local, a duplicated statement as a probe) can decide which tails
  cross-jump at the end.
- An odd instruction form of the original (`[esp+esi+0x90]` with `add esi,4`): grep the whole original for it
  and read the byte functions that have it: `python tools/search/grep_orig.py 'add esi,4' --grade byte`
  (patterns compact: `[esp+esi*4+0x90]`; `--multi` for a regex over a whole function; the first run caches the
  image's disassembly, about 5 minutes). Their source names the construct.
- `asmdiff` says "identical instructions" while bytes differ: a jump is short in one and near in the other, i.e.
  it targets another cross-jump copy; compare the jump targets (`dcp disasm NAME` / `--ours NAME`).
- Sweeps over one function or the whole queue: `tools/sweep/blockscope.py` (function-scope records into their
  blocks), `tools/sweep/fillloop.py` (constant memsets as element loops, `--zero` for zero fills),
  `tools/sweep/twin.py --tagged` (every function below byte with a journal entry that has a byte twin).
- `dcp journal add NAME "text"`: an entry in the function's journal (ledger/journal.tsv; `--attempt` on the
  entry that closes an attempt). Write one after every round that taught something: what the original does at the
  hunks left, the mechanism, the round with its best row. A session can end at any moment; the journal is what
  the next one has.
- A probe that is never kept answers "does this decide it": `extern T probe;` inside the function for "is this
  one object or three", a changed constant at one site for "is this block shared", `{ static int *pm; pm = &x; }`
  for "does x live in memory in the original".
- Older notes name tools that no longer exist (`deep-tools *.py`, `uv run spell / respell / vargen / c2prio /
  unitdiff`): take the technique, write the generator yourself.

## 6. Rounds worth generating (one `dcp try` each)
Write a small script that emits the variants file; do not hand-edit orders.
- All orders of a short run of independent statements (a record fill, the inits at the top, accumulator lines of
  a loop body); for a long run a move-one-statement round, then a hill climb.
- The product of exit forms: early test (nested / flat) x result init x failure form (`return 0` / `p = 0` /
  under `if (!ret)`) x where each arm returns (vfs_MemOpen: 60 variants, one round).
- The join position of a shared tail; a statement in both arms against once after the join.
- Each local: block scope against function scope; a named local against the expression at each use; one local
  against two (a variable reused for two roles, or one per branch).
- Each `memset` / `strcpy` / struct copy against its loop or field form and back.
- All subsets of a mechanism that can apply at several sites (2^n masks): a mechanism that is right at one site
  can be wrong at its neighbour (snd_UpdateRain needed all four sites, par_Draw exactly one of five).
Signals: identical code for a whole family = the mechanism does not reach the hunk, drop it; the difference
moved at a worse count = the right mechanism, refine it (positions, subsets).

## 7. When the ideas run out
There is no way to give an item up: it ends byte, or with a meaning bug fixed. When no round moves the code any
more, the function is not finished and neither are you. Go through this list; each point has matched functions
that had been called "allocation only, no source lever", which was never true.
1. twin.py run; the callees defined above are byte (if not, match them first: that is this item's work).
2. Every `goto`, `volatile`, hand pointer walk, hand copy loop and renaming local replaced by the plain form, or
   kept with the variant row that shows the plain form is worse AND a vdiff that says why.
3. Returns counted; `p = 0` + `if (p)` tried for each cleanup `return 0`; the join position swept.
4. Block scope tried for every record, array and buffer; one array for two.
5. Register hunks: c2trace read; you can name the candidate that must exist or must rank higher.
6. Slot hunks: c2frame counts read; you can name the local whose count or table position is off.
7. Order hunks: the fill permuted; assignment-in-expression tried; a move-one-statement round run.
8. The far variants with the right layout read with vdiff, not dropped by count.
9. `climb.py NAME --rounds 6` (and again with another `--seed`, or `--ops` narrowed to the operators that moved
   something): combinations of two or three ordinary changes.
10. The cause outside the function's text: the body of a macro it uses (its temps and their order count as
    references), the type of a struct member or global, a callee's prototype, an inline helper, the unit's
    place in a family of copies. Change it in a `dcp try` of the unit, not by guessing.
11. Read the original again from the top, block by block, against ours (`dcp asmdiff NAME --all --lines`) as if
    the source were unknown: which variables does the ORIGINAL have, where does each live, where is each set?
    The decided tests of section 3 hide statements; a difference in what exists is found by reading, not by
    variants.
12. Probes that change the meaning on purpose (flip.py, a constant changed at one site, a statement deleted):
    which part of the function does the hunk depend on? Then look for the ordinary form with that effect.
After each of these, `dcp journal add NAME ".."` with what it showed. Then start the list again with what you know now:
a lever found for one hunk changes what the others mean.