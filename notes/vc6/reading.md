# Reading decompiler output

How decompiler artefacts map back to VC6 source.

## Stack offsets and parameters

- `mov eax,[esp+N]` after a push, before the deferred `add esp` → slot N − 4·pushes. Misread: fake renames, one pointer "loaded twice" (two parameters), a "parameter" that is another variable's field.
- A push count unlike the definition's → a K&R / unprototyped call site.
- A field read through a slot-loaded pointer after a join → a local pointer.

## Decompiler shapes to undo

- Gotos to a shared label or past a test → flags, nested ifs or duplicated tails.
- Hand pointer walks, mirrored indices, guarded do-whiles → plain index `for` loops.
- `volatile`, packing unions, one variable for two values, or `xor ebp,ebp` unaccounted with a misordered `dec` → block scope or two locals.
- A variable passed where the original reuses a zeroed register → the constant 0.
- `lea ebp,[eax+ebx]` closing a sum ours accumulates → the sum written out at each use.
- Magic-multiply division beside a read-modify-write temp → a counting loop (trip count).
- Ghidra: `(BYTE)(a ^ b) ^ b` = bitfield store; zero loops with counts 0, n/4, 0 = constant-size inline-asm zero macro; `(int)(float)` may be an `fstp` into a float union member; it misses starts after short functions and callbacks (check nop padding); a "thunk" may be a tail call.

## Tests and branches

- A re-test of a local → a different variable (VC6 drops a test only when a dominating one exists).
- `mov reg,[slot]` before a must-be-0 return → a decided `if (!p)`; an `if (p)` with no instruction is invisible: try it.
- `test reg,reg` on a never-null pointer → `r = i < n ? &buf[i] : 0`.
- Two jump-table entries into one block → case fall-through. `or eax,ebp` in an epilogue → a known -1 copied.

## Records and field widths

- `int x[N]` passed as `int *` with strided indices, `(T *)p` aliases, raw `p[k]` bytes → type them as the record.
- A dword read may be a narrower field: try `r.kind` before `word & 0xff`. `mov bx,word ptr` from an int array kept over a call → a `short` local.
- Word at an odd offset read as dword + byte → a 3-byte object.
- Ghidra `&DAT_x + i*size` → array base; `DAT_x` → pointer variable. `[esi+const]` with `esi = i*size` → byte-offset int local; `lea esi,[ecx*4+X]` → `&tab[i]`; `add [mem],reg` → another access form than the loads.
- Dead `lea` of a record after a field read → the pointer assigned again (dead store).
- Read at a wrong index → a larger buffer; a word store 8 bytes off in a fill → another index.
- Field holding a pointer in one phase, an id in another → a union of pointer and int.
- 4-byte gap after 3 floats → `w` of a 16-byte vector: union of `{x,y,z}` and the 12-byte vector + `w`; pass `&v.v`.

## Rare forms

- `push` of all registers after the prologue, `jmp` +0 → `__asm` bodies (VC6 saves the ebx/esi/edi named; `_emit` for the jump).
- A later build's copy 100+ bytes off → changed behaviour: read it fresh. A callback misreading its argument may be the original's bug: keep it.
