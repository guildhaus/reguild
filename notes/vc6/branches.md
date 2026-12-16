# Branches, conditions and switches

How VC6 lays out conditional code, threads decided tests, hoists or sinks code around a test, and compiles compares, setcc/ternaries and switches.

## Block order and arm placement

Blocks go in reverse postorder of a depth-first walk that takes each test's JUMP edge first; the exit comes last, the first block finished lands before it, a block reached late lands behind its test. C1 emits `if (c) goto L` as `jncc skip; jmp L` and `if (c) {..}` as `jncc after`, so the walk follows the code after a goto test, after an if body, after a loop, and into the then-part of `||`.
`||`/`&&` polarity and arm order of a compare chain are canonicalized (no lever); decided re-tests and flags are the main layout lever. Block order also sets the scratch rotation after it and which tails cross-jump; block count changes the register split strategy.
- An arm laid out late or out of line whatever the condition, or work after an if/else placed oddly → a flag or re-test at the join (`if (c) hit = 1; else hit = 0; if (hit) {..}`; `if (a) {..} else if (d) {..; return;} if (a) {..}`), or assign on both paths first (`if (A) p = f(); else p = 0; if (p == 0) ..`).
- An `||` then-block laid far away or last → `int t = A || B; if (t) ..`; where it is computed matters (at the block top the compares are hoisted), not its spelling.
- An `||` of `&&` terms laid `jne out; jmp body` vs ours `je body; jmp out` → separate ifs setting a flag: `bad = 0; if (a && !b) bad = 1; if (..) bad = 1; if (bad) {..}`.
- `if (A || B) X; else Y;` with X before Y → `if (A) { L: X; } else { if (!B) goto L; Y; }`; if Y also needs X, give Y its own copy.
- `je`/`jne` to an out-of-line block → swap the arms or invert the test (`x & 1` for `!(x & 1)`). One arm laid first (`je L; ..; jmp; L:`) is the then-arm of `if (x != 0) .. else ..`.
- A test chain whose second arm comes first → `if (id != 0) { if (id == 1) {..} } else {..}`.
- A shared block laid behind the FIRST arm → one block reached by a flag VC6 decides per path, not a `goto`. Shared mismatch block: `if (f == w) m = 1; else goto no;` puts it out of line, `if (f != w) goto no; m = 1;` inline.
- `for (..) if (hit) goto found;` lists the found block before the following code; `if (hit) break;` + `if (!p) {..}` walks the found path first and lists it last. A search leaving by `goto` → `found = 1; break;` .. `if (found)`.
- A search loop re-testing the found pointer, not-found block last → `q = first(); p = q; if (q) do { if (m(q)) break; q = next(); p = q; } while (q);`.
- Conditional edges into a join with other predecessors gather in a landing block; the newest landing is the join's first predecessor and decides where a spilled value is reloaded. An else-if ending in `if (f()) b = 1; else b = 0;` gives the newest landing.
- A rotation step off after an arm → the arm set a flag and fell into a shared `if (f) { ..; return; }`.
- `goto` exits past null tests or in a state chain → `p != 0 &&` conditions, a plain else-if chain; nested range tests with goto → a flat else-if chain.
- Default-then-overwrite (`v = -1; if (c) v = f();`, a default stored among the inits) and its if/else form are different flow graphs and priorities: try both.

## Decided tests, flags and redundant code

A test with known outcome (after a deref, after `= 0`, a constant flag) emits nothing but keeps its layout and lifetimes; traces: `xor eax,eax` in the prologue, a jump into a sibling arm, a reload of a "must be 0" value. VC6 threads a test only on a constant known per path; a decompiled `goto` past a later test is that threading: write the combined condition (`if (k == 7 || (k != 6 && s == 0)) return 1;`).
- A redundant re-test kept, or a test the original does not thread → two separate ifs on the same field, a re-test in each arm, or the excluded case in the outer condition.
- A field reloaded and re-tested → the first test on the field, later ones on a copy (or the reverse); assign through if/else (`if (g) o = g; else o = 0;`), or guard in the condition (`if ((o = p->f) && c) .. else if (p->f ..)`).
- A constant path not threaded past the next compare → hold the constant in a narrower type (float local, not double).
- An inline return-0 after an `a != K1 && ..` chain → `if (bad) p = 0; if (!p) return 0;`. Else-if bands `jge end; jmp take` → each band sets its own flag, tested after the chain. A float range test with a shared failure block → a flag, then `if (!ok) {fail} else {success}`.
- `if (A) f = 1; else if (B) f = 1;` for `||` adds a block and a counted reference, no code; two separate ifs change the code. Split it where the original's tests split.
- A redundant `else b = 0;` ending an else-if chain emits nothing but takes the chain's false edges and moves the top's `xor` and test blocks; a redundant `else b = 1;` (b known 1) emits `mov reg,1`.
- A decided check after an if-chain (`if (r == 1 && *out == 0) r = 6;`) moves a block although VC6 folds it.
- Identical-arm ifs vanish but add references (pointer forms after allocation, integer forms fold before): a dead `cmp reg,K` in argument setup → `if (s == K)` with the same call in both arms; a dead field load before a tail call → if/else on that field.
- A dead `cmp; jne <next>` → a coalesced copy: `e = i; if (x == K) e = i;`. A byte load kept ahead of a branch → a test of it with identical arms in the sibling branch.
- A null test of the loop variable in its own `while (p)` (`if (p == 0) return 1;`) emits nothing but changes register roles. A kept null test of an element address → `s = &T[i]; if (T[i].x != -1 && s != 0 ..)`.
- A test that jumps past stores ours always does → the stores go inside the guarded block.
- A case or arm copying the next one's stores adds a block; case blocks skipping a rotation step → an extra case body, later cross-jumped away.

## Code hoisted above a test or sunk into a join

Equal leading code is hoisted above a jcc only if both arms' LOWERED code (scratch registers too) agrees and each arm has one predecessor; a shared `||` block never hoists. A push of the same leaf hoists, `lea; push` only as both arms' first IR. A hoisted head still raises both arms' priority weight. Identical arm endings are sunk into one block; a different statement among them keeps them apart.
- Argument pushes, `push K` or operand loads hoisted above the test, one `add esp` unmerged → the call per arm vs once after the join (try both). A hoisted inner call → compute it into a local before the test.
- One load hoisted in ours, per arm in the original → make the arms differ at their first load; an address chain → `x = base; x += expr;` per arm.
- Arms only assigning x / y, call duplicated → one call after the if/else (per arm constant-folds arguments). Setup per branch, only the call merged → the call in every branch; a ternary, shared local or `goto` shares the setup.
- `if (!a || x) f();` with duplicated setup → `if (a) { if (x) f(); } else f();`.
- Arms with only the scratch registers swapped → `if (x == A) .. else if (x == B) .. else ..` with the default written twice.
- The same address called in both arms where ours merges → two empty functions folded by /OPT:ICF; give one arm its own stub.

## Compare forms and polarity

Operands follow the source sides and the literal is kept: `best < s` gives `cmp ebx,eax; jge`, `s > best` gives `cmp eax,ebx; jle`; `n > 2` and `n >= 3` differ. Load order follows each site's spelled operand order. Read polarity and jump targets from the bytes.
- `cmp r,2; jl` = `k >= 2` (`k > 1` gives `cmp r,1; jle`); `cmp v,K+1; jl` → `v >= K+1`, not `K < v`.
- `test r,r; jl` = `x >= 0`; `> -1` gives `cmp reg,-1; jle` or caches -1 in a register.
- `cmp 0; jg body` is `<= 0`. Unsigned byte: `cmp [x],1; jae` is `x < 1`, `jbe/ja` is `<= 0`/`> 0`. `cmp eax,3; jb` → `(unsigned)i >= 3`.
- `>= 1 && <= 6` gives `cmp 1; jb; cmp 6; ja`; `!= 0 && < 7` gives `test; je; cmp 7; jae`.
- `cmp 6; je body; cmp 7; je skip` is `k == 6 || k != 7`; `test eax,eax; jne CALL; test ecx,ecx; je SKIP; CALL:` is `x || y`; `cmp ax,[minx]; jb reset` jumps TO the reset.
- `mov edx,edi; sub edx,eax; jne` → `if (a - b == 0)`.
- `cmp eax,ebx` (zero register) after `rc = f(); if (rc == 0)` where ours `test` → `rc = f(); if (rc == 0) { ..; rc = g(); } if (rc == 0) {..}`.
- A constant-first zero compare (`0 != p->k`) shifts ranks of later integer temporaries: a lever for distant operand-order hunks.
- `i < strlen(s)`, int i → `cmp; jb` + rotated entry test against 0; `i < (int)strlen(s)` → `test; jle` before, `cmp; jl` at the bottom.
- `test ah,0x41; jnp` → `!(x <= 0.0f)`.
- Sign bit: `b & 0x80` gives `js/jns`, `(signed char)b < 0` gives `jl/jge`. `mov cl,0x80; test [x],cl` → `(int)p->f & 0x80` on a signed field.
- `cmp cl,byte [..]` → unsigned field, constants written unsigned (`0x8c`, not `(char)0x8c`).
- `and eax,0xff; cmp eax,-1` after a call → an int-returning callee (char spellings fold the test away). `test al,0x40` right after a call, no `and eax,0xff` → an `unsigned char` local.
- An int field tested as a byte (`(g & 0x80) == 0`, `x->dword & 4` → `test byte ptr`) narrows itself; use the true wide field.
- `test [m],3` with 3 in a register → `(x & 1) == 0 && (x & 2) == 0`. `(f & 0x800) || (f & 0x1000) || (f & 0x2000)` gives one `test ah,0x38` but three base-pointer references, unlike `(f & 0x3800) != 0`.
- `if (s.bit)` can compile differently from `s.byte & mask`: measure. Consecutive bitfield writes merge into one RMW at the LAST one; byte mask stores as bitfield writes renumber the IL.
- A hunk around a macro `if (call == 0) return 0;` used as a then-arm → the `else` binds to the macro's `if`: brace it.

## setcc, ternaries, clamps and conditional assignment

- `setne` vs branches → `(x & A) || (x & B) ? 1 : 0` gives setcc; separate-if flags, swapped arms or if/else give branches. `setne; lea [ecx*4+4]` → `x != 1 ? 8 : 4`.
- `setne` temp in the wrong byte register → `if (c) t = K + 1; else t = K;` instead of `(c != 0) + K`.
- 0/1 or constant argument: `push 0`/`push 1` per arm → `if (c) f(x, 1); else f(x, 0);` (a shared argument must be a variable first); `v = c ? 0 : 1` → register; `f(x, a == b)` → setcc. `c ? K1 : K2` as argument gave `mov eax,K1; je; mov eax,K2` or setcc/sbb (conflicting observations: try both).
- `neg; sbb; and; add`: `(c ? K1 : K2) + x` gives `add r,K`, `(c ? d : 0) + K` gives `and r,d; add r,K`; vs our `lea` → `(c ? B + K : B) + x`. `x != 0 ? 1 : -1` saves a register over `(x != 0) * 2 - 1`.
- Ternary argument computed ahead of the other argument loads → an int local set by if/else right before the call (`t = c ? a : b;` is forward-substituted).
- `test; mov eax,[a]; je; mov eax,[b]` → `if (!c) u = a; else u = b;`. Sunk store `jge; mov [m],ecx` → `m = n < t ? n : t;`. A store reached by the `je` of `if (x & m)` → `x = x & m ? .. : x;`.
- `mov eax,[A]; test; jne L; mov eax,[B]; test; je ret; L:` → `if (A) b = A; else if (B) b = B; else return;`. No lever: `b = A; if (!b) {..}`, `if (A) b = A; else b = B;`.
- `movsx eax,bl; and eax,8; shr eax,3` → `if ((signed char)x & 8) s = 1; else s = 0;`. No lever: expression forms.
- `setge` per case → a limit per case, then one `return lim >= r;`.
- Clamp then one store, or a clamp arm out of line → `min(max(v, lo), hi)` (if-clamps reload at the join); `max(v, lo)` gives `jle`, `max(lo, v)` gives `jl`. `cmp src,5` before `mov eax,src` → `v = rest > 5 ? rest : 5`.

## Switches

Case bodies are laid out in source text order, `default` included, which decides which bodies cross-jump: run a case-order round (conflicting observations: a layout reversed against the source was also seen; try both). Jump-table entries are numbered after cross-jumping, so splitting a case group into bodies that merge back moves only registers. No lever: separate bodies for equal cases, an empty case, the `default:` position.
- `sub eax,K; je; dec eax; je` → a `switch`. `case 0: A; break; case 1: A; break;` differs from `case 0: case 1:` (a range test).
- Compare cascades → every case with explicit returns, flat guards, `default: return w;`, the strict test before the tie.
- A direct jump table where ours has a byte index table → one `return K;` per case label (distinct case statements are counted before merging). An empty case missing from the table → `case K: if (0) {} break;`.
- Two jump-table entries into one cleanup block → the case falls through.
- `push x; jmp tail` per case → the statement after the switch written in each case.
- A case `break`ing to a shared `return n;` → its own `return n;` (merges back, but adds a reference of n).
- An exit merged into the wrong copy → the earlier case ends with `break`, not `return`. Exits cross-jumping into one early copy → nothing after the switch, no `default:`, every exit a `return`.
- A reload + test after a switch behind the wrong case → `goto out;` from earlier cases, `out:` behind the falling case.
