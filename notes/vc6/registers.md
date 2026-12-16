# Register allocation

How VC6 picks registers for values, and which source forms move a value into the original's register.

## How the allocator decides

- Candidates: named locals and parameters, CSE and strength-reduction temps, webs of a scalar global between kills (a store through a pointer kills it), constants used more than once (one per value). Not: expression temps (leftover scratch registers), constant-valued locals (propagated), single-use locals (forward-substituted; their position is no lever), casts.
- Removed before allocation, no references: `x = x`, `(void)x`, `x + 0`, casts, `const`, `x = y` with y known, fresh-local copies, dead stores/reads/copies, `if (0)`, repeated tests, a second identical store, `v ? v : v` on a candidate, a dead `__asm` use (a live one makes v escape).
- Counted, no code: a statement in both arms cross-jumped back after allocation (counts twice), a redundant re-assignment in one arm, a redefinition with an equal available value, bit tests merged into one `test`, a short goto block duplicated after allocation (counts once).
- After allocation only a self copy, a reload right behind its own store, and a variable merged with a CSE temp delete code.
- Priority per block: referenced → + (sum of ref costs) × P × w; lives through unreferenced → − P × w; redefined on every path → 0. Ref cost 2 (a constant 1 or 0), w = 1 << loop depth, P = distinct candidates referenced in the block. Savings (cost × w minus own reloads/spills) < 1 → no register. Named locals rank above CSE temps.
- Tie → the later-created candidate: key = last defining block in layout order, earliest def within it; self-copies do not count. (Conflicting observations: earlier occurrence/definition wins; try both.)
- Callee-saved go out in descending priority: esi, edi, then ebp/ebx (conflicting observations: try both); older priorities are not recomputed.
- Choice: per free register, sum over waiting interferers (their preference + 100 × savings if it is their only register) minus own preference; lowest wins; ties eax, ecx, edx, esi, edi, ebx, ebp.
- Preferences come only from copies (mov/movsx/movzx) or a `lea` base to a hard register or an assigned candidate; pieces of one variable do not prefer each other.
- Across a call only ebx/ebp/esi/edi; byte operands only eax..ebx; both → ebx. A byte-flagged value live across calls reserves ebx, pushing higher candidates to ebp.
- Interference follows IL/statement order: defining a holder of R while N is live takes R from N.
- After the fourth callee-saved register, everything else live across a call is split; requeued pieces can overtake older candidates. A piece starts at its first reference in a block (reload right before it) unless it grows in from a predecessor; reloads at one edge go in ascending piece id (floats share the ids). A `lea` local is recomputed per piece; simple definitions may be rematerialised.
- Bulk splitting into regions only with 100+ blocks and 3+ uncolorable candidates; a block joins its first predecessor's region.
- A named scalar lives in memory only if address-taken or `volatile`, a candidate that got no register, or a CSE temp across a call with no callee-saved register free.
- A store through pointer variable + index aliases everything; a symbol-rooted store nothing.
- Callees defined earlier in the unit have a known register set; values stay across their calls.
- Scratch (lowering after the allocator, before the scheduler): one rover eax → ecx → edx in block order, never reset; each expression temp moves it one past the register taken. No step: a preferred pick (source of a defining mov e.g. a call result, destination of a using mov, `lea` base), an allocated value, a memory operand; busy registers are skipped. A direct global read into a temp steps.
- A memory RMW (`g++`) is split into load/op/store with its own rover over all registers, preferring used ones; merged back when the load ends right before its op, so `mov r2,[m]; op r1,r2` is a real temp.
- A register-candidate destination is built in place, a memory one in a scratch temp.
- Commutative operands sort stably descending by `height<<24 | nodes<<16 | hash`; hash: symbol `id<<5`, temp without defining tuple `(id<<6)&0xffff`, load through a temp address `(id&3)<<14|7`.
- Symbol ids follow first mention in the text (dead code too): parameters, locals, aggregate pieces, globals, each in 32-id blocks.
- Temp id = 32 × C1 temp blocks + rank in the value-numbering walk (distinct expressions in IL order, then assignments, copy propagation, strength reducer). Dead text moves ids by multiples of 32, never `id&3`. One CSE temp per expression text per function.

## Callee-saved registers swapped

- Two callee-saved registers swapped, no respelling helps → write the statement after an if/else (store, call, `flag = 1;`, `return`) in each arm: cross-jumped back, each arm gains references, the join loses one. Two vs three arms rank differently. Extra exit copies (`free(p); return;`) do the same; nest to drop one.
- Raise a starved candidate → its statement at the head of both arms of its test, or a redundant re-assignment in one arm. Lower a rival → an if/else with equal arms calling with plain arguments, or a statement repeated in both arms of an if in the loop it lives through.
- Win by a few points → add a candidate to its block: a call result passed on as a local (`t = f(); g(t);`), a copy after a call (`n = cnt;`), a value printed into its own local. Single-use `r = f(); if (!r)` is forwarded; needs a second use.
- A memory-homed value (parameter, global, address-taken local) needs one more reference → `x = v ? v : v;` (zero-test ternary only).
- Roles follow assignment order (`ox = w->x; oy = w->y;` vs reverse) → keep the original's order; a no-code initializer (`int k = 0;`, `T *p = 0;`) or shared variable gives an earlier occurrence and can flip a sum's call order, reload order, IV merging, test load order. Float `= 0` emits a store.
- Ties change with parameter types → declare the original's (e.g. `unsigned char`).
- A rival takes R → define the original's holder of R (`k = 0`) before the rival's last use.
- A named `v = a & b` costs one reference more than inline (the CSE temp's tied def is free).
- An argument as a local set in each arm (`if (..) { x = ..; y = o->y; } else {..} f(x, y)`) raises the arm blocks' weight.
- Out-pointer accumulators: the update in each arm (or a ternary of whole products) counts twice, one statement once; the sum first in the body ranks first.
- Two accumulators fed by one value → compute each from the operands (`a = w - s; b = w - s;`), not `b = a`.
- A flag assigned in a condition (`(f = ..) ||`) ranks above a CSE of the test at each use → follow the original.
- A callee-saved register pushed but unused in ours → a candidate (usually constant 0, or a second parameter copy into a loop local) got it and never materialised.
- A flag bit set/cleared in arms → in-place RMW (`p->f &= ~1;` / `|= 1`): one tuple, raises the CSE temp; a byte/named local is one more candidate over the body.
- Bit-field stores via a union member vs a cast to a bit struct, or another split (6/1/1 vs 8×1), change allocation of chained RMW stores, even code reading the plain member → measure each.

## Named local vs expression

- Named pointer/cache/intermediate locals take callee-saved registers and spill a counter → the expression at each use (`a->b[s->i].f`, `c >> 1`). A value kept in one callee-saved register and updated in place → a named local assigned where the original computes it.
- A derived value must rank below a dying one, or a temp must win → drop the local / write the expression again at some uses so it coalesces into the dying register.
- A named difference, sum or limit (`n = a - v`, `lim = r + K`) in a callee-saved register → inline at each use (`f(a - v); g(a - v)`): a CSE temp.
- A difference kept in an operand's register → `if (a - b > n) return n; return a - b;`.
- Bounds-checked indices or a loop-invariant call argument (`f(fn, id | 0x80)`) as locals take registers the original's CSEs do not → inline.
- A local live out of its block stays a candidate (`lea x,[t+v]`); a dead one is forwarded → a sum in an allocated register is a local used in later blocks (`m = n + 1;`).
- Two arguments from one sum → write the sum twice; the CSE lives only between pushes.
- `t->x = p = a + b;` makes p a copy preferring the add's register → `p = a + b; t->x = a + b;` (CSE, `lea`).
- `v0 = E; v1 = E + 1;` is one CSE, v1 forwarded as `[..+4]` (registers swapped in a sum chain) → each value its own local with the whole expression.
- An already written-out expression is not substituted by its variable: `y = (h+c)*k; r = h+c;` vs `r = h+c; y = r*k;` give the same code, other candidates.
- A value computed right after a call and pushed later → a local assigned there (`w = o->w;`).
- A base pointer ranked high by loop references where the original loads `[base+off]` once before the loop → a block-local field copy (`T *m = s->m;`); a copy of a local does nothing.
- `neg; sbb; add` in a callee-saved register → an int local set by if/else before the call (`x = c ? a : b` is forwarded). An if/else variable is still if-converted, but only a ternary temp's register is reused by a following sum.
- `x = a; if (c) x = b;` → if/else or ternary: no longer live into the test, rotation shifts. `n = a; if (..) n = b;` ends a's web there, unlike `if (..) a = b;`.
- One variable vs two: register + slot of one value is one variable split by VC6; two roles in one local (print value, out-parameter), a spill reloaded elsewhere with two zero registers at the top, a counter kept on one path only, one SIB in two orders → two variables. Check whether a callee reads an out parameter before merging.
- A kept `mov A,B` is never an unforwarded `x = y`: it is a join of two defs, a two-address op, a physical register, a value kept across its own update, a split, or a scratch eviction.
- `mov eax,[p+X]; test; je; mov esi,eax` → the test reads the field; the assignment reads it again via another pointer name.
- `s.y = c->y; y = s.y;` ranks differently from `y = c->y; s.y = y;`; a field read back after its store is forwarded.
- `cmp eax,esi` against a zero register instead of `test` → the result is stored in a variable first. Reverse (ours `xor ebp,ebp; cmp eax,ebp`) → a one-use local or counter living through a search pushes it; inline the argument, or search into a local then one `if (c != 0)`.
- `add r,-imm` on the dying operand, ours `lea r2,[r-imm]`. No lever: allocator's choice; `v -= c` emits `sub`.

## Constants and zeros in registers

- A literal stored from a register (`mov ebx,1; push ebx`, `mov [g],ebx`) → more references of the constant, or a variable assigned it in the block: the store in two arms (`if (a) g = 1; else if (b) g = 1;`), fields in both arms (also float `fld; fst`), the constant in each branch not once at the top. `ret = 1` in a common block becomes the literal.
- 0 in a callee-saved register only in ours → remove int-0 references: loop/memset/`= {0}` fills and zero declaration initializers do not join; `0.0f` members stay immediates; an int pad member stored 0 adds references.
- A zero register live from several `= 0` stores to a struct/array → `memset(&s, 0, sizeof s)` (`xor eax,eax` at the site); adjacent global zero stores → one memset.
- A zero register from the prologue → `int x = 0;` / `p = 0;` at the top, or the variable is read on a path skipping its assignments.
- Two registers for one constant used by two arrays → each array its own loop/memset; element stores share one.
- Constant/zero register on the wrong value → permute the first stores: `ret = 0;` before `again = 0;` gives the entry zero to the later; `best = 0` in the else arm of the if computing it (before it, the zero goes to the loop index).
- A flag or `= 0` default set too early outranks a constant → at the end of the arm needing it; a constant 1 in its own register → set the flag right before the loop clearing it; a flag losing to a parameter → its `= 0` in the test after the call.
- In a block guarded by `x == 0`, x replaces literal 0s and gains their references.
- `0.0f` stores take the register of the latest register variable set to 0 before; int 0 into memory takes the const-0 candidate. A zero register from the fourth vector store on → that member is an int.
- High halves of unsigned→float conversions share one const-0 candidate: which share one `xor r,r` shows statement order (a value living past them blocks it).
- `(b & 1) || (b & 0x10)` keeps immediates; `b & 0x11` hoists the constant.
- An address constant `&T[K]` in a register for two compares → `n = K+1; .. &T[n - 1]` (CSE); a literal address stays immediate.
- Constant 0 sharing the return register, constants loaded before pushes. No lever: declaration order, init placement, casts, wrappers.

## Loop values

- A counter in the wrong register or conflicting with address temps → `i = 0;` right before the loop, after invariants (`t = ..; i = 0;`), not at the top.
- A count assigned at the join behind a loop → count in another local, then `n = k;` after it.
- `i = min(n, lim);`, not `n = min(n, lim); i = n;` (ends n earlier).
- A bound loses a tie to the counter → a statement using the bound after the loop in both arms of the next if/else.
- A byte parameter widened into a callee-saved register before a loop → `int max = n;` right before it.
- A value first in every sum → a strength-reduced IV: `for (k = 0; k < 2; k++) { y = -0x100 * k; .. }`. No lever: `-(k<<8)`, a stepped y.
- A struct stride counts references: 0x3c4 (`lea; lea; shl; add`) reads the index 3 times, 0x3cc once.
- A dead read in the loop (`g = &tab[o->t];`, unused) can win a 2-point race (conflicting observations: dead reads are removed; try both).

## Scratch rotation out of step

- Judge a block only after the blocks before it match: one temp more or fewer, or a candidate replacing a temp (`size = n * 4; f(size)`), shifts all later.
- A load one step off with nothing visible before → a temp in ours but an allocated local in the original (e.g. a parameter set in the arm, one shared tail), or a missing temp before it.
- A block one step off → read a call argument through a table into a named local first, or name a pointer local before the call: no step.
- `kind = kinds[i]; k = 0;` shifts the rotation by one; reversed it moves an instruction.
- A `lea`-chain multiply (`c * 0x21c`) takes one pick with lowering temps, none when the address occurs twice (CSEs).
- Two argument `lea`s with swapped registers → the argument was a field set in the statement before the call (it takes eax).
- A call argument's `lea` in eax, ours the rover's → a variable assigned first in the block (`t = &T;`), not just before the call.
- A scratch swap is decided by priority, never preference, unless copied to a fixed register (idiv eax/edx, shift ecx, call result).
- Inline sum of two calls: the deeper argument tree goes first; the add uses the first result's register only when both are inline.
- Equal arm heads/tails are hoisted/cross-jumped only with the same scratch registers; a value live in eax at both first picks aligns them.
- A run of `x++` on memory: each RMW takes its register walking the block backward through ecx, esi, edi, ebx (busy skipped) → read statement order bottom-up; fix the neighbours, not the increment.
- `mov edi,[esi+N]; inc edi; mov [esi+N],edi` → `h->e++;` then `tab[h->e]`. No lever: `i = h->e + 1`.

## Spills, memory and calls

- A long function off in a later region → any extra block changes regions (label, `do {} while (0)` macro end, `continue`, `||` as nested ifs, a default in both else arms): find it; check `continue` edges and zero-init order.
- A reload before statements not using the value → a named local computed from it stood there.
- Reloaded in every arm where the original keeps it in some → move the def of the candidate cutting its piece (in each arm, before the uses in the reloading arm, after them elsewhere).
- Kept in scratch over short arms the original reloads → pull the next register-heavy statement into each arm.
- In scratch at a test after a loop, original callee-saved → the next statement as `do { } while (0)` / labelled, or the `break` as a `goto` past it.
- A local wholly in memory, no address taken → it lost a race; work on the candidates around it.
- Stored and reloaded everywhere → address-taken somewhere; find the `lea` and its call. An address-taken local reused for another value or counter (or loaded second in a compare) → a block local per role.
- `mov reg,[slot]` before every use with no store or call between, or load/inc/store instead of `inc [mem]` → `volatile`.
- A register read of another local's or a parameter's slot on one path → the variable was never assigned there; delete the assignment.
- A global copied to a local where the original reads it each time (`T[G].f`, `G++`, `head = head->next`, `while (g) { m = g; .. }`) → read the global: its own candidate, load scheduled at lower priority; a local re-assigned after stores is the tell (conflicting observations: a named copy folds away; try both).
- Kept in a register although a call wrote its memory → copy into a scalar after the call; an array element stays in memory.
- Ids read into `unsigned short` locals survive a following memset/`rep stosd`; int locals are re-read.
- Kept across a call where the original reloads, or reverse → the original's definition order (an object boundary for an unknown callee); match same-unit callees above first, drafts at the file end. A function's own locals count only for it.
- A callee-clobbered register live across a call in ours → load the value into a local before the call.
- A local's address passed as a pointer-typed parameter instead of an int changes allocation → keep `intptr_t` if that matches.

## Addressing and operand order

- `add eax,ecx; mov al,[eax]` or a dead `lea` beside a folded load → a record pointer local read at each use (`g = &T[i]; if (g->t == A || g->t == B)`); a field value local or the element written out folds the address.
- Two fields of one element via separate address temps → a pointer local (`w = &W[i]; f(w->x, w->p);`); with one named, read every field through it.
- `arr[i].f` → `[reg+abs]`; `e = &arr[i]` → `[reg+off]`; `&arr[i]` passed is materialised; `[esp+reg+const]` → `arr[i].f` at each use.
- `add eax,edx` then `[eax-0xc0+off]` → pointer to the end: `p = &a[n]; p[-1].f`.
- `lea edx,[eax+eax*8]; lea eax,[edx*4+X]; test eax,eax` → `(p = &T[i]) != 0 && f(p)`.
- `add r,edx; mov esi,r` instead of `lea esi,[ecx+edx]` → the expression at the field store too (`t = b + i; r->t = b + i;`).
- A row pointer `lea` after the tests → test the element in place, set the pointer inside the if.
- `[ebx+ecx+0x34]` from `*(int *)(i + 0x34 + base)`; a pointer local or typed field swaps base/index.
- Two named locals in a SIB or sum: the later-mentioned is first (base) → mention the other earlier (e.g. the counter in an earlier loop).
- Two loads through one pointer in a sum/subtraction: larger `id&3` of the address temp first; tie → larger offset.
- Term order in `arr[..] * S` sums follows `id(arr) + id(S)` and sets the strength reducer's lists → an `if (0) { S[a][c] = 0; .. }` mention block in front; other dead volume after the live code.
- `mov r,[o+N]; add ecx,r`, ours with the load as destination → `o->x + (o->w ? o->w : o->w)`; if that works, E is a CSE: find its second plain use.
- A copy of a parameter/pointer (`s = p; s->f`) gets late value numbers, flips add/SIB order → use p or cast at the use.
- Walk shifts without code: `p->f = p->f;` +3 (front only); `(float)(a / b)` on a float quotient +1; assignment in a test +1; `c ? n : 0` vs if/else ~9 fewer; separate x, y, z stores vs `a.z = a.y = a.x = 0` 2 fewer; min/max as `if` drops C1 temps.
- `p[0]+p[1]+p[2]` enters reversed in any spelling → `p[1] = p[1];` after `p = ..` moves one term earlier.
- In-place vs scratch-built destination → probe with `*(volatile int *)&v = ..`.

## Byte values

- A byte local is no candidate; a `char` local widens with `movsx` → read the field at each use.
- `movsx r,[m]; cmp r,K` vs `cmp byte [m],K` → an int local with a second reference (even one decided away).
- A byte temp needing a fourth byte register takes ebx from a long-lived zero; a byte flag outranks a pointer → no byte local (read via the record pointer; clear the flag at each failing site).
- With a byte value live and one byte register left, others get ebp/esi/edi, esi/edi to all but the first assigned → a long-lived uchar as the field at each use, or an int local only where needed.
- A constant in byte stores/compares is byte-flagged, ebx only (`mov ebx,2; cmp al,bl`) → split variables or immediates (own variable for an `arg = 2` passed by address).
- Byte loads in a value's range restrict it to non-byte registers.
- `mov bl,byte ptr [esp+N]` while the int use reloads → the 32-bit use through `unsigned char *p = &n`. No lever: copies, casts, K&R.
