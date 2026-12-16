# Instruction order

How VC6 orders loads, stores, pushes and operands within a block, and which source form gives the original's order.

## Scheduling model

- Per region the ready node with the highest priority goes first: height*8192, +65536 for a load, an x87 store bonus; ties keep list order. Calls and jumps are barriers.
- A node overtakes an earlier one only when a later node in the SAME block depends on it → a hunk means another list order (tree, temp, assignment inside an expression), dependency edge or block extent.
- Regions end at a jump, label, switch or after 81 nodes (83 with entry/exit); a user label `l: ;` is one node and does not end one. Count the original's region from the last label.
- Memory operands conflict only on the same symbol with overlapping bytes; a store through a pointer local aliases all.
- One misplaced statement in a store block rotates every scratch register behind it → move statements singly. Users of one scratch register keep source order.
- An x87 op and an integer RMW of equal height keep IL order → move the other statement; an `fstp` beats an equal `mov` store.
- An absolute-address macro schedules unlike a named `extern`; a `volatile` read-only global moves whole schedules.
- Locals assigned before an `__asm` block are computed at function entry.

## Region cuts and no-code nodes

- A hunk one statement off at a cut → add or drop no-code nodes before it: parenthesised float products or member loads, `(x)` around a float RHS, `(float)` on a double expression, an assignment used as a value, a value copy (`a.y = f; a.y *= X;`, not `a.y = f * X;`); also fewer tuples before a push or dummy labels. Int parens and casts add none.
- A no-code x87 copy takes a cycle alone so an integer op or `add esp` pairs in; it stays live only when a store or `fld st(i)` reads it (`P.y = ((float)c);`, c double). Raise a chain by one: `((float)(a - b)) * k`.
- `(va_arg(ap, double))` adds a node; `(double)` and `* 1.0` do not; dropping `(float)` on a double stored to float (`d.y -= 60.0;`) frees stores.
- `fmul [const]` one integer instruction off → add or remove `(float)` around the float product (conflicting observations: try both).
- A store moved after an `fstp` → one more paren node in the first float chain (`x = ((a - b) * 0.5f);`); a float store sunk past pushes → `v.z = (s + z0);`; `fld/fstp` copy where ours uses `mov` → `g = (v->z);`.
- Paren counts also change later float sum ordering: recheck other sums.

## Stores and pushes around calls

- `add esp` follows its call, merges along straight runs into the LAST adjust and moves by cross-jumping; consecutive cdecl calls share one. A store stays before it when a later instruction redefines its register or the tail is shared.
- `call f; mov [g],r; L: add esp` → `if (t) { f(t); t = 0; } else g(x);`; a store before `add esp` with a label behind → write the code at each exit, not `goto`.
- One call's cleanup added into each arm's adjust → the call was at the head of both arms.
- An inner call as argument pops at once and is pushed between outer arguments; inner call then all pushes → its result into a local (pops merge).
- A call result stored and pushed after the next call → both calls into named locals in call order.
- A store with no later pointer load goes after the pushes; stores sunk behind pushes → compute arguments from the stored pointer; early argument setup → the store into the by-address array right before the call.
- `call _ftol` before a later argument load → conversion in another block (single-use `(int)` sinks into the call); constant pushed after `_ftol` → a named int assigned before.
- One sum inline in the arguments rotating scratch registers → a local first.
- `f(a) - f(b)` evaluates b first → locals, `second + first`. In a comparison the heavier operand calls first, then first reference (`T *b = 0;` can swap); sides only swap the `cmp`.
- `x->f += call()` computes the lvalue address before the call. `add esp,8; fstp [esp]` → `a = fmod(a, ..); f(a)`.
- A same-unit trivial call sinks to its use; only a call through a local function pointer stays.
- 64-bit constant argument in registers before a branch → a `LARGE_INTEGER`-like union set by halves; `__int64` gives `push 0; push K`.

## Hoisted or late loads

- A load through a non-parameter pointer waits for earlier stores to address-taken locals already passed to a call (function scope: every block; block local: from its own call) → declare filled-and-sent records in the innermost block that fills and sends them (in a loop, a block around just those statements). Try first.
- A block-local record aliases only pointers assigned INSIDE its scope → open it right before that pointer's fetch. An address-taken scalar reloaded after a pointer store → its own local in a block after the fetch (before `#pragma optimize("a")`).
- A load or push too early → the assignment inside the consumer (`f(v = e)`, `(d = k - f) * t`).
- Pointer before a test, field after → a pointer local before the `if`, read twice; ours loads first → no copy local, read the array at each use.
- `type = o->type; switch (type)` loads early, `switch (o->type)` late. A parameter load at a block head → `g = &ev->sub;` at the block top.
- `va_arg` before a call, used after → that order; the load is forwarded, the ap step stays.
- A value assigned after a block copy loads first; assign it last for the copies to take esi.
- Named sub-result locals before float work move integer index code ahead; float results as members of one local make reads wait for all member stores so integer ops fill the gap.
- A compare hoisted above stores → one store via a copy pointer (`t1 = t + 1; t1->f = x;`).
- A statement's repeated loads go to its head, before the store address → `x = base; x += expr;`.
- Reloads of pieces split at a call go to the call block's end in piece-id order, hoisted behind the call; a later reference there starts the piece. Ids come from a LIFO stack by FIRST ASSIGNMENT: a dead first assignment or chained inits permute them.

## Reloads and CSE

- Field loads are CSE'd across stores to other fields of the base; a reload in the original → `*(volatile T *)&p->f`; a field kept across a same-pointer store → read into a local first.
- Reloads after stores and calls → the expression at each use (a local hides them); a value recomputed inside an if → write it again, re-test in an else-if.
- A field reloaded where ours forwards → a CSE-time join that vanishes later (`x = 0;` then a decided `if (!x) return;`).
- A callee defined above has a summary (pointer-parameter escapes, globals written, pointer writes, dead code included); unknown callees do everything. A global survives in a register unless written, stored through a pointer or called out; a pointer-loaded value only if no global is written.
- A parameter escapes when passed on to an unknown or escaping function, stored, returned or cast to a stored integer; `(int)&local` always escapes.
- Two globals reloaded in the wrong order → first-mention order; a dead `if (0) g = 0;` moves it.
- Destination parameter reloaded after each store → `d = dst;`; `a->n = n; f(a->n)` forwards, `f(n)` reloads. A pointer copied from a parameter gets a late id → write through the parameter.
- A sum computed once → assign it inside the test (`if (y < (b = o->y + o->h) - k)`); assigning in the SECOND use fixes a CSE's operand order (`x > a - (s = t->size) - 2`).
- `x - 1` and `x - 1u` do not CSE; `a[i] = a[i];` adds an index occurrence, no code; `x->f++; if (x->f > K)` and a copy local give different temps.
- `lea eax,[ecx+edx]` clamped sum → `r = a + b >= K ? K : a + b;`; `mov edx,[o+W]; add ecx,edx` → `id = o->x + o->w;`, not `+=`.
- `mov ecx,eax; add ecx,ebx; mov cl,[ecx]` → `g = &T[id]` with `g->type` at every test; a table store that must kill all → `ap = g->args; ap[n] = v;` at each store.
- A dead `lea` → a store written twice. A kept dead store → write it via the array (`a[n].f = -1`); via a record pointer it drops.
- Two stores to one field → the first volatile; two `or` on a byte folded in ours → a byte store between (a bitfield struct folds).
- `& ~3` gives `and al,-4`, `& 0xfc` `and eax,0xfc`; `(d << 3) + (d << 2) + d` reads a volatile thrice, `d * 13` once; a global zeroed before a counting loop → count in the global.
- `mov eax,[mem]` + `test ax` on a 16-bit field where ours uses `mov ax`. No lever found.

## Store order in fills and records

- Chained `a = b = c = 0` is one tree storing right to left → separate stores, then permute. Initialised declarations store in declaration order ahead of a `T rec = {0}` tail; include them in order trials.
- A store whose scratch register is reused later goes early; others keep source order. Constants fill stall slots in list order, which picks scratch registers → move them behind loaded values, last if the original issues them last.
- Around `rep stosd`, equal stores keep source order: zeros, computed values, memset. `mov ecx,N; xor eax,eax` order → one memset + return after the if/else; a load above it → eax/ecx/edx rotation one statement off; `mov [s],0` after it → the `= 0` stood before the memset.
- A record offset CSE before a `rep stosd` → a pointer taken before the fill plus a use spelled `arr[i]`; a byte-offset IV after one → the loop also zeroed a second int array.
- A function-scope field-value block delays the next pointer load until its stores; block-scoped, the load passes them. Loads from escaped vectors interleave a fill's stores.
- Argument-load registers follow the field store order; keep it in every copy. Bitfield stores sink behind plain ones; write defaults in field order.
- 64-bit halves → the original's store order; a 64-bit global copied by halves loads the high word before a memset (whole: both after, only if volatile).
- One value stored to two fields after the others → read it into a local first; a time copy stored late → write it last.
- 3-int copy trailing the next `lea` → element loop or struct copy; two-float record vs per-field copy → spell what neighbours reload.
- Inline `strcpy` of a literal interleaves member stores in source order: move it (hand byte loops were `strcpy`). Reversed setup `mov edi; lea esi; mov ecx` → the copy was at the top of both arms of the next if.
- `for (i = 0, n = 0;)` zeroes i first, `n = 0; for (i = 0;)` n first; `i = 0;` early with `for (; ..)` puts the `xor` early. Loop registers off above a store run → permute the stores after the loop.
- No permutation fits → fields into locals first, or the statement in both arms of the preceding if/else (VC6 hoists the common head; also for operand-only differences).
- Unsigned→float: dword stores go early, `fild qword` keeps x87 order and gives statement order. `fild [tmp]; fld st(2); fstp [v]` during field stores → a float temp first.

## Operand order

- Commutative operands (SIB, `add a,b`, `imul`) sort by symbol keys: CSE temp `(id << 6) & 0xffff`, global `id << 5` by first use, locals by first reference incl. initialised declarations; ties keep source order. Only IL volume or first references move them, not casts or parens.
- Ids shift with statements before the last id-sorted one (+1 each, +4 via double, dead `if (0)` blocks; dead stores none); removing an early use shifts later local ids (keep a dead store). A dead store or declaration swap at the top flips `[a+b]`.
- SIB: larger `id & 0x3ff` first → respell constants as sources (`n[0] * sizeof(T)`), `i << 2` vs `i * 4`, loops sharing an index, an unrelated local's signedness, dead loads. Against an IV its id rules, set by C1 tuple counts before the function.
- Two field loads of one pointer swapped → `id & 3` of the address temps: vary the distinct expressions between first uses; a field address reused later is created later. No lever: casts, parens, `+0`, declaration order.
- A shared value-numbered field load sorted wrong → `(&p->a)[v - v][i]`. A global struct field takes two ids, `G.v[1]` one.
- Order moved only by the accessed field → `p = &arr[k]; p->x` right before the use (also dot-product terms); flipped by far-above field stores → write those via the table (`T[id].f = 1`).
- x87 local-first vs global-first follows locals' first-occurrence counts (ints count; parameters, globals not). `(double)` on one operand of a float difference reorders the enclosing product.
- `fld K; fdiv b; fmul a` → `(a * K) / b` (`a * K / b` becomes `K / b * a`): group sub-products. No lever: `-`/`+` chains, reassociated.
- `call f; fmul K; fcomp [p]` before `add esp` → `half = f(c) * 0.5f; if (v < half ..)`.
- Int sum factored (`888 - (R*10 + G)*10 - B`) → an `unsigned` destination; casts or `u` inside do not help.
- `==` between fields loads its first operand first; a cast on one side reorders loads; `test` loads swapped under every order → the types differ (try the wider field).
- Three sum terms in an impossible order → one object (`pal[3][256]`). Inner and row IVs reversed → name the shared base (`tl = &v[r*w + k]; tr = tl + 1;`).
- `p += K; s += K;` keeps two IVs, the other order folds p; with two counters the reduced pointer belongs to the one set first; an eliminated index → no named element local (`c = p->a[i]` + `g(i)` keeps i). `i = (s + i) % N` lea order → which is defined first in the body.
- Subtrahend loaded first in `(b - a) / 2` → only `-(a - b) / 2` changed it.
