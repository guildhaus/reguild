# Data, link and layout

How globals and literals are typed, grouped and placed, and what the image's layout tells about objects and units.

## Global types, views, addressing
- A global's type (width, signedness, volatile) changes every reader, a union member read a whole function → plain alias extern of the needed width.
- Mixed-width accesses → union `{ char b; unsigned int w; }` (two units reading two widths too); a field re-read at every use → anonymous-union `volatile` view at those reads.
- Offsets a few bytes off → the view's own `#pragma pack(push, 1)` (or 2); an unaligned field in an aligned record → a pack(1) sub-record holding the pair.
- `*(T *)(base + off)`, `((T *)(base + off))->f`, raw offsets compile alike (byte-offset addressing a typed `arr[i]` loses); typed views of a raw record match only if assigned just before first use.
- `and eax,0xff; shl eax,3; mov ecx,[eax+base]` → `*(int *)((char *)t + i * 8)`.
- `lea eax,[base+i*4]; lea edi,[eax+off]` → `r = &t[i]` read several times (conflicting observations: also seen folded back; try both); `p = &a[..]` folds the offset into the lea, index locals keep `base + i*size`.
- `lea eax,[r+i*4]; mov al,[eax]` → field read twice via a record pointer (once: folds).
- `test [table+k],reg` for our immediate → const table in another unit.
- `mov r,addr; add r,2` vs one `mov` → a symbol declared at the biased address.
- Immediate guard or loop bound → the number, not `arr + N` (relocation). Adjacent constant byte stores merge into a dword.
- Short global widened to a dword in ours, word ops in the original → its unit did not define it; VC6 widens only data it defines (`= 0`, tentative `char[4]`/4-byte struct; not tentative `unsigned char`). No lever: definition moved below.

## One object or several
- Code never addresses past an object: another object's constant is a literal, a field goes through its struct. Globals one memset clears → one object.
- Reload after an inline `strcpy`/`rep movs` into another global → one object (a copy forgets its whole object).
- One `shl eax,2` shared by `[eax+A-4]`/`[eax+A]` where ours CSEs a `lea` → datum at A-4 and array are one struct. No lever: spellings on the array's base.
- One value stored to two globals with swapped relocations → struct view of the two words. No lever: order, chained `=`, types, names, declaration order.
- Union byte loaded as dword + `mov al,ch` where the original loads `byte [U+1]` → separate byte globals. No lever: casts, char views, bitfields.
- `word [k+1]` + byte of a 3-byte key → pack(1) `{ unsigned char; unsigned short; }`; 4 bytes make a dword container.
- Two views tiling a block → two objects; overlap by a pad → pad leads the record, by one element → index base.
- Row stride ≠ count × element size → `struct { T rec[N]; char pad[M]; }` blocks.
- Table reached via a loaded base → pointer global (cached in a local).
- Two uncombined `mov [..],imm` of one function address → two functions ICF-folded.
- Indexed -N..N → array starts below (header?); one past a table → walk end, not a datum.
- Index clamped to N reads the next object → declare the real size, never pad.
- Zeros inside .data → members of an initialised object (zero scalars go to .bss); a zero tail is the previous object's; string + zeros → one `char[N]`.
- A 64+-byte datum at 4 mod 8 → several objects (64+ bytes 8-align themselves and their section).
- `__int64`, double, two-DWORD unions are 8-aligned → at 4 mod 8: `unsigned int[2]`, or LARGE_INTEGER under `#pragma pack(4)` before `<windows.h>`.
- Initialised union: that member first, own braces. Initialisers from bytes (floats: shortest round-trip).
- Names on swapped struct fields survive code matching; only the data check finds them.

## Literals and .rdata
- An obj's .rdata: named constants (definition order, packed; function `static const` too), then `__real@` COMDATs per function in definition order, within one in REVERSE first use in the code.
- `__real@`/`??_C@` COMDATs go to the first user in link order; LINK keeps that copy (a program string can replace a LIBC member's).
- .rdata order no first use explains → named constants (same values elsewhere pooled); a readerless int among them → a unit const, never padding.
- Pooled float → literal `1.0f`, not an object (only literal loads are shared across branches).
- Double constant one ulp off → the expression (`1.0 / 16.5`).
- `fmul dword [lit]` in a double expression, literal in the function's run → `(float)(expr) * Kf`. No lever: `static const float` (named block), a float literal in double context.
- Only-stored float constants are immediates; constant chains fold; division by a constant multiplies by its reciprocal; `__fltused` needs a real FP op.
- Literal no surviving code reads → a function removed by /OPT:REF used it first; write it. Readerless text → initialised array.
- Named char arrays, string-valued ints or single chars in a string run → literals at their users.
- `""` is a zero COMDAT after its first user's .bss → `""` everywhere, no named empty char.
- `"\g"` drops the backslash → `\\`. `__LINE__` immediates → `#line N`; `__FILE__` → `#line N "path"`.
- .rdata size gap → library members; compare up to the first library symbol.

## .bss and commons
- .bss order: each obj's .bss in link order, LIBC members' (each self-aligned), then commons. Zero initialisers go to .bss; statics/globals need `= 0` to keep declaration order.
- Datum in the common area → tentative `T x;` in its group's unit; `__declspec(align(1))` makes it .bss.
- A common belongs to the FIRST object in link order with a tentative definition (externs, references don't count) → define it only there; groups lie in REVERSE load order, LIBC's last.
- Alignment from final size: <2 → 1, <3 → 2, <5 → 4, <9 → 8, <17 → 16, else 32; 32+ bytes at 64-byte steps; record arrays 8-aligned → a gap is alignment first.
- In-group order = C1's symbol table: bucket = fold16(h) & 0x3ff, h = (h >> 4) + h*4 + c, fold16 = (h >> 16) ^ (h & 0xffff); ascending bucket, newest declaration first (header externs count). Only names are a lever; renames change no code.
- cl's COMM bump: S ≥ 0x2000, S % 0x2000 < 0x40, next common of the TU ≥ 0x1000 → S + (65 - S % 64) // 2.
- /OPT:REF drops unreferenced commons, never own .bss → readerless common gap: alignment pad or a bigger previous common.
- Common off its alignment → part of an object starting before (unless an index kept across stores shows two).
- Unpointed .bss gap beyond alignment → removed functions' data: unread block after the previous datum.
- A datum inside one obj's .bss block is that obj's; a small static can fill an alignment hole.

## Unit boundaries and .text order
- An obj's .data = its plain block (all initialised data) then its string COMDATs in function order (/O2 implies /GF); .data/.bss blocks contiguous per object → boundaries (with Rich's object count).
- Named datum after literals, data after a string run, 0xcc instead of nops after a function → new unit; a readerless datum before a unit's data, or a plain block before its literals, is that unit's.
- Callee above caller in one TU changes the caller (IPA) → a split probes: a falling byte function bounds it, no change proves nothing, opposite needs prove a boundary.
- Shared statics, interleaved commons in one group, or literal order a split would reshuffle → one object.
- Functions in definition order, `static` ones after first user → callback before its creator: extern.
- Function without trailing 0x90 nops → `#pragma optimize("", off)` around it.
- Readerless function-pointer table → removed reader; it keeps the callbacks; its strings in reverse source order.

## Imports and libraries
- LIBC member order = unresolved list in link order: per object functions in definition order, each one's externals in REVERSE first use, pulled members' appended; removed functions count (members only they pull keep data, lose code).
- CRT member at the very end → called by old name (`strupr`, `stricmp`, `mkdir`, `getcwd`, `itoa`) via OLDNAMES. No lever: underscore names (pulled early).
- Import descriptors in import-library command-line order; hint/name strings per library search batch in first-reference order, DLL name after its first batch.
- Hints → the exact SDK release's import libraries, stock names (LIBC's `/DEFAULTLIB`).
- IAT/INT: load order, qsorted (unstable) by member DLL name (strcmp, upper first), null thunk to run end → removed functions' imports matter; add them at the right count and place.
- Long-format import members (`LIB /CONVERT`) add 6-byte thunk COMDATs to the ICF array and Rich LINK entries; short members don't.
- GUIDs keep their library object's order; equal GUID names: the original chose one.
- Rich: an entry per comp id over all loaded objects (dropped ones too), libraries in search order; compiler entries = own objects. Swapping data-/import-only libraries changes only Rich order.

## Linker: ICF, qsort, time stamp
- /OPT:ICF: all code COMDATs with raw data, in load order, qsorted by (raw size, relocation count); per equal-key run the first identical copy survives (bytes, relocation targets, storage class: statics only with statics). REF-removed functions stay in; /Gy pads to 16.
- LINK's qsort is the host msvcrt's; VC6 LIBC's reproduces the original.
- Wrong survivors → tune removed bodies' size/relocations; any COMDAT change reshuffles all, fit last.
- Link time stamp = `time(NULL)`.
