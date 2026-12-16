# Copies, fills and strings

How fills, initializers, block copies, string calls and register copies compile.

## Fills: memset, initializers, element loops
- `rep stosd` → int element loop `a[i] = 0` or `memset(&r, 0, sizeof r)` (same; type it as its record); `lea r,[b+X]; mov edi,r` → loop, `lea edi,[b+X]` → memset.
- `= {0}`/initialised arrays are stored at block entry in declaration order (first element apart, later-declared lower); `memset` stays where written. N immediate byte stores → work on the initialised array.
- Zero/-1 stores from scratch registers at the top → `int a[3] = {0}, b[3] = {0};`, `{-1, -1, ..}` or `memset(.., 0xff, ..)` per array; two arrays refilled → one loop over both.
- 0/-1 in a callee-saved register for an unrolled clear → element loop (VC6 unrolls it); a fresh zero register → memset; separate `= 0` statements keep 0 in a register all function.
- Ascending zero stores → separate statements (chained `=` reverses).
- `or reg,-1` + dword stores among field stores → small `memset(p, 0xff, n)`; folded offsets → `a[i] = -1` each.
- Implicit and explicit (`{2, 0}`) initializer zeros differ; a short initializer's tail register is reused by later `= 0` → initialise the scalar first to keep its immediate.
- `T w = {a, b, c, 0, 0};` gives its load order; `T w = {0}; w.size = ..;` stores size after the fill.
- Values re-read after a memset → locals read before it; a byte-offset CSE kept across it → int index, record re-read each use.
- A redundant `s.f = 0` after a memset is source. `memset(&f, 0, 4); f.b &= ~1;` keeps the byte RMW; `*(int *)&f = 0` folds it.
- Inline clear dropped after a store to its base → store via a second extern alias.
- ebp frame, `rep stosb`/`stosd`/`stosb` → an inline-asm zero/copy macro (by `mov esi`/`mov edi` shape); `memset` gives `mov ecx,n/4; xor eax,eax`.
- Bit clears as separate `and`s → one `f &= ~(A | B);`.

## Block copies
- Interleaved (or lea-pointer) copies → struct assignment, 7..15 bytes `struct { char b[N]; }`; field copies load all first.
- `rep movsd` with esi/edi in the image's order → element copy loop vs `memcpy`; `memcpy(&rec, buf, sizeof(T))` equals struct assignment.
- Two field stores outside the scratch rotation → a local struct copied whole; a packed record → pack(2) struct assignment.
- `rep movs` of indexed records → `p1 = &t[i]; p2 = &t[j]`.
- 64-bit fields copied in a word order → two statements.
- Block copied through a small member's address → a member spanning the block.
- `len = n - i; memcpy(p, s + i, len + 1)` gives `sub edi,ebx` in a new register; inline `n - i + 1` keeps n. A clamp inside the call takes a scratch register.

## Strings
- Hand byte-copy loop → `strcpy`.
- `sub edx,eax; mov cl,[eax]; mov [edx+eax],cl; inc eax; test cl,cl` → inline `strcpy` or `off = d - s; do { c = *s; s[off] = c; s++; } while (c);` (conflicting observations: try both); `strcpy(t[n++], s)` gives two pointers.
- `repne scasb` + `rep movsd` → `memcpy(d, s, strlen(s) + 1)`; `repnz scasb` per use → `strlen` at each use. Inline `strlen` needs /Oi (`#pragma intrinsic` does not).
- `repz cmpsb` → `strcmp("lit", buf)` (operand order decides inline vs call); `memcmp` of 4n → `cmpsd`.
- Only the `rep movs` count or `ds:` source differs → wrong literal; read .rdata.
- Inline strcpy delta `(x - y) + c` regrouped only when the preheader joins the previous block (a late-removed test or empty LFTR block); a conversion or call index always does.
- Non-ASCII bytes → `\x` escapes, splitting the literal before a hex digit.

## Register copies (`mov A,B`)
- `mov A,B` with B dead is never `x = y;`: join, two-address op, fixed register (div, shift, byte), use around `n++`, eviction or split.
- `mov A,B; mov B,<new>` → eviction for a constant compare (`a - b != 1`) or `cdq`/`abs`.
- Loop start copied (`mov edi,eax`) from a reloaded local → `n = G; for (i = n; ..) { ..; n = G; }`.
