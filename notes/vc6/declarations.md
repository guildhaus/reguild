# Declarations, headers, unit order

How declarations, includes and placement in a unit move a function's code when its text is unchanged.

## Callees and placement

- Nothing in the text moves it → callees above, shared-header structs/externs, macro bodies, prototypes.
- Callees defined above callers give VC6 their register knowledge; an out-param callee above tells it the record does not escape (fields split, kept across calls). A callee above that the caller evidently did not know → an object boundary between them.
- A pointer passed as an `int` parameter escapes.
- A call before its prototype is implicit `int f()`: prototypes first.
- No lever for tail merging: `__inline`, `#pragma optimize`, braces, dead statements.
- Prologue store order = order of the initialised declarations (`float x = 1.0f` before int flags stores first; a first `int n = 0;` stores before an array initialiser).

## Declaration count (period 64)

C1 numbers every symbol per unit; C2 frees unreferenced constant candidates over 64 buckets keyed by `value & 0x3f` (integers) or `ordinal & 0x3f` (string literals, address-taken globals). It only reorders reloads at an edge with two or more split pieces; most residues are harmless.

- Only declarations before the function's first literal count. Locals and labels count too: removing them shifts later functions.
- Counts: `extern int x;`, `typedef int t;`, `struct S;` 1; `typedef struct S S;` 2; `typedef struct {int a;} T;` 3; member 1 + tag 1; enum tag + 1 per constant; prototype 1 + 1 per parameter + 1 per name (`int f(void);` 2, `int f();` 1); distinct `#include` 1 (even empty); local, label, string literal 1; function-pointer casts and `struct T` in a cast count. A definition costs more than its prototype.
- Not counted: macros, identifier length, redeclarations, no-op casts, comments (conflicting observations: try both). Prefer `#define` constants to an enum.
- 1–7 unused `__inline` functions above: no effect (conflicting observations: try both).
- A file-scope or block-scope `extern` in front can cost a later function bytes.

## Keeping header changes neutral

- Keep the net count at 0 mod 64 or a known-safe residue, steered only by freedoms the evidence leaves (splitting unknown gaps).
- Any member-list change but a same-type rename can flip another unit (swapped `mov esi,[ebp+8]` / `mov edi,[ebp-4]`); int → float counts 0 but is not neutral. New views go in a cast view or union in the unit's own header.
- A shared-header addition flips a function → declare it in the using .c file. Removals flip non-users: keep lines, rename via `#define`.
- Compensate a shifted count by: an existing extern moved in front; one `#include` after the last (a header the unit uses); a code-neutral named local (`int (*hook)(int *);`, placement matters); naming prototype parameters or giving `T f();` its prototype. A removed function → a header or its parameter count.
- New defines go in an already included header; a split header leaves `#include "new.h"` in place.
- Reload order fixed by `volatile` → seek an existing volatile declaration first.
- `__LINE__` macros → `#line` to the original's numbers.

## Packing and names

- A header included inside `#pragma pack(1)` inherits it: naturally aligned records set `#pragma pack(push, 8)`.
- Anonymous structs/unions compile silently; a typedef'd anonymous member is an MS extension: use a named member for a pack(1) sub-record.
- mingw's windows.h defines `ctl1`, `cmb*`, `lst*`, `stc*`: never name locals after them.
- A typedef between a function and its marker comment hides it from tooling: put typedefs above.
