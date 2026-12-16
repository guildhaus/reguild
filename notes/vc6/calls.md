# Calls and prototypes

How VC6 evaluates and pushes arguments, and how prototypes, parameter/return types and callee visibility change call sites.

## Argument order and pushes around branches
- VC6 hoists pushes common to all arms (equal leading pushes, same last argument) above the test and evaluates a ternary argument before any push.
- `push 1`/`push 0` per arm, per-arm pushes after shared ones, or a doubled call → the whole call in each (nested) if/else arm, not a ternary or flag argument.
- An identical call in both arms is hoisted by VC6; no named local needed.
- `add esp` of two calls merged where ours splits at a join → second call at the end of each arm; equal tails cross-jump with the pending `add esp`.
- Ternary argument held in a callee-saved register → int local set by if/else just before the call; the ternary into a local is forwarded (no change).
- Argument multiplier → `f(factor * 25)` with `factor = c ? 2 : 1`, or the whole amount as a local the statement before (conflicting observations: try both).
- Argument computation order, or a sum used in one arm only → named local (int or pointer) assigned in the statement before the call.
- `call __ftol` before the address pushes → conversion inside the argument list.
- Argument in eax instead of another register → through the result local: `t = x; t = f(t);`.
- One expression pushed several times from one register → written per argument (macro), CSE'd.
- `lea ebx,[eax+1]` vs `inc` on a pointer parameter → `f(p + 1)`, not `p++`. `p = buf + wsprintf(buf, ..)` keeps p in eax.

## Parameter widths and by-value arguments
- The prototype seen before the call decides widening; a redeclaration before the definition leaves earlier callers on the old one (C4028 warns). A prototype in scope beats a later K&R definition; K&R declaration + narrow prototype merge silently.
- Push without extension (`mov cl,al; push ecx`, bare `mov cx`, unmasked 16-bit) → that unit saw a `char`/`unsigned char`/`short`/`unsigned short` prototype; `movsx`/`movzx`/`and 0xff`/`and 0xffff`/`xor; mov ax` first → `int` or no prototype. Also for function pointers.
- `push 0xff` → `unsigned char` (`char` gives `push -1`); 16-bit argument arithmetic → `short` prototype; `mov dx,word` vs `mov edx,dword` → the argument's own width.
- Defining-unit callers push `movsx`-promoted ints to a short parameter → no prototype there (old-style definition, `T f();`).
- Body: dword load then `movsx` of a K&R `short` → parameter is `int`; callers zero-extending a word the body uses as 16 bits → `int`/`unsigned`; an int only stored to a byte field compiles like `unsigned char`.
- Narrow parameters stop strength reduction of `i * K + c` arguments in loops.
- `mov eax,[f]; push eax` of a float, no fld/fstp → float variable to a `float` prototype (`push 0x3e800000` = `0.25f`); float bits to an int writer → a float twin folded by /OPT:ICF, define it. Never int for a float parameter (conflicting observations: int/K&R also seen; try both). Unprototyped callees get double → cast pointer with `float` parameter.
- 64-bit value or constant pair pushed from registers → `__int64` set by halves in a `LARGE_INTEGER`/union; a plain `__int64` constant is two immediates.
- 4-byte struct by value → one dword push, even ahead of other arguments' FPU work; no cast.
- Thunk rewriting slots before `jmp` → narrow parameters passed to the same types (int gives a bare `jmp`); tail call rewriting only `[esp+4]` → second parameter passed unchanged; `mov ecx,[edx]; mov [esp+4],ecx; jmp` → `rec->id`, not `rec`.

## Return types
- `mov si,ax`, or `mov bx,ax; and ebx,0xffff` across the next call → the caller's unit declares an `unsigned short` return; result into an `int` local or inline in the compare (an `unsigned short` local gives `mov esi,eax`). A `(unsigned short)` cast of an int return gives `and esi,0xffff` or `mov ebx,eax` (conflicting observations: try both).
- `test al,al` and no `xor al,al` for `return 0` → `char` return; al passed on unmasked → `unsigned int` return.
- `test eax,eax; ja`/`jbe` after a call → unsigned (`size_t`) return tested `> 0`/`<= 0`.

## Argument counts, unprototyped declarations, varargs
- Larger `add esp,N` or an extra push → a missing argument; add it even if it reads worse.
- More pushes than read → call via a cast function-pointer type (still direct) or an extra unread parameter; callers disagreeing → a shorter twin folded by /OPT:ICF; mixed counts in one TU → `void f();`.
- A prototype's parameter count changes other functions' code; keep counts (`f();` if needed). `f()`, `f(void)` and full prototypes with equal pushes compile the same but move declaration tie-breaks.
- Swapped argument pair under a K&R/loose prototype → compare with a matched call of that callee.
- Different counts per call site, `mov reg,[r+4]; add r,4` → `va_start`/`va_arg` (ap folds to `[esp+x]`; a walk from `&n` is identical). `va_arg(ap, char)` → `(signed char)va_arg(ap, int)`.
- `void (*cb)()` slots accept anything silently; prototype a slot all callbacks share (unread trailing parameters). `return f;` warns C4550 → `return &f;`.

## Callee visibility, stubs, inline asm
- VC6 summarises callees defined above in the TU (side effects, global writes, registers); an unseen callee writes everything.
- Field/global reloaded after a leaf call → unit boundary or leaf below; reload in ours only → dead `if (0) g = 0;` in the leaf (bytes unchanged).
- Unused-result call missing in ours → the side-effect-free callee (`{}`, `return 0;`) is visible above; move it below (a prototype does not help).
- Stub called with excess pushes (`xor eax,eax; ret`), or one empty function for many → the unit's own stub, /OPT:ICF-folded, defined at the unit END with a prototype on top; defined above the caller it gives the tail-call parameter-store form.
- `__inline` with `__asm` inlines sometimes (conflicting observations: try both). `__asm emms` forces ebp, `#pragma intrinsic(_m_empty)` not. `[ebp+8]` operands → name the parameter.
- Extra `call __chkstk` → drop a source call duplicating the probe.

## CRT, headers, declaration errors
- `cmp [__mb_cur_max],1; jle` + `_pctype` → `<ctype.h>` `isdigit` etc.; `test byte [f+0xc],0x10` → `feof(f)` (0x20 `ferror`).
- Include CRT/windows headers rather than redeclaring or writing dllimport prototypes; windows.h changes no code.
- C2040 with identical signatures → a call before the prototype assumed `int f()`; declare above first use.
- "Conflicting types" for `void f(struct T *)` (tag in prototype scope) → file-scope `struct T;`.
