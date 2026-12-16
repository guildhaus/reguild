# Floating point

How VC6 allocates, orders, folds, converts and compares x87 values.

## x87 stack model: kept on the FPU vs stored
- Candidates: scalar float/double locals, each field of local structs/arrays, CSE temps, taken block by block in definition order; all else is memory between statements.
- Savings × (1 << loop depth): float def +2, use 0, dying `fld` +1; double +4/+1/+2; -1 per edge live across; ≤ 0 → memory. A float set before a loop, read in it → `double` to keep it.
- A slot needs a live range nesting with all placed ones (born later ⇒ dies no later, depth ≤ 8), else split; split float pieces get no stack outside loops. Loop-carried floats sit in init order.
- A float constant is a candidate only at weighted count ≥ 2, split at calls (shifts reload order); float `= 0` stores are immediates unless an int zero has a register.
- No zero-code construct (labels, empty arms, `__assume`, `do ; while (0)`) makes a block; `__asm` wrecks the function's allocation.
- In memory where ours stays on the FPU → `volatile` local or field (union `{ volatile float a; float b; }`). sin/cos/atan2 inline; results kept while stored → `double` locals.
- Reloaded from a spill slot where ours keeps it → no named float, compute in place (long-expression spills are compiler temps).
- One temp stored, one kept → fields of one vector local; a second scale by `fst; fmul st,st(2)`, a call result in a sum, pop order around sqrt → own float local.
- Value kept twice (argument slot, own dword) → product rewritten at the second use.
- `fst` with a later store, store-then-reload, `fstp [a]; fxch; fstp [b]; fld [a]` → copy statement `v.x = t * d.x; v.x = v.x + o.x;` with `o` zero (not `* 0.0`); one statement folds it.
- `fild; fst [f]; fmul` → `p = k * (f = (float)x) + p;`; `fst x; fstp [p->x]` → `p->x = (x = e);`; `fld st(0); fstp` → `(c = cos(t))`; `fst [d]; fcomp lim` → `if ((d = len) > lim)`.
- A dying value pops after its store; a result over a dying slot pops (`fmulp`). `fld st(0); fmulp` without `fstp st(0)` → `d = expr; m->f = d;`, dying term first.
- Extra `fstp` of a dropped return → float callee.
- Implicit double→float store waits behind the next call's pushes; explicit `(float)(..)` stores at once (moves an early/late `fstp`).
- Float test stored before branching → `b = x < 0.0f;`.
- `fld [home]; fsqrt` after a max loop → root of the last value.
- Only reload order differs → dead initializer (`int n = 0;`; webs by first assignment, named locals low records, forwarded temps high), then constant spelling (`2`/`2.0f`/`2.0`, `0`/`0.0f`) adding or removing a candidate.
- Regions cut by tuple count: parenthesised float expressions add a no-code node (`o = E; o /= c;` none); outer parens on a divisor change code. `2 * x` and `x + x` both `fadd st,st`, different heights.

## Operand order
- C2 sorts commutative operands by descending `height<<24 | nodes<<16 | hash`, constants last; temp hash `(id << 6) & 0xffff`, symbol hash `((id & 0x7ff) << 5) ^ (id >> 11)` (period 0x400); ids by first reference, parameters reverse.
- Ids move with statements, dead `if (0)` bodies, dead stores, extra locals; not casts, parentheses, `++` forms, `= 0` inits, switches.
- Unparenthesised products order by class (ternary temp, pointer field, globals, locals, constant); two globals: later-met first, so the first product decides the rest.
- Of two named locals the later-assigned loads first; CSE temps rank above named locals → local first in the image: the original repeated the expression; reverse: a named local.
- A parenthesised product operand loads first (`(p->a) * q->m` → `fld p->a`), even against deeper chains; swaps alone do nothing.
- `fld a; fadd b` order nothing moves → parens or `(float)`/`(double)` casts on single operands, a dead store (`a = 0.0f;`), or a dead full-expression store before a constant one; search subsets jointly.
- Zero index `(&p->f)[i - i][k]` gives a load its own value number and flips it (`v * 0` folds too early).
- `fld st(1); fmul [m]` vs `fld [m]; fmul st,st(2)` → `a = f; a *= m;` (≠ `a = m * f`) or a parenthesised member. `x += (m)` → `fld m; faddp`; `x += m` → `fadd [m]` + fxch.
- Field loaded once for many uses → named locals per term in load order; statement order from `fild`/`fmul` order.

## Association, factoring, folding
- VC6 reorders flat add chains, factors `a*K + b*K`, moves literals last and distributes `(a - b) * K` per use; parenthesised groups stay → nest as the image (`(((S*a)*b)*c)*0.5f`) or split (`r = A + B; r += C;`).
- Shared factor kept on the stack, or a common head hoisted above a branch → parenthesise as the original (`(f * a + A) + S`).
- `fild; fmul const; fimul` → `(a * 0.01) * b`; unparenthesised becomes `a * b * 0.01`.
- `x*c*c`, `d*0.01f*0.5f`, `x * 1.0f`, `* 2` fold → split, `(float)(..)` barrier, or the constant via a variable (`fmul [1.0]`).
- `(float)rand() / RAND_MAX * j * 2` keeps both constants; `rand() * (1.0f / RAND_MAX)` folds them.
- Determinant-like formulas → macros with parenthesised parameters.
- Squares one by one → one reused temp (`s = x*x; x = ..; s += x*x;`); `sqrt((double)..)` changes square order.
- `fchs; faddp` → `(float)a + (-b)`; `a + -b` gives `fsub`.
- `neg; fild; fmul; fadd 1.0` → product converted to float (double `-r * 0.01 + 1.0` → `fsubr`); `fld 1.0; fsub st,st(1)` → `f = t / m; f = 1.0f - f;`.

## Division and reciprocals
- `fld a; fmul K; fdiv b` → `(a * K) / b`; `1.0f / x * p` folds to `p / x` unless parenthesised.
- `fdivr; fstp r; fstp st(0)` → `r = a * b; r /= c;` (one statement: `fdivp`); same for `s = sqrt(..); s *= 0.001;`.
- Float divisions by one value (or beside `1.0f / b`) share a reciprocal → a kept `fdiv` as `(double)a / (float)b`. Invariant divisors get `fdivr [1.0]` hoisted; `x / 60.0f` → `fmul` only for a double divisor.
- Reciprocal in its own slot, loaded first → `1.0f / f` at each use, not a local.
- `fdivr` → `a / (p->d)`; `fild a; fild b; fdivp` → `(double)a / (double)b` (`(float)a / b` gives `fidiv`).

## Conversions and int operands
- `fiadd`/`fisub`/`fimul`/`fidiv` → int memory operand in a float expression (`(float)a + b`, `f * r->n`); `(float)cnt * p * 0.01f` → `fild; fimul; fmul`; `imul` → all int.
- `fild; fmulp` vs `fimul` → `(float)` barrier on the double product, `a * (float)(b * 0.01)` (no code).
- Ints convert where they stand in the tree → float part grouped, int sum last (`(float)(x * 0.5) + (g * 3 + K)` → `fiadd`; double spelling `fild`s first).
- `fisubr`/`fsubrp` on a last use → subtraction in double `x - (double)h`.
- Int converted via a frame slot → int local converted at use; `fild` kept in a slot → int used twice; `(float)p / log10(p)` converts twice.
- `mov [esp+4],0; fild QWORD`, `fidiv` with a dead zero store → `unsigned int`.
- `(int)(double)i` folds; `(int)(double)(float)i` keeps `fild` + `_ftol`; one `_ftol` for both arms → `(int)(c ? a : b)`.
- `cmp` before `mov` after `_ftol` → `if ((int)x > 1) n = (int)x; else n = 1;`.
- `fld DWORD [tab+eax*4]` → float array.

## Constants, compares, clamps
- QWORD (`fmul qword`) → unsuffixed/double literal; DWORD → `0.25f` with the whole expression float (`fcomp [0.0]` → `e > 0.0f`). Check .rdata sizes; all zeros fold to one; a compared double in data is a pooled literal.
- Flags: `<` `test ah,5; jp`; `!(<)` `jnp`; `>=` `and eax,0x100; jne`; `>` `and eax,0x4100; jne`; `!(>)` same `je`; `<=` `test ah,0x41; jp`. VC6 varies them too.
- `fcom [c]` → constant right; `fld c; fcomp st(1)` → constant first; `fld st(0); fcomp` → `if ((g = f()) < b)` (split: `fcom`).
- FPU min/max, re-evaluating clamps → windows.h `min(max(lo, x), hi)`, try all orders and nestings. `max(r, d)` → `fcom [d]`, `max(d, r)` → `fld d; fcomp st(1)`; `if (!(z0 < v)) z0 = v;` copies by `mov`.
- QWORD `fcomp`, DWORD store → double clamp constants; st(0) kept through a floor → `p = max(0.01, p);`.
- Clamp whose constant path runs into the next compare. No lever: VC6 threads it.

## Float copies through integer registers
- Floats and float constants move by integer `mov` → int locals, `*(int *)&f` copies, raw-bit int arguments are plain float code.
- Dword element copy where floats go via the FPU → int bits (union with the vector).
- `fld [m]; fstp [x]` where ours uses `mov` → `v.x = (p->x);` (offset 0: `(p->x + 0.0f)`); also follows register pressure.
- Global float copied by integer `mov` → copy after a value it cannot nest with (next atan2).
- `G2 = G1` forwarded → copy via `*(int *)&` views; same-valued fields summed apart → assign each from the expression; integer copy of a float field → `memcpy(&a, &b, 4)` or int view.
- fld/fstp stores between pushes → comma macro argument `((v).x = a, (v).y = b, &(v))`.
