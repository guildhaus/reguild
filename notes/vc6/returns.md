# Returns, epilogues and tails

How VC6 places callee-saved pushes, shares and cross-jumps return blocks and epilogues, and emits tail calls.

## Pushes on the wrong side of an early exit

Guards `if (..) return K;` plus ONE final return shrink-wrap the callee-saved pushes behind the guards; any other `return` in a branch or loop puts them back at entry. Works both ways.
- Pushes at entry, one return block at the end → one result variable: `r = 0; if (ok) {..} return r;`. Partly shrink-wrapped (one push before the guard) → guard, every result assigned to `ret`, one `return ret;`.
- Pops scheduled before the final `if` tail → VC6 sinks restores unless the tail is on two paths: give one branch its own tail copy + `return;`.
- `pop` between `test eax,eax` and `je` after a join → test and success code in each arm (`if (t) { step(t); return 1; }`), `return 0;` after.
- Failure constant among the pops, early returns jumping to the success pops → success return finished first: `do { ..; if (r == ERR) break; if (r == 0) continue; ok; return s; } while (++i < N);`.

## Result in a register vs constant returns

A constant-0 return is always `xor eax,eax`; a returned variable folds to a constant only when one definition reaches the return.
- `xor edi,edi` in the prologue, failure `mov eax,edi` → `ret = 0;` at top, failures `goto done;`, `ret = 1;` after the work, `done: return ret;`.
- `mov eax,K` in the prologue, failures `mov eax,K2` before the shared pops → `int r = K;`, `else r = K2;` per failing if, one `return r;`.
- `xor esi,esi` .. `mov eax,esi`, `or eax,-1` on failure → `int ret = 0; .. else ret = -1; return ret;` (the zero is reused for zero arguments/stores); early `return -1`s give `xor eax,eax`.
- `xor bl,bl` at entry, failures `mov al,bl` → nested ifs setting `ok = 1`, one `return ok;`. `xor al,al` early → `char ret = 0; if (..) {..; ret = 1;} return ret;`.
- Result reloaded from its slot at a failure return (ours `xor eax,eax` + epilogue) → the failure falls through to the final `return f;` (nested ifs, no early return, no goto). Slot read on one path, `xor eax,eax` on another → the variable is unset on the first path.
- `mov eax,reg` in the zero arm of `if (ret) .. else ..` → one `return ret;` after the if (duplicated into both arms before allocation); `return ret` written in the zero arm folds to `xor`.
- A constant-1 register per arm, or a changed push/pop order → `ret = 1;` in each arm, not once at the join.
- Shared `return 0` with one `je` past its `xor` → that exit returns the call's result: `r = f(); if (r) {..} return r;`.
- `test X,X; je <exit>` with no `xor eax,eax` in an int function → a bare `return;`.
- `test/je/mov eax,1` (ours `neg/sbb/neg`) → `if (f(x)) return 1;`. `setne; lea [eax+eax+1]` → `(c != 0) * 2 + 1`.
- Returned with a re-read (`movsx eax,[esi+t]`) → paths join before one `return t[k];`. Separate return loads per arm → `if (c) *o = 2; else *o = 0; return 1;` (two `return 1;` merge them).

## Shared vs separate exit blocks

`return` is `eax = ..; jmp Lexit`; the epilogue is copied into short predecessors only after layout and tail merging. VC6 also duplicates a short join tail (store, call + epilogue, `memset; return`) into each predecessor: a per-arm copy can be ONE statement after the join.
- Cleanup copied per exit vs one cleanup block → cleanup written at every exit (VC6 cross-jumps them; extra references re-rank registers), or `goto fail;` to one cleanup before the success return (conflicting observations: try both; a real shared tail stays a goto).
- Flat `if (..) return 0;` guards copy the epilogue per site; nested ifs / `if (a && b) {..}` + one `return 0;` share one; `goto none; .. none: return 0;` puts one out of line at the end.
- One failure block inline at the LAST failing test → each step under `if (!ret) {..}`, `else ret = -1;`, then `if (!ret) {success} return ret;`. No lever: `goto fail`.
- Allocation chain, cleanup inline after the last test → `ok = 0; a = alloc; if (a) { b = alloc; if (b) ok = 1; } if (!ok) { cleanup; return 0; }`.
- Success return out of line at the end → `if (a && b) ok = 1; if (!ok) {reset; return 0;} return 1;` or a plain goto-fail chain.
- One failure block after the success epilogue → `if (a() && b()) { ..; return x; } return -1;`.
- Failure block + epilogue per step, ours one tail → duplicate the success return: `if (full) { steps; return 1; } steps2; return 1;`.
- Shared `return 0` in the middle, success last → `if (..) return 0;` per step, the chain ending `else return 0;`, success after it. Out-of-line `xor eax,eax` at the end → `if (x) { ..; return r; } return 0;`.
- In-loop exit: jcc to the final epilogue = `break` + one return after the loop; its own `mov eax,reg; pop..; ret` = an in-loop `return`.
- Found/not-found exits with own epilogues → `ok = 0; for (;;) { if (found) { ..; ok = 1; break; } .. } if (!ok) { err; return 0; } ..; return 1;`.
- Return block copied into one arm with its own `add esp` → no `f(); return;` in that arm; fall to the one final call.
- Failure jumps to the FIRST step's epilogue copy → end with `w(..); return 1;`, not `return w(..) > 0;`.
- Cleanup `return 0` paths differ → `p = 0;` + `if (p) {..}` + one `return p;` (the decided test leaves no code but keeps the layout).

## Which cross-jumped tail survives

Cross-jump merger: each `jmp L` is matched against the code falling into L, up to 30 instructions back (stopping at a jcc), any size; so the block falling into Lexit absorbs the equal endings of all returns.
Pair merger: two jmps to one label, matched backward (a local's `lea` by symbol). A copy entered only by jumps merges at any size and is deleted; two fall-through copies merge only at an equal run of about 20-22 bytes; after one long merge the anchor absorbs every later jmp to it.
Pair order: retargeted `break` jmps first, if/else join jmps next (both source order), `continue` jmps last in reverse; the first is the anchor kept, and of two tails merged into a third the last joining is kept. So a tail merges into the FIRST identical copy; to keep the last, move the exit test (e.g. into the `while` condition) or end a case with `break`, not `return`.
- The kept copy is the last return jmp in block order → put the arm whose tail must survive LAST in the text (conflicting observations: try both).
- `break` vs `return` per exit decides which copies merge → run a 2^n round over the exits.
- Shared tail off in detail, merged early, or the wrong exit owning the final epilogue → sweep how many trailing statements each branch writes itself (0, 1, 2, ..; after an else-if chain possibly all).
- A value in a register on one path into a shared tail, reloaded on the other → the statement written in BOTH arms; the first copy's temporaries advance the scratch rotation in the second, then it is cross-jumped away.
- A store before a call's `add esp` with a label right behind → two cross-jumped copies in the source.
- One register for a value stored at every exit → arms set only what differs and fall into one `store; return;`. Three copies of a final store + epilogue → one final statement after a fallback that reassigns the variable.
- Identical exits keeping separate epilogues → each uses its own block-local buffer of a different size (same-size buffers share a slot and merge).
- `if (n < 3) return 0;` (fall-through) keeps its own epilogue; `if (n >= 3) {..} return 0;` makes it a jump target folded into an earlier `return 0`; likewise write the last failure as `else return 0;` of the success arm.
- Every `return 0` merged where the original keeps one per test → one too many in an else-if chain: `else return 0;` → `else id = -1;` threaded into the later test.
- `return <const>` merged into an earlier equal block → change the flow graph elsewhere (e.g. loop exit form). No lever: if polarity, braces, else, loop keyword, reorder.
- Original keeps the last arm's tail, ours the first → arms without `return;`, one `return;` after the chain.
- A later exit jumping into an early guard's `free; return`, or a guard's `return 1` with its own epilogue where the original jumps to a later copy → the late exit as the else arm / work in the if, return in the else.
- A failure path cross-jumped whole → swap the arms (`if (ok) { ..; return; }` then failure), or let it return itself (`if (!x) return -7; y = 1; return 0;`), tails written out, no goto.
- A later exit cross-jumping into the wrong of two identical `x = K; return` copies → each copy at its own site, not nested into one final store.
- An arm jumping past the shared store → that arm does the store itself and `goto`s past it.
- A tail cross-jumped into a sibling arm's equal tail → an unused label at the arm's end (`p = 0; done:;`). No lever: empty do-while, `while (0);`, empty if, self-assignment.
- `jmp` to a shared end check where ours threads into a return copy → a no-code statement between (recompute an available value, `end = base + K;`). No lever: empty block, label, dead local, `+= 0`.
- A loop's join block (zero register re-made at body end) → empty `do { } while (0);` as the last body statement.
- An instruction hoisted above `test; je` into both successors (`push 1`) → write the inner failure arm out in full. A failure-first test (`if (q == 0) { load; fail; return; } load; ..`) hoists the equal first load and cross-jumps the failure tail.
- `jne` into the second copy of a block → the block written after each lookup.

## Return block order

The walk follows each test's jump edge first, so that arm finishes first and is laid out LAST, right before the epilogue. `if (ok) { body; return 1; } return 0;` puts `return 0` last; `if (!ok) return 0;` puts it inline.
- Wrong return block before the epilogue → change the flow graph: swap arms + condition, `||` guard, nesting, goto test. No lever: text order, labels.
- `a || b || c`: swapping arms does nothing → a flag first (`if (a || b) m = 1; if (m) {..}`). A cancel kept inline behind an `||` guard → flag by if/else, then `if (flag) {..; return;}`.
- `jne ret; jmp into next test` behind `a == K && (..)` → `if (a != K || ..) { rest }`, not `if (..) return;`.
- A do-while exit arm laid after other out-of-line blocks → `r = 2; continue;` instead of `break;`.
- `cmp eax,imm; jne next` with empty fall-through, dropped in ours → No lever: empty if, self-assignment, empty asm.

## Switch exits

- Case tail kept at the wrong site, exits cross-jumped the wrong way → turn ONE case's `return;` into `break;` to the empty end after the switch; measure each, all at once is usually worse. Only if nothing follows the switch.
- `continue` instead of `break` (or `if {A} else {B} break;`) in a switch inside a loop changes which copy survives.
- Cases ending `X(); tail(); return;` vs the original's `pop..; jmp tail` per case → cases `break`, the tail call once after the switch.
- A case freeing, then `case -2: case -1:` freeing again → fall-through into the shared free.
- An arm with its own `free(ev); return;` before a `break` to the shared free → drop it; conversely a closing call falling into the free → free in place (conflicting observations: try both).
- No-work path of a case jumping past the next case → `stage++; return;` in the case and a `case 0:` with the same lines before the next case.
- Early `xor eax,eax` before the dispatch → `r = 0; switch (k) { case X: r = f(); break; } return r;`. `break` per case + `default: return 0;` + one `return 1` gives immediate stores; `return 1` per case does not.

## Tail calls and return types

- `jmp f` tail call missing (ours `call; add esp; ret`) → needs callee argument count = caller parameter count, the callee defined above, and every argument in a scratch register (a callee-saved one blocks it): allocation, not spelling. Arguments equal to incoming parameters stay in place; others go over parameter slots (`mov [esp+4],edx; jmp`).
- A lone `jmp f` → `return f(args);` (also a void tail call).
- eax untouched after a final call → with no `return`, eax keeps that call's value: returns it, or is `void`. Results on some paths only, leftover eax (call, idiv quotient) elsewhere → `void`. `return g(..);` in an int function and `return 0;` whose callers ignore eax compile like the void forms.
- `mov al,..` result → `char` return. A char result passed on unwidened (no `movsx`) → the caller returns `char` too.
