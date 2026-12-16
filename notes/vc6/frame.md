# Stack frame

How VC6 sizes the frame and assigns locals to slots, and which source reproduces the layout.

## Layout model

- Locals in memory are listed by size ascending, then reference count descending (conflicting observations: count only, ties by creation order; try both); count ties go to the local that reached its count first in the walk.
- Each parameter owns its slot. Every other local, in list order, first tries the dead parameter slots (in parameter order), then joins the NEWEST lifetime-compatible slot (at most twice its size) or opens one.
- Frames over 0x80 bytes are then sorted by count*1000/size descending (a `char[3]` sorts denser than ints) with an unstable K&R quicksort (middle element to the left end, Lomuto on `dens > pivot`); the densest slot ends nearest esp.
- A slot's position is its OPENING member's list position: splitting a local per block lists it later, merging two lists it earlier.
- Declaration order, names and types do not enter (conflicting observations: ties moved with names and headers; try both; non-monotonic bisects are noise): a slot-order hunk is a count or list question.

## Reference counts and ties

- References are counted after allocation, before the late passes: one per operand, all blocks, no loop weight.
- Counted though merged or invisible later: a statement in both arms of a tail-merged if/else (2), identical loads heading both jcc successors, one store per loop exit edge of a register value (each `break` adds one), `x++` on a memory local (2), `return x` once per predecessor, a dead store kept as code (e.g. before a call).
- Not counted: `if (0)` and folded uses, a repeated identical init, `x = x`, dead stores before an overwrite or return.
- Equal-density slots swapped → a code-free reference (statement in both merged arms, split variable) or reordered init/reset stores (`a = b = 0` stores b first); check which slot a dead store hits before deleting it.
- Several `return v;` raise v's count; one at the end gives the same code at a lower count.
- Box variables pack by the store order of their fields, not declaration order.
- Equal records swapped → a block-scoped pair per path; at function scope the first-copied record goes nearest esp.
- Equal-size arrays follow a tie rule source changes rarely move.

## Shared slots and escaped locals

- Block locals of disjoint scopes share slots even when address-taken; function-scope arrays and escaped locals conflict with all and never share. Try block scoping first on any frame- or store-order hunk.
- Frame too big or slots shared in the original → escaped locals (records, buffers, out-params) in the block using them: a loop body, or a block around a late call.
- An escaped local conflicts with all locals living in its scope before its last call; close the block earlier to let another join.
- Disjoint-phase locals in crossed slots → ONE variable; a scalar reused across loops opens too early → one counter and bound per loop block.
- A count shared by several blocks → declare it in each block to pack with short-lived temps; per-case dummies (`int any;` per block) share one slot sorted last.
- One local per role (call in-value vs out-param, `f(gx, gz, &ox, &oz)`; no reused scratch vector) pairs slots as the original; it also changes FPU order.
- A value converted in place (`sum = f(sum)`) shares a slot; a second variable gets its own. Reusing one variable for an ftol result and a later delta saves 4 bytes.
- A zero store in the wrong local's slot → the init of another local of a later case.
- A dead `= 0` after a free plus a buffer-pointer slot → another long-lived local reused for the buffer.
- Two out-arrays in one slot with a hole → one array reused, sized slot+hole; a call result stored to an unread slot → a local whose address goes to a call in another arm.
- A loop counter stored after its loop → its name is reused as an out-argument elsewhere.
- One int slot for a pointer then an index → two typed locals usually compile the same; arrays alive in sequence → a union, alive together → two arrays.
- A strength-reduced IV in its dead base's slot follows the body's allocation: do not chase it with declarations.

## Dead parameter slots

- A local in a dead slot where the original gives it its own (or frame smaller in ours) → the parameter was still alive: assign the local before the parameter's last read, or add a dead `x = y = 0;` at the top before the first parameter test.
- The first list local with a compatible lifetime takes a dead parameter slot, so init order decides the taker; wrong ones → separate counters per loop and per-call expressions inside the arguments.
- An unused parameter reused as a variable keeps its slot; separate locals pack elsewhere. A pointer parameter reloaded and stored back → a copy `s = src;`.
- A loop-invariant factor computed inside a loop keeps the parameter alive across it; computed before, slots can share.
- `mov reg,[param slot]` with no store, or a parameter otherwise read narrower or not at all → an uninitialised local packed there (VC6 reloads its home at its first piece).
- A parameter reloaded from its slot on one path → that path has no assignment (if / else-if, no else); values set only on a hit, no init or `default:` → separate locals in the dead slot, and the parameter stops being a register candidate.
- A counter memory-homed in a dead parameter slot → its `= 0` stands early.
- `&param` passed with the wrong pointee type → an own local of the right type in the dead slot; `char buf[4]` to an `int *` / `float *` out → a local of that type.
- An `unsigned short` stored to a dead slot and reread with `and` → an `unsigned short` local plus a `g = ..; a = g;` read-back.

## Frame size, holes and record types

- `mov eax,N; call __chkstk` gives the real buffer size; `MAX_PATH` is 0x104, else 0x100. `char t[260]` gets an 8-aligned slot with a hole, `[256]` not; `char[0x11..0x14]` rounds to 8, `char t[3]` can be a 4-byte slot.
- 4/12/16-byte holes after float triples, 4 bytes short per vector, or 16 larger with one 4-byte slot on top → 4-float vector block locals (w unused), cast at calls, copied per field; settle sharing first.
- An untouched hole behind a local passed by address → the callee's whole record (`int arg[5]`, `struct { T t; char pad[N]; }`); check how many bytes the callee copies. Frame 8 bytes short with out-of-frame stores → an out-buffer too small.
- Consecutive slots plus a hole → an array with elements in registers; constant-index arrays keep the full slot, scalars would go to dead parameter slots.
- Two arrays plus a hole of their size → one array of twice the size; a buffer sharing a larger slot was bigger; a frame 4 bytes too large with arrays in place → the last array one element too big.
- Holes behind scalar pairs → 3-element arrays indexed by `type - base`; byte triples in one slot → `unsigned char rgb[3]`.
- Adjacent locals at equal density, related ids, or an unwritten field slot → one struct; buffers no declaration order places → records by address run (`struct { char a[0x200]; char b[0x100]; }`).
- Two byte locals and a gap → `struct { char, char, short }`. A 64-bit high half stored, never read → one `LARGE_INTEGER`; `*(int *)&f` adding a slot → `union { float f; int i; }`.
- Locals spilled after a `rep stosd` of -1 longer than used → members of ONE struct filled by memset.
- A 0x100-byte `sub esp` difference → wrong sprintf destination; read the `lea` into the push.
- Compiled size well below the original → a block-local array declared twice under one name (dead stores dropped); use one function-scope array.

## Locals kept in memory

- A spurious `volatile` that reproduces a store/reload → usually a plain block local or two reads of the global: ask which local is live from where.
- A dead-looking init or top constant store the original keeps → it reaches a use in the IL (paths never setting the local, a guard folded after liveness).
- A failure path reloading one slot for two variables → two locals unset there; drop the "default" assignment.
- A temp spilled and reloaded inside one expression → no named pointer locals: `&a->f[i]` at each use.
- `r > f()` spills r to a temp slot, `f() < r` not; a cast in both arms → compute it once into a local.
- A float copy kept in memory → `memcpy(&v2, &v, sizeof v2)` or `*(int *)&v2 = *(int *)&v`. No lever: `*&v2 = v`, a float pointer.
- A byte store then dword reload → a `char` local in memory; a masked dword reread → index by the value (`pal[c][k]`), not a precomputed `c * 4`.
- An fild temp in a variable's home → the variable stored for the fild.
- An initialised pointer stored right after the prologue → its declaration stands before the one that calls (`T *a = 0; U *b = f();`).
- A call result stored into an array slot before an early return → written into the element; the extra reference also orders the arrays.

## Inline asm

- Each asm block (macro, inlined `__asm` function) adds +2 per escaped local in scope, +1 per named local, +3 if both, in name order; move function-scope arrays into a block after the asm.
- `__asm { lbl: }` emits nothing but counts as an asm block and is a scheduling barrier; `__asm { }` and comment-only blocks count nothing; a `goto` to an asm label disables optimization.
- Equal-count tie of escaped locals → a label-only asm block after the last code reference of the local that must lead. A non-escaped slot short of weight → a phantom `{ int y; if (0) f(&y); __asm { lbl: } }` where the target slot's members are dead.
- Asm copies pair up only with each in its own block with fresh locals; name locals in the asm (`mov edi, n`) instead of macro temps; inlined `__asm` functions share one temp for equal arguments; macro temp declaration order decides stores and slots.
- A `rep stos` clear in `__asm` forces an ebp frame.
