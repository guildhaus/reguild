# Types, widths and arithmetic

How signedness, widths, bitfields and pointer types show in integer code, and which spellings differ.

## Signedness and compares
- A constant or bound differs → a meaning bug, not codegen.
- Plain char is signed → numeric bytes (counts, -1 sentinels, `< 0` tests) as `signed char`, text as `char`.
- `jae`/`jb`/`jbe` for `jge` → unsigned sizes, counts, ticks (signed: `int now = clock;`); `cmp eax,esi; jle` for `cmp bl,al; jae` → `int` best-so-far.
- 32-bit `cmp` after `movsx`/`and 0xff` where the image compares bytes → unify signedness; word: `a != (unsigned short)b` keeps `cmp ax,[m]`.
- `mov bl,0xff; cmp` → `unsigned char` vs `0xff`; `or bl,0xff` → `char` vs -1.
- Unsigned `>= 0` folds; unsigned byte `> 0` gives `jbe`.
- `test al,al; jns` vs `cmp; jge` → `x & 0x80` vs `(char)x < 0` (conflicting observations on js/jns: try both).
- `cdq; xor; sub` → `abs()`; `if (d < 0) d = -d` gives `jns; neg`.

## Narrow types and constants
- `(char)0xff` and `-1` share one constant (`or reg,-1`, byte stores from al) → `char v = -1;`; `unsigned char = 0xff` gives the immediate.
- `unsigned char v = c ? g1 : g2` loads bytes of wide globals; `int v = (unsigned char)(..)` loads dwords, masks once.
- `mov eax,[g]; and eax,0xffff` → `unsigned short` global (or `*(int *)&g & 0xffff`); `xor ecx,ecx; mov cl,[g]` → char global.
- `unsigned short *w`: `*w != -1` → `and eax,0xffff; cmp eax,0xffff`; `*w != 0xffff` → `cmp ax,0xffff`; 0xffff in a register → `(unsigned short)x != 0xffff`.
- `unsigned short` result: `short` local stays in ax, `int` local masks once, mask before each push → `unsigned short` local.
- `mov ecx,[m]; cmp cx,K` → `(unsigned short)` of an int field.
- `mov ax,word [g+2]` → `g >> 16` of an unsigned; `(unsigned)(g >> 32)` of `__int64` is one dword load.
- 64-bit constant in two callee-saved registers → union set by halves (a plain `__int64` is propagated).
- Narrow field store where the draft stores a pointer → a different (width) argument.

## Bitfields and byte read-modify-write
- Byte / word / dword RMW (`or BYTE [x],2`) → `unsigned char` / `unsigned short` / `unsigned int` bitfields; plain flags load/op/store.
- `or dl,2` on byte 2 of a flags dword → a member at that byte; `(b & 0xf9) | 1` → 3-bit field `= 1`; `add cl,cl; xor; and; xor` → 1-bit field store.
- One dword load + `mov dl,ah` → `unsigned char a:8, b:8`; plain bytes load singly.
- Two `|=` on a byte folded into one `or` → another byte's store stood between; permute bitfield stores.
- Byte RMWs merged through one base → pointer locals (`p1 = p + 1`).
- `(*(BITS *)&v->f).b` lets VC6 carry the stored byte; a union member reloads.
- Bitfield struct `T f = {0};` ≠ `*(int *)&f = 0;` (= `((U *)&f)->i = 0`).
- `mov eax,ecx; or al,0x40` → `store (fl | 0x40)`; `fl |= 0x40` reuses the register for later tests.
- `movsx; and imm; shr n` → `if ((char)x & imm) v = 1; else v = 0;` (`xor; mov cl` form: unsigned byte; expressions narrow to byte ops); `and 8; shl 8; or 0x40` → the same with `v = 0x840`/`0x40`.

## Arithmetic shapes
- Two constant products of a sum become a lea chain; only an opaque product (narrowing cast, float) or unsigned destination breaks it.
- `w + x - p` reassociated to `(w - p) + x` → only `- (unsigned)p` keeps add-then-sub.
- `and K; add C; add r` for one `lea` → `(c ? C1 : C2) + off` of whole constants. `(c ? 10 : 0) + K + v` as one `lea` in ours. No lever found.
- `lea r,[h+h]; imul r,w` → `(h << 1) * w`; 3x/5x by adds → explicit add chain; imul copies the int local defined later first.
- `(3*w) & 3` becomes `neg; and 3` (conflicting observations on keeping the lea: shared `w3`, or `w3 - (w3 >> 2 << 2)`; try both).
- `cdq; and 0x7f; add; sar` → `x / 0x80`; `xor edx,edx; div` → unsigned operand (`% 0x7fffu`).
- `add r,-0x40` → declared extern (`sub` → address literal); `- 2` in a compare `add r,-2`, named bound `sub`.
- `mov ecx,eax; sub ecx,edx` → `v - lim` repeated; `sub; mov` → named `d = v - lim`; `add; neg` → `d = x + 2; f(-d);` (inline `mov r,-2; sub`).
- `inc DWORD [r+off]` → `p->f++`; `p->f = p->f + 1` loads/stores (reloads via a global pointer).
- A volatile read per use → several references; `T * 13` reads once.

## Pointers, records, typed views
- Pointer, `int`, `unsigned` compile alike for handles/records → pointers; `intptr_t` for addresses in integers.
- `sar`/division by sizeof → `p - base`; `out[i*3 + k]` on `int *` = `out[i].field`; `(char *)&p->f - base` = `(char *)p - base + off`.
- Pad a typed view to the real sizeof, or indexing scales wrong.
- `add eax,ecx; inc eax` for `&tbl[i].name`, or `mov eax,edi; add eax,ebx; mov al,[eax]` tested often → `g = &tbl[i]`
- Element address computed before a call → view macro `#define G (*(T *)&g)`, not `T *s = &g;`.
- Row pointer kept in memory in an index loop → 2D array `t[5][5]`.
- `*((T *)v)++` reloads v after each loop guard; a typed local loads it before.
- 32bpp bytes at offsets 0/4/8 → `(unsigned char)((DWORD *)bits)[i]`, `[i + 1]`, `[i + 2]`.
- Dword copied as 4-byte struct vs union dword schedule differently; inline byte reads add no candidates.
- Register pairs or string-copy SIB order flipped → inline `(unsigned short)rand()` vs named index, or `unsigned` vs `int` locals.
- `strcmp` called where ours inlines `repz cmpsb` → `_stricmp`.

## min/max
- Operand order shows in the jcc: `max(1, n)` `jge`, `max(n, 1)` `jg`, `min(K, x)` `jle`, `min(x, K)` `jl`; `max(0, y - n)` `sub; sets; dec; and`, `max(y - n, 0)` `test; setle`.
