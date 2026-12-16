# Loops

How VC6 shapes loops and which source form gives the original's loop code.

## Index loops vs pointer walks

- VC6 strength-reduces a plain index loop over the real element type into the walk itself, with the original's IV inits and saves; rewrite walks first, as shapes "ruled out" on byte-offset text often match afterwards.
- Pointer or byte-offset walk (`(int)p < END`, `p += 0x43`, `p[-10]`, `*p; p++`) or `dec; jne` vs index → `for (i = 0; i < n; i++) tab[i].f` over the record type; offsets past the record = next record. No lever: hand walks.
- A variable mirroring the index (`y += K`), a running coordinate in a slot with an init behind the guard, or a memory IV in the test → no variable: `base + i * K` at each use.
- A running `x -= s` where the original reduces → `x = K + r * s` each round; reverse, `lea r,[x+K]` / `add x,r` per row → `y += dy`.
- A pointer recomputed per pass → `p = base + i * k;` in the body, no `p += k`.
- `add ecx,edx; lea edi,[ecx+K]` folded in ours → `g->in[i]`, not a walked pointer.
- Not reduced: a stack array with < 2 uses per pass, a local struct's array not reached via a pointer (`T s, *ps = &s;`), a `short` callee parameter, a shift (`i << 7`; `i * 128` works).
- Index reduced in ours, plain in the original → a counter use like `(row != 0) + 2` as `if (row) t = 3; else t = 2;`.
- One byte-offset IV for two parallel arrays → two walks in the header (`for (i = 0, pp = a, sp = b; i < n; i++, pp++, sp++)`).
- Two arrays filled from one record → ONE loop over both; a table cleared by loop + memset in ours → the original's loop only (VC6 still emits `rep stosd`).
- `for (i = 0; i < 4; i++) a[i] = v - K;` → unrolled to in-place `add r,-K` + stores (written-out stores make a CSE temp); a -1 fill of 3 via a callee-saved register → element loop.
- `[esi-1]/[esi]/[esi+1]` → `p[k*3]`, `p[k*3+1]`, `p[k*3+2]`; `p += 3` does not centre the pointer.
- Constant first element folded before a walk → index loop over an initialised local array.
- `[base+0x100]` with `lea r,[eax+0x100]` → `dm = lim + 256; dm[k]`, never `lim[x + 256]`.
- Skip-loop address set after the `jne` → `while (pix[t + col + x] == key)`.
- `base - 4 + 4*i` for i = 1..n → `tab[i - 1]`. An offset computed once and used as `[o + base + field]` → keep it, as `i * sizeof(T)`.
- Constant trip with an absolute end compare → `do { ..; p += K; } while ((int)p < END);`.
- `mul 0xaaaaaaab; shr` → a counting loop turned into a trip count (`while (h >= 24) { h -= 24; y++; }`).
- Sin/cos of an index with `fld st(0)` / `fstp st(0)` → convert it once into a float local at the loop top.

## Strength-reduced base

- Each `iv op invariant` gets a temp at its LAST occurrence; families are walked pointer-derived first, then by last use; a later one becomes the base if its uses (reads + 1) are >= the leader's.
- Base on the wrong field → read `arr[i].f` at every use (no local, no `p = &arr[i]`), add a reference (test written twice) or move the field's last reference. Most-referenced wins (conflicting observations: the LAST referenced; try both).
- Every float read and a test VC6 later folds count; a named local hides reads; a field read after storing it counts only if stored from an expression, not a register local.
- A user pointer stepped in the `for` keeps the base regardless; `b[i].x` bases at the indexed field, `b++` at the last; `p = &a[k]` goes to the most-used member.
- Displacements off by 4 → a field written at each use bases on the SECOND address expression, `T *s = &b->a[j];` on the third; global-array index loops have 0.
- Base at a record's second field, no index spelling works → byte pointer at the field stepping `sizeof(T)`, record as `((T *)(p - 1))`; try `c = &tab[i]; c->f` first.
- Two base pointers → the second as its own `p = s - K;`. Base `y - c` where the image uses y → offsets as `i * K + c`.
- `b[i * 3]` reproduces loop registers that a counter or a hoisted `p = base + i*3` does not.
- `[base+index]`: a reduced index is the base, a byte offset the index; each pointer's first loop reverses them. Swapped → `a[i + 1]` on a zero-based loop, or other loops sharing the index; try all.
- A field store through a copy's destination → dependent fields as reads of stored ones (`r.b = r.a * 2`).

## Counters and latch

- Latch = body steps, then header increments left to right, each followed by IVs reduced from it → move a step into the header (`for (..; j++, p += k)`) for order or an IV register tie; `i++, v++` vs `v++, i++` sets load order and registers.
- The step block joins its first IL predecessor's region: `if (m) continue;` keeps the counter in one register; a body under `if (m == 0) {}` keeps it in memory with a back-edge reload. Or the continue path steps it.
- `lea r,[i+1]` spilled, counter not reduced → `i++` right after its last use (`f(i + 1); i++;`); `lea eax,[edi+1]; mov edi,eax; push eax` → `f(n++ + 1)`.
- `i` in a slot, `i + 1` in a register → `i` has another plain use.
- `dec; test; jne` (test kept) → `n--;` as a statement before the last body statement + `while (n != 0)`, or a step behind `n--` in the header; `for (..; n; n--)` and `while (--n != 0)` drop the test.
- `dec; jne` → a `for` whose counter is unused in the body; index = counter-1 → `for (n = N; n != 0; n--) { i = n - 1; }`.
- `cmp reg,K; jb` or an offset compare where the original has `dec; jne` → a `short` counter.
- `for (i--; i >= 0; i--)` gives `test; jl`, `i--; while (i >= 0)` `dec; js`, `while (m) { m >>= 1; n++; }` `shr; inc`.
- Counter in a register vs spilled → `left > 0` instead of `!= 0`.
- Decrement before a modulo with n in memory → guard on the global, `n--` first.
- Count in a register only in the loop → own local, `n = k;` after.
- A counter in another local's slot → its own variable with a disjoint life; a fresh one coalesces, one live elsewhere does not.
- Counter names create value numbers (`x + 1`) ranking later CSEs even in `dec` loops: rename or reuse them as a lever.
- A per-cell counter in memory where ours folds `2 * nx` per row → the step in both if/else arms, not after the join.

## Rotated vs top-tested

- `while (!c)`, `for (;;)`, `break` and a body `p++` rotate; `p++` in the for-update stays after the body.
- Top-tested with `jmp` back → `while (1) { if (!c) break; .. }` (up-counting: `k = 0; while (1) { if (k >= n) break; ..; k++; }`), a `while` with `&&`, or a `for` left by `goto`.
- End test at top, element test at bottom → `do { if (j >= n) break; .. } while (cond);`.
- Latch jumping to the second head test → the invariant flag as first term of the condition; `while (!own) { if (v == -1) break; }` → `while (!own && v != -1)`.
- Shared pump reached by `goto` → `while (flag && f())`, flag set in each arm.
- `continue` jumping behind the latch's reload → skip path in its own block: `o = f(); if (o) do {..} while ((o = g()) != 0);`.
- Outer test kept after an inner do/while → `i++; r = i < n ? &buf[i] : 0; } while (r && ..)`.
- A dead init kept in memory → the `for` repeats the outer guard (`if (*l) { for (it = *l; it; it = it->next) .. }`).
- `mov eax,[t]; lea ebx,[eax+K]` → `start = t; while (start + K > t)`; `end = t + K` loads into ebx.

## Search loops

- `goto` out, re-test or `if (p == end)` after → found flag (`found = 1; break; .. if (!found)`), costing no code; or `for` + `break` + test.
- No re-test, or `if (i < N)` after → found work inside the loop before `break`.
- Exhausted test at the top → `for (i = 0; ; i++) { if (i >= N) return 0; if (found) break; }`; `cmp i,N; jl` + second `xor eax,eax; ret` → `if (match) break;` then `if (i >= N) return 0;`.
- Bound tested at the bottom → `do { if (hit) break; p++; if (p >= end) return v; } while (1);`; unreduced → `while (i < n && a[i++] != x) ;`.
- Exhausted path threading to the return → a bound local `n` (not `t->n`), or `i = -1; .. { i = j; break; } if (i == -1)`.

## Preheader and init placement

- The preheader holds reduction inits in creation order, one tuple level per round (`i * c` before `base + that`); header `x += step` is a basic IV, `x + i * step` a round later. Read the original's preheader first.
- A setup statement before a `for` precedes its `k = 0`; write `k = 0;` first to clear earlier. A for-init behind `if (n > 0)` is stored behind it.
- Inits after the guard → `i = 0; if (n > 0) { do .. while (i < n); }`; `xor` before it → `if (n > 0) { while (i < n) .. }`; `j = 0` inside the guard → plain `for`.
- A counter initialised far above competes over the whole function → `i = 0;` alone right before its loop (early only if memory-homed); `xor` hoisted above an if/else → `k = 0` before the if.
- `k = 0` after the guard → no `k`: a product `u * d` reduced.
- A header-stepped user pointer is set before the rotated guard and interferes with the bound; it also makes a constant store precede the IV init copy (`for (; (int)p < (int)end; p++)`).
- `mov esi,eax` after the test of a list walk → `for (q = p; q; q = q->next)`.
- Parameter read from memory, then a register → set the row pointer in its own statement before the `for`.
- A loop pointer that should take a dead register → initialise it in each `for` of `if (c) for .. else for ..`.

## Row pointers and hoisted invariants

- A row pointer or row local assigned before the inner loop is always reduced and computed above the `n > 0` guard; `imul` per row behind the guard → address inline (`src[(y + i) * pitch + x + j]`).
- Two row pointers with one stride → `&v[r*w + k]` (named ones merge); one kept in a register → `r = &refs[i * m]` per pass; stepped mid-loop → step at the body end.
- Outer loop hoisting nothing → bounds read the field (`i < g->size`); a local `n` lets VC6 hoist. Count-down trip counters → bounds read in place.
- An inner stride or `lim - 1` recomputed per pass → a named bound set before the loop; VC6 never hoists such a CSE out of a later test.
- An invariant first statement of an inner body goes to the preheader behind `x = 0`.
- `imul` per row in the original, reduced in ours. No lever: removing locals, header forms, masking.

## Signed vs unsigned bounds

- `jl/jge` on a loop pointer = index loop or int cast; `jb/jae` = pointer compare.
- `jl` where ours has `jb` on an unsigned bound → `(int)` it; `i < strlen(s)` → `jb`, `(int)strlen` → `jl`, rerun each pass.
- Walk end compared signed → `(intptr_t)&p->f < (intptr_t)&tab[N].f`; `p < &tab[N]` costs more.
