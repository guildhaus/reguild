---
name: dcp-match-loop
description: Match the last functions of gildegold to byte with the dcp tooling - pick a function below byte with `dcp functions` (meaning differences first, then the fewest attempts, then the nearest), work it with `dcp try` / `dcp frame` / the project's search tools, keep what each round taught in the function's journal (`dcp journal add`), commit and promote each byte, then take the next. With workers=N it orchestrates instead - one fresh worker agent per item, so no context runs out. Use when the user says "match loop", "/dcp-match-loop", "match the rest", "match the last functions" or "work the remaining functions".
argument-hint: "[items=N] [workers=N] [model=MODEL] [shard=k/N] [order=attempts|nearest|risk] [only=NAME]"
---

# Match loop: the last functions to byte

State of the project when this skill was written: every function is readable and has a source; 69 are below byte
(50 draft, 19 shape), every one of them attempted at least once before. What is left is hard: register
allocation, stack slots, block order, and two functions with a meaning difference. Do not expect quick wins; expect
long items. `dcp progress` says where the project stands now.

Arguments: `$ARGUMENTS`
- `items=N`: how many items this run works (default: until nothing below byte is left, or the user stops it).
- `workers=N`: orchestrate (section 6): you start fresh worker agents, one item each, N items in a row per
  round of the loop (sequential: they share one checkout). Without it you are the worker.
- `model=MODEL`: the workers' model in orchestrator mode (`haiku`, `sonnet`, `opus`, `fable`; default: yours).
- `shard=k/N`: only the functions of shard k of N (`dcp functions --shard k/N`): for runs in separate clones.
- `order=attempts` (default), `nearest` or `risk`: how the next item is chosen (section 2).
- `only=NAME`: work this one function, then stop.

## Hard rules
- Every tool is `dcp ...` from the project root. `dcp <command> -h` explains each one; output is one record per
  line, `key=value`, addresses `0x%08x`. The project's daemon runs every command (`dcp serve --status`,
  `dcp serve --stop`).
- Files stay UTF-8 without BOM with LF endings. Never edit `build/`, `ledger/grades.tsv` (dcp promote / dcp debt
  add write it), `ledger/tiebreak.tsv` or `ledger/journal.tsv` by hand (`dcp journal add` writes it). Shell
  heredocs, `sed` and quoted script strings eat backslashes: change string literals and `#define` continuations
  with an editing tool.
- The sources are the state: the address comment directly above every definition (`/* 0x401234, what it does */`),
  `decl/*.dcl`, `names.log` (`dcp rename`). What was tried on a function goes into its journal, not into the
  source and not into notes files. Project-wide VC6 lessons go into `notes/vc6-matching.md` (by symptom) and, if
  they change the method, `notes/vc6-quick.md`.
- No grade may fall: `dcp build` exits 0 and `dcp check` says `gate=ok` before every commit. Never write an address
  of the original into code (A1); reference the symbol.
- The source you keep means what the original does and reads like code a 2001 programmer wrote: no `volatile`,
  dead stores, `goto`s or register tricks without an `@original` comment naming the original's quirk they
  reproduce.
- Every variant is tried with `dcp try` (scratch copies, nothing written). The tree changes only for the variant
  you keep (`dcp try NAME FILE --apply LABEL` or an editor), then `dcp build`.

## 1. Start
1. `git status --porcelain` is empty (commit or ask about anything there), `dcp build` exits 0, `dcp check` says
   `gate=ok`. If not, stop and tell the user what fails.
2. `dcp progress`: note the counts (`byte_readable`, the code matrix) for the final report.
3. Read `notes/vc6-quick.md` whole once per run: it is the method for this compiler, and its sections 2, 6 and 7
   are binding (before the first variant, the rounds worth generating, when the ideas run out).
   `notes/vc6-matching.md` is the reference, searched by hunk class and construct.

## 2. Choose the next item
dcp has no queue; you choose from `dcp functions`. In this order:
1. `only=NAME`: that function.
2. A meaning difference first, whatever the order: `dcp functions --below byte --risk concrete`. Those are bugs in
   our C (section 4).
3. `order=attempts` (default): the fewest earlier attempts first, the nearest among them:
   `dcp functions --below byte --sort attempts -n 1` gives the lowest count K; then
   `dcp functions --below byte --attempts K --sort dist -n 5` and take the first row.
   `order=nearest`: `dcp functions --below byte --sort dist -n 5`, the first row.
   `order=risk`: `dcp functions --below byte --sort risk -n 5` (draft, then shape, then proved), the nearest
   within a class: add `--risk CLASS --sort dist`.
4. Add `--shard k/N` to each query when given. A same-unit callee below byte comes before its caller (VC6 knows
   which registers a callee defined above leaves alone): when the chosen function calls one of the other rows of
   its unit, take that callee instead.

`--json` gives the full row (`failing` lines, `dist`, `rules`, `attempts`, the newest journal `note`). Nothing left
below byte: report and stop.

## 3. Work one item
### 3.1 Read where it stands
- `dcp journal list NAME`: every earlier entry, oldest first. Read it whole. Do not repeat a round it records;
  start from where it ends (its best variant, the hunks it names as left, the mechanism it describes). The
  entries migrated from the old tags start with `@deep:` / `@hard:`.
- `dcp grade NAME` (the failing rules, `dist`, the `declaration set:` line, `census:` / M8 / M10 lines),
  `dcp asmdiff NAME --changed --lines` (`--regs auto` when only a register renaming is left), `dcp diffclass NAME`,
  `dcp frame NAME` when slots or the frame differ, `dcp listing NAME` for VC6's own listing, `dcp fn NAME` for the
  source with its lines.
- `python tools/sweep/twin.py NAME` (a byte copy with nearly the same statements: its differing lines are the first
  variants), then `python tools/search/climb.py NAME --rounds 1` (every single ordinary mutation, measured) before
  thinking of variants yourself.

### 3.2 The declaration set is dcp's
`dcp grade`, `dcp build` and `dcp try` sweep a close function's text under every declaration-set shift and say one
of two things: "this text is byte under a declaration set: done (proven)" - the item is done (3.5) - or "no
declaration set makes this text byte: the difference is in the text". Nothing else to measure.

### 3.3 Rounds with `dcp try`
Write the variants into a scratch file outside the tree (with your file-writing tool), each starting with
`### label`: a `<<< old === new >>>` block replaces text inside this function only (`<<<2` the second occurrence,
`<<<*` every one); a body without blocks is the function's whole new text (start it with the address comment).
`dcp try NAME FILE` prints one row per variant (`grade ins bytes code hunks`; `= label` for the same code, `=
control` for a lever VC6 ignores). `dcp try NAME FILE --show LABEL` prints one variant's diff against the original;
`--move-line N --to A..B` generates declaration moves. Keep one with `--apply LABEL`, then `dcp build`,
`dcp grade NAME`.

One lever per round, many variants per round (generate them with a small script when there are more than a
handful), keep the best, repeat. Choose by WHERE a variant differs, not by the count: the original's block layout
at a larger count is often one step from byte; a small count behind an odd construct is a local optimum. The lever
is rarely in the hunk's own statement. Run the rounds of `notes/vc6-quick.md` section 6 in its order, and its
section 7 when ideas run out; `tools/search/climb.py NAME --rounds 40 --resume` searches combinations unattended,
`tools/c2dag/*.py` trace the allocator's choices (which value gets which register or slot, and why).

### 3.4 The journal: after every round that taught something
`dcp journal add NAME "..."` with what the original does at the hunks left, the mechanism that decides them, the
round with its best row (`index loop: shape, 9 ins; for-init: = control`), the best variant kept and the exact
hunks left. One entry per lesson, short, for the next reader, not a diary. Commit the journal with the work it
describes. Single-quote texts in bash (backticks run).

### 3.5 How an item ends
- **Byte** (built byte, or proven under a declaration set): `dcp build`, `dcp check` (`gate=ok`), commit
  `<unit>: <name> byte` (the source, `ledger/journal.tsv`, `ledger/tiebreak.tsv` when changed); then `dcp promote`
  and commit `ledger/grades.tsv` (`grades: promote`). Take the next item.
- **A meaning bug fixed** (section 4): commit it on its own; it counts as the item when it was the item's whole
  difference, else go on with the item.
- **An attempt, not finished**: only after every round of `notes/vc6-quick.md` sections 6 and 7 was run on this
  item in this run and none moved it further, never for time or round counts alone. Keep the best variant that
  builds without a fall (or none), write the closing entry with `--attempt`:
  `dcp journal add NAME 'attempt: best <variant> <grade> <ins>; left: <hunks>; ran: <rounds>; next: <idea>' --attempt`,
  commit `<unit>: <name> attempt (<grade>, <ins> ins)`, take the next item. The count steers later runs to the
  functions tried least.

### 3.6 Layout: a unit boundary
When a hunk matches only with a callee VC6 does not know, first probe what the callee's body tells VC6
(`tools/c2dag/unitprobe.py`); only when callers on both sides of an address need different knowledge is it a unit
boundary: `dcp unit split UNIT 0xADDR NEW --dry-run`, then without `--dry-run` with `--why`. Keep it only when no
grade fell; commit `layout: <UNIT>: split <NEW> at 0xADDR`. Else undo with git (`git checkout -- . && git clean -fd
src include`) and journal what the trial showed.

## 4. A meaning difference is a bug: fix it first
When `dcp grade NAME` or `dcp diffclass NAME` names a concrete difference (`census:`, `witness:`, an M8 / M10 that
is not `(crossed: ...)`, `differs:`, a branch without a proof; `risk=concrete` in `dcp functions`), or your
reading finds a wrong index, field, constant, call or condition: fix the meaning before any allocation work.
Commit it on its own (`<unit>: <name> fix: <what was wrong>`) with the evidence in the message.

## 5. Stop and report
Stop after `items=N` items (byte, fixed or attempt), when nothing is left, or when the user says so. Never stop
inside an item between commits: the tree is clean and `dcp check` says `gate=ok` when you stop. Report: each item
with its outcome (byte / fixed / attempt, and how), the levers that moved code and the ones that never did, dcp or
tool problems met, `dcp progress` before -> after, and the next item as section 2 picks it.

## 6. Orchestrator mode (workers=N)
You do no matching yourself; you keep your context small and never read a worker's transcript.
1. Section 1 yourself (clean tree, build, gate), then `dcp progress`.
2. Per item: start a fresh worker (Agent tool, general-purpose, `model` when given), prompt: "Run the
   dcp-match-loop skill in gildegold with items=1 [order=... shard=...]. Report the item, its outcome, the commits
   and any tooling problem." Wait for it (one worker at a time: they share the checkout). After it, check
   `git status --porcelain` is empty and `dcp check` says `gate=ok`; if not, stop and tell the user.
3. After N items, or when a worker reports nothing left: `dcp progress`, and report each item's outcome in one
   line, the progress before -> after, and the tooling problems the workers named. Stop unless the user asked for
   more rounds.
