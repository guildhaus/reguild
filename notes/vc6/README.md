# VC6 SP5 + Processor Pack /O2: how source becomes code

General rules for byte-matching C against code built by Visual C++ 6.0 SP5 + PP (/O2, x86) and its LINK.EXE.
Rule format: `- <what the original shows where ours differs> → <source form>. No lever: <forms that change
nothing>`. Plain lines without an arrow describe a mechanism. Asm patterns stand in backticks at a rule's start, so
`grep -rn "rep stosd\|fst " notes/vc6/` finds them.

Read `method.md` first, then the file for the class of your hunk:

| File | Hunk class |
|---|---|
| [method.md](method.md) | Workflow: premise, before the first variant, choosing and probing variants, when stuck |
| [reading.md](reading.md) | Decompiler output that misleads: stack offsets, shapes to undo, field widths |
| [returns.md](returns.md) | Callee-saved pushes vs early exits, exit blocks, cross-jumped tails, return order |
| [branches.md](branches.md) | Block order, decided tests, compare forms, setcc / ternaries, switches |
| [loops.md](loops.md) | Index loops vs pointer walks, strength-reduced bases, counters, rotation, bounds |
| [registers.md](registers.md) | The allocator model; swapped callee-saved registers, constants in registers, scratch rotation |
| [frame.md](frame.md) | Frame layout, slot order and sharing, dead parameter slots, locals in memory |
| [order.md](order.md) | Scheduling, stores and pushes around calls, hoisted loads, reloads and CSE, operand order |
| [calls.md](calls.md) | Argument order, parameter and return types, prototypes, varargs, inline asm |
| [float.md](float.md) | x87 stack, operand order, association, conversions, float constants and compares |
| [types.md](types.md) | Signedness, narrow types, bitfields, arithmetic shapes, typed views |
| [copies.md](copies.md) | memset and fills, block copies, strings, register copies |
| [declarations.md](declarations.md) | Callee placement, declaration count, header changes, packing |
| [data.md](data.md) | One object or several, literals, .bss / commons, unit boundaries, imports, linker |

Adding knowledge: one general rule in the file and subheading of its hunk class, merged with an existing rule
where it overlaps. Do not name functions, types or globals of a project, and do not add a case history.
