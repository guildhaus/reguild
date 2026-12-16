# Data, link and layout notes

For the gapdata, layout and base passes: where data lies, what one object is, how the linker orders things, what
a unit boundary looks like. Not needed to match a function's code (that is `notes/vc6-quick.md` and
`notes/vc6-matching.md`).

### One object or several

- **Never `&X + N` past X**: a constant of another object is its literal (`80.0f`), a field is reached through
  its pointer (`d2_LastWindowPtr->w`), several globals one memset clears are one object (EVTGLOBALS, int[4]), flag
  bytes after a byte are objects of their own, an int at an odd address is a packed struct's field. A memset over
  several globals rewritten as single stores costs the byte match: declare the block as one object.
- **A global the original reloads after an inline `strcpy` into another global** (ours keeps the value in eax, the
  copy loop takes other registers, then a callee-saved cascade, constants 0 / 1 not in registers): the two globals
  are one object; VC6 forgets every field of the object the copied bytes land in. Probe with
  `strcpy((char *)&rec + off, src)` in `dcp try`, then declare the record (sv_SelectPanelObject byte, 86 ins -> 0;
  sv_QuickJump: object, record, two unread ints, contactName).
- **Counters reloaded after a `rep movs` record copy**: counter and array are members of one global struct.
- **`shl eax,2` shared by two loads `[eax+A-4]` / `[eax+A]`** where ours CSEs `lea r,[e*4+A]` and reads
  `[e*4+A-4]`: a negative displacement off the symbol; the object before T (at A-4) and T were one record. Declare
  it (`SVCLIMATE { int seasonClimate; SVWEATHER weather; } sv_Climate`, the old names as field macros in the
  header) and the plain `T.a[h - 1]` matches; every spelling on T's own base: no lever. Do not read the neighbour
  through a cast of the other global: our link pads separate objects (the 0x188-byte record went to +8), dcp
  session wrap flags it as M.layout. (sv_WeatherFrame 11 ins -> byte; the header change also took sv_t's
  ai_TutorialInitChapter3 to byte)
- **A byte of a global `union { int word; unsigned char byte[4]; }` loaded as the dword** (`mov ecx, dword [U];
  xor eax,eax; mov al, ch`, a later `cmp byte [g], cl` reusing it) where the original does `xor eax,eax; mov al,
  byte ptr [U+1]`: the bytes were separate globals. Char-pointer views, casts, bitfields of the union: no lever;
  only a distinct object fixes it (probe: `extern unsigned char probe;` inside the function in a `dcp try`). An
  aligned unsigned char global can still load as `mov ecx, dword; and ecx, 0xff` (ai_SaveOptions' `_itoa(b, ..)`),
  so a `.word & 0xff` spelling elsewhere is no evidence for the union. (ai_ApplyGfxOptions byte, the ai_GfxFloor
  split)
- **Colour keys read as r + g with one `mov eax, dword [key]` (`mov cl, ah`) and b as a byte, where the original
  has `mov ax, word [key+1]` and r as a byte**: the keys were 3-byte objects (no code touches key+3, refs to +0..+2
  only). The 4-byte D2KEY (r, gb, pad) makes VC6 treat the object as a dword container; declare
  `{ unsigned char r; unsigned short gb; }` under pack 1. It is the container effect, not a word at an odd offset.
  Type D2COLKEY in shp.h, owner shp (between shp's 0x6f0450 and d2's 0x6f0458, moved from f3gm); f3gm declares the
  key as an extern of the incomplete `struct D2COLKEY` (it only takes its address). Changing D2KEY in d2_types.h
  (the 3-byte body, a forward typedef, or removing it) moved sv_t's ai_TutorialInitChapter2 / 3 off byte, so the
  old 4-byte D2KEY stays there unused with a comment saying why. (d2_TransparentColour 0x6f0454, marker keys
  0x5fed74 / 0x5fed78; d2_GrabShape16NoRuns, d2_GrabShape24NoRuns, d2_GrabShape16Runs byte; key loads of
  d2_GrabShape8Runs / 24Runs match, other hunks remain)
- **A global 2D array whose row stride is not element_size * count**: declare a block struct. `init_StockBlocks`
  is 0x2a90 bytes per player (0x10 header ints then 0x55 records of 0x80), so `G12STOCK [][0x55]` (stride 0x2a80)
  reads the wrong player's records. Declare `typedef struct { G12STOCK rec[0x55]; char pad[0x10]; } G12STOCKBLOCK;`:
  records first keep the symbol at 0x7d6a70, the tail pad gives the stride, and the chain matches
  (`0x7d6a70 + player * 0x2a90 + i * 0x80`): 330 -> 275 differing instructions.
- **A `mov eax, ds:0xf8f080` the original does not have**: the d2 object table 0xf8f080 is a POINTER global
  (d2_Objs), not an array: write `U_I(U_I(0xf8f080) + off + id * 0x2ec)`, not `U_I(0xf8f080 + off + id * 0x2ec)`
  (0x5d6f40 matched; same for every control-record access of the front-end windows). Caching it in a local
  (`char *obj = (char *)U_I(0xf8f080);`) gives one load for many accesses, as a window with several fields does.
- **`mov reg,addr; add reg,2` where the original has one `mov reg,addr`**: a pointer built from a symbol plus a bias
  is not folded (`char *p = (char *)externdata + 2;`); declare a symbol at the biased address (ls.c's
  gm_PlayerRecordBytes 0x7d5f82, the +2 byte view of gm_PlayerRecords, keeps 0x51a1a0 and 0x51db00 at shape).
- **A hardcoded guard or loop bound is an immediate, not an array end**: d2_OpenForm's view scan compares to the
  literal 0xfb91e4 (0x474376), not d2_Views + 0x30 (0xfb6060); `(int)arr + 0x40 * 0xf8` in a `while (p < ...)` made
  the linker see two disagreeing sites for the array symbol and the masked field differ (0x50d490). A `#define`
  with the numeric address (the instruction in its comment) keeps the immediate and passes Q3.

### Literals, floats and .rdata order

- **Strings and floats**: original text and bits (D3DCHECK text); `__FILE__` via the file's first
  `#line N "D:\\develop\\..."`.
- **Bytes right after a unit's last constant**: its literals. A unit's .rdata is its named constants, then the
  `__real@` COMDATs it is the first in link order to use (the linker keeps the first copy). ch, the first unit with
  float code, holds the shared pool 0x5eb780..0x5eb8dc (1.0f, 255.0f, 0.0f, ...); every unit's `1.0f` reads 0x5eb780
  (the only 4-byte 1.0f outside the tables). Order inside a unit: per function in source order, the literals it is
  the first to use, in reverse order of first use in its code (VC6 prepends; a cl test reproduces it). Simulating
  that over ch's original code predicts the pool except 3 literals that sit earlier (1.0f 0x5eb780, 3.0f 0x5eb790,
  0.4f 0x5eb7b8): functions of ch the linker removed (/OPT:REF) used them first. Ours places ch's pool in that
  order without them. A constant the code loads from memory is another unit's `const` read through an extern
  (ai_CardBack in unk_4a7140), not a header `static const volatile`.
- **A strcpy hunk at the inlined copy, or `link --nonmatching` reporting a `??_C@...` symbol as a data
  conflict**: an invalid escape drops the backslash and shortens the literal. `"misc\Messagebox"` is
  `"miscMessagebox"`; `"\game.INI"` is the 9-byte `"game.INI"` (dword + dword + byte) where `"\\game.INI"` copies
  10 bytes (dword + dword + word). The function still matches (relocations masked), the string data at 0x60ea68
  differs. Write `\\` in the C source.
- **`__LINE__` pushed as an immediate (not masked)**: pin it with `#line N` before the statement. Recovered line
  numbers tell where code sat in the original file (d3_tools.c: 2343, 2348).
- **Pooled float constants are literals**: 0x5eb780.. (ch's pool) and the other units' `__real@` runs are VC6's
  literals, not objects: write `1.0f`, `0.0f`, `0.5`, `1.0`, `100.0f` .. A stand-in object at a pool address
  (the former ai_FloatOne / ai_FloatZero / cm_DoubleHalf / cm_DoubleOne / ai_FloatHundred ..) makes M10 report
  every literal reading it. Turning all 264 uses back into literals: 4664 functions, one fell for good
  (d3sndw_Update), two moved by the declaration set only (ls_ReadSaveHeader, main_RoundReport, G.tiebreak), one rose
  (he_RunNightWatch). A literal the code keeps where a constant would fold (x * 1.0f) is the text's shape, not an
  object: he_AllocBurn's `f = 1.0f` joined with the distance is a float local (fld dword [1.0f]), not ai_FloatOne.
- **Object vs literal at an equal instruction**: an object operand and the literal differ in C2 beyond the bytes:
  d3sndw_Update's `vol * 0.0f` swaps two reloads at the probe loop latch (4 ins; insensitive to the declaration
  set, 32 samples) where any float in memory (extern, static, static const) gives byte. Kept as a commented static
  local; the original's fmul still reads the pooled 0.0f, so its text differs elsewhere (open).

- **Named constants come first in an object** (cl test: a `const` defined after every function still sits at
  offset 0 of the obj's one .rdata section; the `__real@` COMDATs follow in function order). So a named datum
  AFTER literals in the original starts a new object: a unit boundary. Found so: d3_light ends with
  d3_ShadeInit (its 2/pi, 1/1024 before d3_ZAxis), shot (0x5dbc10) splits from menu, grave (0x4ef3c0) from gv
  (ai_CannonBalls then gv's literals then gv_SaleShares), am's literals 0x5ecec0.. then ag_Pairs (amr split off
  at 0x492fd0), amr's literals then ai_CharWalkSteps (amt_ai at 0x4a3a90), grave's literals then gv_RankWorth with
  the .data block gv_Decisions (gs at 0x4f2720). A step at a named datum is the place to look: walk the literals
  before it (their first users' order shows which object they belong to).
- **A const object of 64 bytes or more is 8-aligned** (cl tests: int[15] align 4, int[16] / int[4][4] / a 64-byte
  struct align 8, also inside the section: an int[1] before an int[16] puts it at +8) and makes its obj's
  constant section 8-aligned. A >= 64-byte named datum at an address not 0 mod 8 in the original is several objects
  (gv_ListEntries[4][4] -> four int[4], read with a constant row at four sites).
- **A named int nobody reads between named constants** (0x5ed1ac = 11 after the 11 ai_RingStrides, 0x5edbb0 = 48
  after hmt's literals): a const of the unit (a count) whose readers use the immediate or were removed; declare it
  (ai_RingStrideCount, ai_MissionTypeCount: names / owner guesses, said so), never pad.
- **An index the original clamps to N on an array of N entries** reads the next object (gv_RankWorth[10] reads
  ord's -20.0's low dword): declare the real size, the overrun is the original's; a padding entry moves the
  next unit's data.
- **Named constants keep definition order and pack** (char[2] + char[2] at +0, +2): two 2-byte strings 4 apart in
  .rdata are char[4] (agi_SepSpace / agi_SepQuote); 12-byte vectors 16 apart are D3VECTOR4 (the d3 axes).
- **Values in .rdata in an order no first-use gives** (the first users' addresses jump up and down, or an
  earlier unit reads one) are named constants, not literals; only the sites that read that address use the
  object, the same value elsewhere is a pooled literal (shot's ai_ReachScale 0.1 vs the 0.1f of ai_InitWind).
  An object operand can change C2's CSE: ai_SphereVolume needs `ai_SphereFactor * (size * size * size)`.
- **Literals of functions /OPT:REF removed**: a literal sits in a unit whose code never reads it (d3_tools'
  255.0, 0.002, 0.59f, 4.0f, 0.25, 0.2857 at 0x5eb978..; 100f / 256f / 0.0015625 / 512 at 0x5ebb40..): a removed
  function of that unit used it first. Our link places it with its first surviving user instead; these steps
  stay open (no dead function is invented). Accepted so far: vfs_Ext -32, d3fl_Suffix -24, agi_SepSpace -32,
  d3_ZAxis -24 (d3_tools 0x5eb978..; 6.0f 0x5ebb1c in d3_fl's literals, first user am 0x490ed7; 100f / 256f /
  0.0015625 / 512 around -pi/2 0x5ebb40..), the 100.0f / 0.002 ours puts in d2 / ai (0x5ece08 / 0x5ece30), the
  0.2857 ours puts in cm (0x5edc58: the +8 of amt_TabA .. ord's literals), the 512.0f ours puts in f3gmt
  (0x5ee8e8, first surviving user 0x4ffba4; the original's is 0x5ebb54: the +8 -> +16 at ls_LanguageNames).
- **A main.c GAPDATA block of 4 bytes in .rdata's range with no source user** (only `extern GAPDATA` lines) is a
  pooled literal its users already write: delete it (it sat in .data, +200k off).
- **A header comment edit is a tie-break too**: changing only comments in d3_vec.h / am.h moved sv_t's
  ai_TutorialInitChapter3 / f3gm's gm_FormatAmount off their grade; keep shared headers' text unless needed.
- **datameasure's placed count is not monotonic**: symbols at delta 0 behind two cancelling errors drop out when
  one error is fixed (7 -> 2 at agi_SepSpace); count the steps instead.
- **The .rdata size gap is mostly the library**: of .rdata's -952 at s3's start only -128 was game data (lc's
  unwritten kind masks, gm_SpecialItemGroups in .data); the rest is LIBC objects the original links and ours does
  not (the syserr strings 0x5ef274 .. 0x5ef5a0, SEH scope tables, five more dxguid GUIDs). Compare the game part at
  the first library symbol (c_dfDIKeyboard: ours vs the original's address), not the section size.
- **A named const that is a string literal of the original**: main_DefaultHost "127.0.0.1" sat among main's .data
  strings, ours had it as const char[] in .rdata: write the literal at the user.

### .bss, common block and tentative definitions

- **.bss statics / globals**: need `= 0` to keep declaration order; globals in the original's common block (past
  the last LIBC .bss symbol, gildegold 0x6f3300) are tentative `T x;`, and dcp's D5 accepts a tentative definition
  there.
- **Where the commons are**: a VC6 link puts .bss as each obj's own .bss in link order, then LIBC's, then every
  common symbol as `<common>` (rule: next bullet). In GildeGold LIBC's last .bss symbol ends at 0x6f3300: everything
  above (0x6f3300..0x14ebe84) is common data, tentative definitions in the original. Below it the units' `= 0` /
  static definitions are right.
- **LINK 6.00's common rule** (s7, cl/link tests in a scratch dir, map files): (1) a common belongs to the FIRST
  object in link order that has a tentative definition of it (an extern or a mere reference does not count);
  (2) one group per object, the groups in REVERSE link order of the command-line objects (menu's group first at
  0x6f3300, udp's last at 0x14eaae0), LIBC members' commons after all of them; (3) inside a group the order is
  LINK's name order, not definition order, size or alignment (two-letter names sort by 4*c1 + c2, longer names
  scramble like a hash; definition order only breaks ties): with our invented names the in-group order cannot
  match, the group order and extents can; (4) each common is aligned to the next power of two of its size, at most
  32 (3 -> 4, 12 -> 16, 17..inf -> 32; 609 of our commons follow it exactly); (5) /OPT:REF drops a common no kept
  code references (a unit's own .bss is never dropped).
- **Consequences**: a common-range datum off its common alignment is part of a bigger object (ai_BldCarts at
  0x6f40a4: one 40-byte LCBLDCARTS ai_BldCartList at 0x6f40a0, ai_UpdateBldCarts byte; s8:
  menu's MENUOPTIONS 0x6f35c0, sv's SVQUICKJUMP 0x75e8c0 / SVBAND 0x760440 / SVCLIMATE 0x760480, d3_engine's
  D3CLIPSTATE 0xfc5060, each starting with the small datum before the misaligned one; none is left). A readerless gap
  block in the common range is the alignment pad before the next common: delete it (26 deleted). A datum inside
  another unit's group span is that unit's (move the tentative definition; moves changed no grade); at a boundary
  between two groups pick the neighbour among its users.
- **Codegen of a tentative definition**: `unsigned char x;` loads as a byte (like an extern); a tentative char[4] or
  4-byte struct, and every `= 0` definition, loads as `mov ecx, dword; and ecx, 0xff`. menu's ai_SaveOptions /
  ApplyOptions / OptionsGfxScreen / OptionsGameScreen need the dword at 0x6f35c4 / 0x6f35c8: those bytes were two
  4-byte objects (kept `= 0` until declared so). `__declspec(align(1))` (GAPDATA) turns a tentative definition into
  a .bss definition (no COMM): write a common gap block as plain `unsigned char x[N];`.
- **A short global loaded as a dword and widened** (`mov ecx, dword [d2_ScreenH]; .. sub ecx,eax; mov [m],cx`)
  where the original keeps `mov cx, word [..]; sub cx,ax`: VC6 widens only when it knows the global is 4-aligned
  (its unit defines it); it keeps a short global in a word register through a call-free loop only when the unit
  does not define it. Probe: `extern short probe;` (or `extern unsigned short probe;`) inside the function in a dcp
  try variant. In the common block the original's definition was tentative: write `short d2_ScreenH;` /
  `unsigned short gm_KindObjCount;` (byte, nothing else moved). Moving the `= 0` definitions below the function:
  no lever (C2 sees the whole unit). Below the common block the original defined it in some unit's .bss: look for
  the owner whose code does not touch it (an extern in the user unit). dcp's D5 (decompanion fedde79) fires only
  below the common block and names the block's start. (d2_ScreenH / d2_ScreenW 0xfb9070 / 0xfb9072,
  gm_KindObjCount 0x76fdc4; d2_ResizeWindow, gm_BuildKindObjects byte)
- **Done (s7, s8)**: every game datum above 0x6f3300 is a tentative definition in its group's unit, d3s_EdgeX / EdgeY
  too since decompanion 8cbfa28 (the original reads them at [esi*4+0xfc50d0] / [esi*4+0xfc50e0], two displacements,
  any order works; our link puts EdgeY 0x10 before EdgeX, and M.layout no longer judges a pair of two commons).
- **Measure the common area per group, not by steps**: every symbol of it is a step (name order); compare each
  group's start (s7: from f3gm on -13.0 .. -14.1 KB, before it +68.7 KB = gm_QueryStack in f3gmt's .bss - 13 KB).

- **All-zero initialisers go to .bss** (`int x = 0;`, `= {0}`, a GAPDATA of zeros: our map has them past .data's
  end, as VC6 does). A zero datum inside the original's initialised .data is a pad (the 8-alignment before a
  >= 64-byte datum, a string's NUL / pad) or a member of an initialised object (sv_ViewRectLeft / Top 0 between
  Right / Bottom 694 / 600: one RECT-like object). Zero gap blocks before such an object are pads: delete them.

### Unit boundaries

- **TU evidence from .data**: each obj has one plain .data block of its initialised globals, then its string
  literals as COMDATs in function order; /O2 implies /GF, so identical strings are pooled across TUs. A new
  non-string block marks a new obj; a string sitting in an earlier obj than its only user means a removed function
  of that obj used it. `__LINE__` constants date a file (0x43f needs ~1100 lines of the same file before it).
- **A callee defined above its caller is a two-way probe**, even for nonmatching callers: a big drop in differing
  bytes = same TU; "no change" proves nothing.
  The split itself is the probe: f3gm split at 0x4fe570 dropped gm_BirthDate / gm_UpdateTechTree /
  gm_TitlePeriodServed (the clock functions 0x4fe140 .. no longer above them), at 0x4fe140 nothing fell.
- **A literal or a named const: the codegen decides**: VC6 /O2 shares a load across branches with a literal
  operand but not with a const object (ai_CannonAim: `dt * 1.6f` byte, `dt * ai_CannonZoomSpeed` draft); a value
  amid named .rdata that a byte function needs as a literal ends the named block there: the object's literals
  start (in function order, each function's in reverse order of first use), the next named datum is a new object
  (sv_t / svcannon / svgrave at 0x5eec68 / 0x5eecb0).
- **A short global loaded as a dword** (`mov eax, dword [g]; and eax, 0xffff`) after a split: the user's unit
  defines it; ai_CityStatsPanel fell to draft until ai_StatsChartFlags moved with it (lcamt).
- **Data of other units inside a block go by place**: rt_MapSurface / ai_MapScrollEnabled (lcmap), ai_NextPartyId
  (f3gmt), ai_DragWindow (svgrave), ord_KindTable (f3gm) were defined by their readers' units; the block's object
  owns them.
- **dcp unit split (data)**: it leaves data definitions in place but moves their comment continuation lines into
  the declaration copies (orphan `... */` lines: C2143 at the copy, and the definition's comment then swallows the
  next definitions: unresolved externals). Remove the orphans and restore the continuations from git. Its
  prototype copies can precede the typedef they use (CANNONSCENE): move them below it.
- **A function with NO trailing alignment nops** (the linker's 0xcc right after its last byte, while every /O2
  function carries 0x90 nops inside its own section): compiled with optimization off or for size;
  `#pragma optimize("", off)` (or `("s", on)`, same bytes) around it reproduces it. The 0xcc there is not
  object-boundary evidence. (d2_Unk47d210 / d2_Unk47d710, the inline-asm blitters)

### Headers and views that move code elsewhere

- **A header's type or extern set is a tie-break for other units**: new externs in menu.h moved sv_t's tutorial
  chapters off byte (declare them in the users); changing D2KEY in d2_types.h moved ai_TutorialInitChapter2 / 3
  off byte; the SVCLIMATE header change took ai_TutorialInitChapter3 to byte.
- **A reload order fixed by `volatile`**: before declaring a "new" global, grep its address in include/ (0x6333cc
  was d3.h's `volatile d3_Time`, and the volatile fixed the reload order).

### Ledger and naming rules

- **One name = one address**; one `/* 0xADDR */` comment per declaration, giving the address of the symbol's first
  byte; reach struct members through the type. Two globals in a commutative expression can be swapped with no
  byte change.
- **Before inventing a name for a placeholder callee**, check the other units' headers for a named declaration of
  the same address: d3_Unk44c9d0 was `d3io_LodName` in d3_int_io.h, d3_Unk5fbf78 `d3io_Lod`; the owner's names
  fixed Q2 without a guess (and removed duplicate externs).
- **M8 naming the second of two same-GUID library symbols**: the original wrote that name (strmiids.lib defines
  CLSID_FilterGraph and CLSID_FilgraphManager with one value; mov_Open). Same for the `""` window title: the
  original passes ch_EmptyName (M9), as other units do.
- **A rename must make every declaration agree in the same commit**, or lint's cross-TU X conflict fails the
  pre-commit ledger gate ("declared differently here and elsewhere"; every X conflict is an error, nothing is
  parked). Renaming ai_Unk4fe140 -> gm_AddTime (424 refs) left unk_5d33b0.c's `int gm_AddTime();` (K&R, int
  return): fill in the real prototype (with the file-scope `struct GCLOCK;`).
- **Q7 with a shared K&R declaration**: when other units call the callee with an int address literal
  (`gm_MinutesBetween(rec, 0x770ae0)` in he.c / sv.c / gv.c) neither the shared header nor one .c can carry a
  prototype (cross-TU conflict). The exemption tag must sit on the call line itself:
  `x = f(a, b);  /* @original: ... */` clears Q7, a comment block above the line does not.
- **Q6 counts an address comment above a prototype in any file**: vfs_fwrite (0x430e30) was readable through
  ls.c's foreign `/* 0x430e30, the file read / write ... */`; removing it (ls.c now includes vfs.h) dropped it to
  draft until include/vfs.h described the prototype. When a foreign declaration goes, move its description to the
  defining unit's header.
- **Q2's placeholder regex flags `unkNN` field names used in a body**: an unknown field cannot be typed without a
  meaning; keep one raw access and escalate the field-name gap.
- **`@deep` reasons are parsed by Q5**: a reason containing the word ROUGH fails the draft-marker rule (readable
  -> draft). Word escalation reasons around the markers.

### Link checks

- **Link order (exemeasure's `order:` pairs)**: functions land in the exe in their definition order within the
  obj, except `static` functions: VC6 emits those after their first user, so a static callback defined above its
  creator ends up behind it. The original's callbacks (d3t_*CB, d3_FindObject*CB, ocmd_ParticleCB) sit before
  their creators: they were not static. Write callbacks extern (the codegen is the same). A pair of two extern
  functions is a definition order that differs from the address order in our source. Moved into address order
  (no grade changed): d3_engine, d2, d3_fl, d3_light, hmt, lobby, main, ord, sv_t, lc, sv, gv, he, f3gm (2026-11; he and
  f3gm by moving each local prototype / macro block in front of its first user after the moves: a call before its
  prototype is an implicit `int f()` and a C2371 or a silent prototype loss; check with cl /W3 for C4013). Left:
  am (ai_ChooseSubAction up: 9 byte functions fall, its callers need it below), menu (the option screens / save windows are defined below
  their callers on purpose, see menu.h), and the ICF folds (sv_ReturnZero, ai_AlwaysTrue, ai_MsgNoOp /
  agi_Kind: one body for several names, not an order).

- **"matched sites disagree" for both symbols of two stores of one value to two globals**: VC6's store order is
  not controllable from the C (source order, chained assignment, types, names, declaration order: no lever); the
  masked compare reports "matched" while `dcp link` sees the relocations swapped. Fix: a struct view of the two
  adjacent words (G16TRACKHANDLES { current; copy; }), the stores then relocate to one base with +4 / +0 addends.
- **Two `mov [..],imm` stores of one address into one record without a register CSE**: two identical functions
  folded by the linker (/OPT:ICF), not one symbol; one name assigned twice gives one `mov eax,imm` + register
  stores. (0x4a16f0, unresolved; `xor eax,eax; ret` stub at 0x52a040)

## Checking a unit boundary (verification of the s1-s3 splits)
- Data evidence (named datum after literals, plain data after a string run) proves an object boundary exists; the
  exact function is only bounded by the last user of the old object's data and the first user of the new one's.
- `tools/c2dag/bprobe.py TREE UNIT P..` emulates a split at each P (earlier functions become externals for the
  later ones) and lists the functions whose code changes: a byte function that falls bounds the split from that
  side (grave <= 0x4ef4f0, gs <= 0x4f2720, f3gmt exactly 0x4fe140, svgrave exactly 0x582730). "No change" proves nothing.
- Opposite needs on one callee (one caller byte only if it is known, another only if unknown) prove a boundary
  between them even where no data exists (lcamt: ai_FindUsableGood).
- Pitfalls: a "plain" datum may be a string literal of the original's run (named in our source); a no-reader datum
  can be a literal of a removed function only if it is a float/double; an object without data is invisible to the
  data method.
- Also found so (s4): a run of short strings ("%s", "rt", "wb" ..) closing a unit's strings whose first users are
  all later units: that unit's removed functions (sblib before evt_Path, -24; "gb_" in txt's run): an accepted
  open step. A named int whose bytes spell a string at a string run (ai_Unk5f8b10 = 6251111 = "gb_") is that
  literal: delete it when the users already write the literal.
- A unit's first plain .data datum after the previous unit's strings may have no reader at all (dd_vesa's 5x7
  font, 637 bytes before dd_LastDriver; d3_tools' four corner vectors before d3t_SunFadeStart): declare it with the
  original's bytes; its place in the block is the owner. Not a split by itself (the block's other data decide).
- **A >= 64-byte object is 8-aligned in .data too**: D3VECTOR4[4] at 0x5f341c linked at +4; four D3VECTOR4 objects
  matched. A 64-byte datum at an address not 0 mod 8 is several objects.
- **The common block is grouped per object, in reverse link order** (menu, lcdom, lc, lobby, svgrave's tooltip
  object, svcannon / sv_t, he ..); inside a group the order is LINK's name order (see the common rule). A common
  between two groups can belong to either neighbour.
- **Splitting a header's prototypes into a new unit's header**: replace them in the old header with `#include
  "new.h"` at the same place; removing them (and including new.h in the callers) moved two functions of unrelated
  includers by the declaration set (reg.h from di_input.h).
- **datameasure --sizes** (s5): per obj of our link order the shift over its data and its string literals (placed
  by their bytes in the original). A jump inside one obj ("own") is data of another place; a jump between objs is
  data the original has there. The +6.7 KB of initialised .data were 341 main.c gap blocks holding string literals
  the code also writes (duplicates, 9.9 KB). A gap block whose bytes are only strings already in our map is a
  duplicate: delete it.
- **Plain data after a run of strings = a new object** found so (s5): poker / aip (ai_LeisureActions after poker's
  NPC model strings), he / he_b (he_BuildingModels after 0x568310's "Heilen"), d3_engine / d3_event (d3e_Events
  after "_0"). bprobe found no function in each; the first function was bounded only by the last string user before
  and the first reader after.
- **Blocks hold other units' data by place** (s5): he's block 0x625708.. (he_Find*, ai.c's ai_AmbushSpots, cm.c's
  cm_EventNames), main's 0x624560.. (init_AiTown, cm_Run*, mission's ai_MissionMode / ai_NumPlayers /
  ai_MissionPartner, sv_ViewRect*): moved to the block's unit; no grade moved.
- **A pushed address dcp refs misses**: `dcp refs 0x6248b8` showed no reader, `grep_orig.py 0x6248b8` seven
  functions pushing the char[128] "gamedata/cities" our code wrote as a literal (main_CitiesDir). Before calling
  a datum readerless, grep the original's code for the address.
- **dcp unit split with data definitions after the split point** (d3_engine: its data sit between and after the
  moved functions) removes multi-line comment lines and leaves orphans: 14 errors, 75 "falls". Write such a
  split by hand (old file minus the functions, the tool's head for the new one): no grade moved.
- **tr_Key1 -16** is the same accepted cause as evt_Path -24: sblib's short strings ("wb", "%s\n") that our link
  places with txt, their first surviving user.
- **bprobe.py caches the merged compile** (build/c2dag/unitprobe/bp_base_<tree>_<unit>.pkl), keyed by the unit's
  text since s5's start: an edited unit is recompiled.

### s6 additions
- **A named char array at a unit's string run is that unit's literal** (he / he_b: 10 `char x[N] = "..."` in main.c,
  N the length padded to 4): write the literal at the user, the run then lines up by first use. Turning the arrays
  into literals let M9 compare the text: main.c's "Rohstoff suchen" was "Rohstoffsuchen" in the original.
- **A .data table no code refers to, whose entries point at a unit's functions** (d3_io_a's AGI keyword tables
  0x5fc2c8..0x5fc4cc, 912 bytes): the reader that walked it was removed by /OPT:REF; .data keeps the table and the
  table keeps the callbacks (their only reference). Declare it with the original's bytes (D6 checks each pointer).
  Its initialiser strings come in reverse order of the source (VC6 prepends) and before the functions' literals
  when the table is defined above the functions. An entry pointing into another unit's function is an ICF fold
  of an identical body (the AGI materials' "*DONE*" = bgi_NextMat): reference the kept one, do not invent a copy.
- **A boundary inside a unit pair can be moved by hand** (d3_int_io / d3_io_t at 0x44c510): move the functions
  to the next file's top and edit both boundary lines in decl/text.dcl; the moved functions may need the
  receiving file's missing includes. A .bss gap larger than the 8-alignment of the next datum (d3_LodMissing ..
  d3io_StockPath) reads as an object boundary and can pick the first function where bprobe finds nothing.
- **Including a new header moves tie-breaks by itself**: an empty `#include "d3_event.h"` (guard only) in
  d3_engine.h took d3_mir's d3_MirDrawObject byte -> shape (byte again with 15 unused typedefs): the file / guard
  macro, not the declarations. Expect it on every header split; the build's sweep settles it (commit its row).
- **A block of plain data right before a unit's literals is that unit's**, whoever defines or writes it (the
  light budgets f3init wrote and the ambient colour d3_interface wrote are d3_light's 0x5fcc6c block; d3o_FogScale
  is d3_interface's). Moving such a definition changed no grade; moving its extern between shared headers
  (f3init.h -> d3_interface.h) changed none either.
- **Zero members of an initialised object in .data** (sv_ViewRect {0, 0, 694, 600}): accesses by absolute field
  address cannot tell four ints from a struct; the section can (VC6 puts a zero scalar in .bss). One RECT with the
  old names as field macros in the header; local `extern int` copies of the names must go (the macro breaks them).
- **The common block (s6 count)**: 5 game commons then; s7 made the rest tentative (609 commons now).
- **ai_TutorialInitChapter3 (sv_t)**: every build after an he.h / sv_t change re-sweeps it and stops at shape
  (the baseline goal); `dcp try` with 6 unused typedefs before it still gives byte: restore its tiebreak row.

### s7 additions
- **dcp prints sizes >= 1 MB in hex** (`size=0x00132000`): datameasure skipped those data (cm_RecvPool, txt_Keys ..,
  6.9 MB not counted); its parser takes hex now.
- **A unit-.bss gap no instruction reads** (d2: 10836 bytes after d2_DragActive, 0x6ed9f8..0x6f044c; grep_orig finds
  no reference, no dword of the image points into it): data of removed functions (a unit's .bss survives /OPT:REF, a
  common does not). s8 declared it as d2_UnreadBss[10836] (one unread block of its owner, no invented readers).
- **dcp and commons**: M.layout does not judge a pair of two commons one register expression indexes (decompanion
  8cbfa28: LINK's name order, not ours); a common cl padded (gm_QueryStack: 0x14030 COMM size for 0x14020 bytes)
  takes its declared size as its extent, the pad a D1 warning (toolchain effect); `dcp rename` compiles an object
  with commons again (dbc55e7). ai_RelationMemory's D1 / D8 went away once it was defined in its group's unit (f3gm).

## Decision: commons are placed per group (user, s7)
The order inside an object's common group follows LINK's hash of the original names, which the exe does not hold.
Until everything else matches, a common group counts as placed when its start and extent equal the original's
(tools/exe/datameasure.py "common groups"); the in-group order is not worked. Choosing names that sort into the
original's order (reverse-engineering LINK's name order) is kept for the very end.

### s8 additions
- **cl's COMM size depends on the symbol table, i.e. the names**: VC6 cl wrote COMM _gm_QueryStack 0x14030 for an
  int[20488] (0x14020) when the name hashed next to a big common (ai_Relations); a 2-common test reproduces it (int
  q[20488] + char r[0x90000]: q 0x14030; names swapped: the other one bumped, by (64 - size % 64) / 2 or 0x20). The
  original's layout shows its exact size, so the bump is our name's: pick a true name cl does not pad
  (gm_QueryChildStack). Check a big common's COMM value in the obj (a symbol-table dump) when D1 / C.overlap names
  it with a few bytes over. `dcp rename` patches names into the existing objects: `dcp build --force` recompiles.
- **Below the common area the blocks go by place** (s8 moved 37 data, no grade moved): a datum between two data of
  one obj's .bss block is defined by that obj (d2 block 0x6ed918.. holds gfx / io_text / sv / f3init data; shp's
  0x6f044c.. holds d2_ShpW / ClipLeft; ch / evt / txt / d3_engine / d3_fl / d3_interface / d3_light / d3s / f3gm /
  f3gmt blocks). Keep a char where a defining unit's dword load would be wrong (ai_OwnPlayer in ord).
- **A common group is placed only when every byte below it is**: start = 0x6f3300 needs the units' .bss and the
  .data before it exact. s8 left -2.4 KB below the common area: the .bss start (util_Line) -528 = game .data -356 +
  LIBC .data, then the units' unread holes (qnt -1 KB, d3if_MegaCam's 275, 4-byte holes). Fix those, then extents.
- **datameasure --groups** prints every common group (start and extent deltas); an extent off by a few dozen bytes
  is the in-group name order padding (menu +16 with three commons), not a size error.


### s9 additions
- **A table indexed around 0 reveals its base**: qnt_InitTables writes `[i*4 + 0x631b34]` for i = -255..255 and
  stores 0x631b34 into a pointer: the table spans 0x631738..0x631f34 (511 ints); 8 more bytes before it at the
  8-aligned 0x631730 made it DL1's CLOSEST_INFO c_info (index/r/g/b, distance, squares[511]): QCLOSEST qnt_Closest
  (+1 KB). Our int[256] at the middle address had the loop write below the array.
- **An initialised path buffer**: a string followed by zeros up to the next datum is one char[N] (d2_FormsDir
  "forms\\" is char[256]: 0x5fe608..0x5fe708; main_OpenScreen sprintfs into it). Ours was char[8]: -248.
- **LIBC data with no reader, pulled by a removed function**: syserr.obj's _sys_errlist / _sys_nerr (.data
  0x630740..0x6307f8) and its 43 strings (.rdata 0x5ef274..0x5ef5a0) sit in the original with no reference. A
  call from code /OPT:REF later removes still pulls the member (and its data stays). zlib's gzerror calls
  zstrerror(errno), which is strerror only under HAVE_STRERROR: defining it in gzio.c pulls strerror -> syserr and
  closes .rdata (-809 -> +16) and .data's LIBC part. Check a LIBC gap against members the source's removed code
  could reference before calling it unfixable.
- **Unread .bss holes** (`tools/exe/holes.py LO HI`): a gap between two declared data that is not the
  8-alignment before a >= 64-byte datum (or before the first datum of a unit whose section holds one) and that no
  instruction operand or image dword points into is data of removed functions: declare an unread int block after
  the datum it follows (s9: ~30 blocks in ch .. f3gmt, `<prefix>_UnreadBss`). A gap at a unit boundary goes to the
  unit before it unless alignment says otherwise (d3_interface's 352 bytes start 8-aligned at 0x633758 after
  d3_fl's last byte: a d3_fl block would be 8-aligned to 0x633758 too and overrun).
- **The pooled "" literal in .bss**: twenty units push 0x631090 for "" (ours ch_EmptyName); VC6 places the
  all-zero "" COMDAT in .bss. Ours still has ecmd's ocmd_* "" literal right after ch's block, which fills the
  4 bytes 0x631094 the original has there: do not declare an unread block for them.
- **Unread .data tables between a string run and the next named datum** are the next object's first datum: the
  58 shorts at 0x6116f0 before ord_OrderHandlers (58 pointers) are the handlers' texts (ord_OrderTexts, -120).
- **LIBC member order (open)**: the original's LIBC .text puts strupr / stricmp / strnicmp / mkdir / getcwd / itoa
  at its end (0x5ea986..): the game called the old names (strupr, stricmp ..), which LIBC does not define, so they
  resolve only through OLDNAMES.LIB, and the members are pulled in a later pass. Ours calls _strupr (23 files),
  _stricmp, _strnicmp, .. and pulls them early (bio.c's `strupr` alone moved strupr.obj out of second place).
  fpinit / _file / rand also come in another order (the original: strrchr, fpinit, ftol, fprintf, _file, rand ..;
  ours fprintf, _file before fpinit): the LIBC .data then nets +20 against the original. Not done in s9.
- **Common start reached by cancelling errors (s9 end)**: menu .. main start at the original's address with game
  .data -4 (ai_ShotDrag), LIBC .data +20, the mixed .bss block 0x6f1bf8..0x6f2f98 -68, LIBC .bss +52. Each part
  still needs its own fix.

### s10 additions
- **LINK's library order is the unresolved list's order** (checked member by member, `tools/exe/extorder.py`): the
  list grows in link order, each object's undefined externals in its COFF symbol-table order, and cl writes those
  per function in definition order, inside a function in REVERSE order of first use (`f1 { fprintf(stderr, ..);
  return rand(); }` -> _rand, _fprintf, __iob). A pulled member's own externals go to the end of the list. LIBC's
  .text, .data and .bss each follow that member order.
- **Old CRT names (s10, done)**: a member the original links after every other one (strupr, stricmp, strnicmp,
  mkdir, getcwd at 0x5ea986..) is reached only through OLDNAMES.LIB in LINK's later pass: no object referred to the
  underscore name. The game called `strupr`, `stricmp` / `strcmpi`, `strnicmp`, `mkdir`, `getcwd`, `itoa`
  (xtoa.obj then lands where a LIBC member pulls it, after crtmbox, as in the original). Respelled in 41 files:
  .rdata -> exact (+16 -> 0), .data's end exact, no grade moved. In extorder's output an old name shows with one
  underscore (_strupr), the CRT's own with two (__strupr).
- **LIBC members pulled earlier than any surviving user (open, not reproducible)**: fpinit / ftol before udp's
  fprintf, rand before ch's sprintf, atof and crt0dat right after chc's strncpy (before d3t's chkstk), fwrite
  after sb's fread, fgets before strncmp, toupper before findfile. No surviving function of the objects before
  those points calls them (dcp refs: the first ftol call is ch's 0x402360, the only exit call WinMain's, no early
  code touches crt0dat's .bss): the externals of functions /OPT:REF removed (their symbols stay in the object).
  Effect: LIBC .bss order (ours _file, fpinit, time, strtok, crt0dat ..; the original fpinit, _file, crt0dat,
  time, strtok ..) and its size: ours ends +48 at __fmode, the commons start +64 (32-aligned) after s10's moves.
- **A defined char keeps byte loads where it is only tested / stored**: sv_RunFrame (byte) reads sv_MenuOpen /
  sv_InMissionComplete with `mov al, byte` also when sv.c defines them `= 0`; ai_OwnPlayer defined in f3gmt keeps
  f3gmt's `mov dl / cl / al, byte` loads. Only the widening use loads the dword (sv_UpdateBook's `mov eax, dword
  [sv_BookPhase]`). So a datum's dword load in a unit proves the unit defines it; a byte load proves nothing.
- **The mixed .bss block 0x6f1bf8..0x6f2f98 (done)** is the units after f3gmt in link order, each contiguous:
  f3gmt's tail (ai_PlayerChar), f3init 0x6f1bfc.., ls_SaveSlot, sv 0x6f1c40..0x6f23f8, main 0x6f23f8..0x6f2618
  (he_* data after it: main's or he's), sv_t, svcannon, svgrave, lobby, lcmap (from ai_BauplatzCount 0x6f2688: its
  block is 8-aligned by ai_NewsText), lcdom, lcamt, menu (ai_GfxResolution only). ~45 definitions moved
  (tools/exe/movedef.py), unread holes declared, no grade moved; every game .bss datum below LIBC's sits at its
  original address once .data's end is right.
- **An 8-byte datum is 8-aligned by cl in .bss / .data** even as a union of two DWORDs; a DWORD[2] or a
  pack(4) struct is not. msx_Last at 0x6325b4 (LARGE_INTEGER, used as one by msx_Thread, byte) is therefore not
  an 8-byte LARGE_INTEGER in the original's declaration: open (4 bytes, absorbed by the pad before msx_Tracks).
- **Literals of a removed function in an earlier unit's string run**: main's run holds "%ia[%s]",
  "dummy_Kartentisch_RECHTS_UNTEN", "sonstiges\STADTPUNKT_ANM_K.baf", "sp_STADTPUNKT_K" (0x625150..0x6251d8)
  right after main_ChooseCity's strings; their surviving users are lcamt / lc (ai_CityInfoWindow,
  ai_CreateCityPoint). /GF puts a pooled literal into the first object that uses it, so a main.c function
  /OPT:REF removed used them. The source keeps the literals at the true users: main's block is short by them and
  .data's end is -32 (s10 end). Earlier sessions had filled such places with GAPDATA copies of other units'
  literals (full_data_625150, full_data_62a9f8): those were deleted (the users write the literals).
- **Named char arrays that are literals of the string run**: tools/exe/strdiff.py lists a unit's strings against
  the original's; a string the original has inside the run that ours has as `char x[N] = ".."` in the plain block
  is the literal at its users (s10: main_HomeSweetHome / BeamedHome / RoundTotalFmt / MasterExamLog, lcmap's four
  news keys, lcamt's form names, lcdom's "panel\useobj"; push imm32 or the same inline copy, no grade moved).
  Still named: lobby_ChooseProfessionForm (0x6250b8, main's run, used by lobby only: same removed-function case),
  ai_CharNameFmt / ai_FmtLabel (0x62a564 / 0x62a56c, svgrave's run; svgrave keeps them as objects for its code).
- **A readerless table between a unit's last literal and the next unit's first datum** is the next unit's first
  datum: menu_UnreadData[240] 0x62d6c8 (after lcamt's "special\uni", before ai_ScreenModes); ai_DomizilCount
  0x62cb58 directly after ai_DomizilTable is lcdom's, with 88 readerless bytes after it.
- **Open for s11 (.data)**: svgrave's .data looks like two objects (ai_GraveChatterAt 0x62a538 + strings, then a
  second plain block ai_DragWindow 0x62a8cc..): a unit boundary inside svgrave (the s4 question); menu's
  ai_PokerUi 0x62dda0 sits after menu's strings (another object's plain block?), the menu option form strings and
  "Gamedata/saves/GILDE_SAVEGAME_%i.SAV" stand earlier in the original's run; the .data steps before main
  (evt -24, tr -16, d3_event -64 .. rd -72, the cm / f3gm / f3gmt / sv named arrays) are untouched.

### s11 additions
- **One obj's .data is its plain block, then its literals, even with data defined between functions** (cl test,
  scratch: `int a1 = 1; f() {"string_of_f"} int b1 = 2; g() {"string_of_g"} int c1 = 3;` -> a1 b1 c1, then the two
  strings). So a plain datum after a string run is a new object, wherever the source defines it.
- **Finding the objects of a unit**: `tools/exe/blockusers.py UNIT LO:HI:LABEL ..` labels each plain block + run and
  prints per function the blocks its original code reads; the users change at the boundary. Found so (s11):
  anm / rd at 0x4bc5a0 ("dummy_TUER" closes anm's run before rd's veg_Types: rd_DoorPos .. rd_RandomNamedObject
  are anm's), cmdump (ai_CharKindNames 0x60eae0, ai_DumpPerson* 0x4e58e0..), svtip (ai_DragWindow 0x62a8cc,
  0x587e00..), pokerwin (ai_PokerUi 0x62dda0, 0x5d9de0..). Each with bprobe: no change.
- **The common block confirms a split**: the first rows 0x6f3300 / 0x6f3500 / 0x6f35c0 were ai_EffectState (shot's
  ai_InitWind), ai_PokerState (pokerwin), ai_Options (menu): three objects in reverse link order. Defined all in
  menu.c, the group's extent was +16; per object all three are exact.
- **cm is four objects by its .data, but the code disagrees (open)**: cm_SpeedTick .. cm_Checks + strings up to
  cm_LobbyAddChat's "%s %s" (0x60c7b8); ai_WeaponRecordData / cm_DefenseFactor .. cm_FightButton 0x60c7c0 + the
  fight strings (first user ai_FindWeaponRecord 0x4cd9d0); cm_DialogFrameFlags .. cm_DialogLength 0x60d360 + the
  scene strings (first user cm_DrawFightTime 0x4d8b50); ai_CharKindNames (done: cmdump). bprobe at 0x4cd9d0 makes
  cm_FightWeaponLoss byte -> 31 ins, cm_LayBombAction / cm_ThrowBombAction byte -> 1: the fight code needs to know
  cm_AddFieldValues (0x4c3d00, A's start): `dcp try` with only that callee made an unknown external: draft 63 ins
  (slots: VC6 sees that v does not escape). The fight object of the original therefore defined (or included) a
  copy of cm_AddFieldValues that /OPT:ICF folded into A's (a header-defined static or a shared include): not
  settled, no split made. The scene part (0x4d8b50..) has no byte fall at its boundary (RunBirth / RunAuction /
  ExecCutscene distances grow).
- **Named char arrays inside a string run are literals** (continued from s10): cm_WalkToDummyWhy (strcpy of the
  literal: the same mov ecx,5 / rep movsd), cm_TextNewline "$A" (10 users across units: the first user's object
  holds the pooled literal), ai_CharNameFmt "%1N3" / ai_FmtLabel "%s:" (svgrave's run), lobby_FmtName ..
  FmtChatShout (lobby's run, first-use order), lobby_ChooseProfessionForm (main's run: a removed main function, the
  literal now with its surviving user lobby, +24 accepted). Single chars at a string run's pad
  (ai_Unk60dd24 = '0' ..) are the pooled "0" / "1" / "2": delete them when the users write the literals.
- **A string of an earlier unit's run whose only surviving user is later is a removed function's literal**
  (s11 more): d3d_D3D->lpVtbl->EvictManagedTextures text in d3_engine's run (user d3_interface; d3_engine -48 /
  d3_interface +48 cancel), "FULLSCREEN" / "DIRECTWINDOW" in d3_io_t's run (user WinMain), "!bk_" / "bk_" in rd's
  run (users f3init / lc). Accepted, like s10's.
- **A LARGE_INTEGER at 4 mod 8**: cl test: `#pragma pack(4)` before `#include <windows.h>` declares winnt.h's
  LARGE_INTEGER 4-aligned (the CRT headers push their own packing; struct { __int64 } and double stay 8-aligned).
  msx.c sets it: msx_Last 0x6325b4 placed, every msx function byte.
- **A common group's extent off by less than the largest alignment pad** can be the in-group name order alone
  (lcdom -24: its commons' pads 12 / 28 / 24 depend on the order). Not a size error until the names are settled.
- **Removing a shared header's extern moves tie-breaks** (as before): cm.h's two externs took ls_ReadSaveHeader byte
  -> shape (proven byte under a declaration set), sv_t.c's took ai_TutorialInitChapter2 byte -> shape, lobby.h's
  took main_RoundReport shape -> byte.
- **State at s11's end**: steps 61 -> 48 (no .bss step below the common area); .data end -48 (only the accepted
  removed-function literals); the common area starts at +0 (s10: +32): shot, pokerwin, menu, lc, lobby, svtip,
  svgrave placed by start and extent. Open: cm's fight / scene objects (above), lcdom's group extent (name
  order), f3gm (gm_TagTmp +22108, gm_BoyHead), f3gmt (gm_BQType .. gm_RankLogFormat -608), sv (sv_FramesPerTick ..
  sv_BarToggle), d2_PointerSprite / d2_HoverX, amt_TabA +8, the early accepted steps.

### s12 additions
- **(Superseded by "Whole-exe: .text placement": the survivor is the first after an unstable qsort, statics fold
  with statics.)** LINK 6.00.8447 /OPT:ICF keeps the LAST copy in link order and folds only external COMDATs (cl/link test,
  scratch: a.obj / b.obj each with an identical function between two distinct ones; the surviving body sits at
  b.obj's place under both names, with the objects swapped at a.obj's; a `static` copy is never folded, even with
  identical bytes and relocations). So a function at an earlier object's address can't be the folded twin of a
  later object's copy, and a static twin would stay in the exe as a second body.
- **The cm conflict was our C, not the boundary**: the fight code needed cm_AddFieldValues (0x4c3d00) defined in its
  unit only because its sent values were function-scope locals other statements share. With the callee unknown
  (`dcp try`: a local prototype of `cm_AddFieldValuesX` + `#define cm_AddFieldValues cm_AddFieldValuesX` inside the
  function), VC6 treats the address as escaping and orders the loads after the store / drops the register. A value
  sent by address to a message builder (cm_AddFieldValues / AddFieldValue / AddFieldDelta) is the sending block's own
  local (`{ int vv = -1; cm_BeginFieldBlock(..); cm_AddFieldValues(.., &vv); .. }`), or one variable for one meaning
  (cm_FightWeaponLoss: `char v = 1`, `v = -neg` on the loss path; the original's one slot holds both). Written so the
  functions are byte with the callee known AND unknown, and the split is free. The probe for any "the callee must be
  known" fall: make that one callee an unknown external in a `dcp try`, then look for the plain local that makes the
  unknown form byte. (cm_ExecCutscene shape -> byte, cm_RunAuction 62 -> 36 ins on the way.)
- **cm is three objects** (A 0x4c3180.., fight 0x4cd9d0.., scene 0x4d8b50..; cmdump since s11): .data blocks, the .bss
  blocks (0x6f0cd0 / 0x6f0ce0 / 0x6f0d68) and the common groups (scene 0x925510.., fight 0x930380.., cm 0x935da0..)
  agree. A common read only by an earlier object can lie in a later object's group (cm_OrderTicks, read by
  cmfight's cm_RunCutOrders, in the scene group): that object defined it tentatively, the reader only declared it.
- **The pair test of the common area** (`tools/exe/commongaps.py`): between two neighbouring commons of the original
  the gap must equal LINK's alignment pad of the second (next power of two of its size, max 32), whatever the name
  order. A larger gap with no reader is the first object's own space (an unreferenced common is dropped by
  /OPT:REF, so it can't be a datum of its own): kb_Map / kb_Down / kb_Pressed [512], main_NetSaveName 257..288 bytes,
  D3DZBUFCTX 65..80 (its twin D3DTEXFMTCTX is 0x50). A pad the next one's size can't explain means the next one is
  bigger: cm_LobbyStateFlags is a 17..32-byte object (open / changed / closed: cm_LobbyState hands out its address);
  snd_TimeCopy + the seven rain loops 8 apart are one 72-byte object (SNDRAIN). Check the codegen before taking a
  merge: cm_LobbyChat + cm_LobbyChatNext as one ring object took cm_LobbyAddChat byte -> draft (the original keeps
  the index in a register across the line stores: two objects); SNDRAIN moved nothing.
- **The +32 after huge commons is cl's COMM bump** (ai_Evidence, d3_Noise, txt_Keys / Random / Names / Ptrs,
  ch_Ground0): it depends on the original names (s8), commongaps lists it as unexplained; leave it for the naming end.
- **A common another object owns can't be written yet** (decompanion bug-reports/common-owned-by-another-unit.md):
  d3s_EdgeX / EdgeY lie in d3_engine's group (d3_engine tentatively defined them too, first in link order), but
  defining them in d3_engine.c fails dcp link's M.layout (the pair exemption needs the reader's unit to define them)
  and defining them in both units fails L.src (two definitions). Left in d3s.c.
- **Named char arrays of a later unit inside an earlier unit's run** (gm_TagTmp "tmp" in cm's run, f3gmt's
  "f3_gm:lp..INST / PROT" tags and the rank log format in f3gmt's run): literals at the users, as s10 / s11.
  A replacement through Python's re.sub turns `\366` into the raw byte: write escapes with str.replace or check
  the line afterwards.
- **Unread .data inside a plain block** (holes.py --section data, plus an image dword scan): f3gmt 0x61a65c (16
  bytes), sv 0x623858 / 0x62389c, gfx 0x5febd8, and sv's first datum 0x623780 (int[3] after ls's last string):
  declared with the original's bytes. With them .data's end is exact (the s11 "-48 accepted" was these, not only
  removed-function literals), and every datum below LIBC's .bss sits at its address (765).
- **State at s12's end**: steps 47 -> 36; .rdata and .data ends exact; the common area now starts at +64: LIBC's .bss
  (+48 at __fmode, s10's open member order: fpinit / _file / crt0dat pulled by removed functions' externals), which
  the old .data -48 had cancelled. So no group is "placed" until that is fixed; the extents are the measure:
  commongaps finds no unexplained pair except cl's bumps; groups outside the name-order range: amt (the bump), txt /
  ch (bumps), d3s (EdgeX / EdgeY above).

### s13 additions
- **LIBC's .bss member by member** (`tools/exe/libbss.py`): the map lists only public symbols, so a member's static
  .bss (strerror's errmsg, time's caches, asctime's buf, cvt's g_*) is invisible there. The tool reads every
  member's .bss size / alignment from LIBC.LIB, takes our load order from a `link /VERBOSE` rerun of link.rsp in a
  scratch directory ("Found SYM / Referenced in OBJ / Loaded LIBC.LIB(member)"; `--pulls` prints it) and lays it out;
  the result equals our map at every public symbol. LINK aligns each member's .bss section on its own (time, cfin,
  cfout, tzset, gmtime 8; 87cdisp 16). The original's runs come from `dcp answers`; its open runs are members with
  no public symbol (_file's _cflush, _newmode, nlsdata2 + ncommode, txtmode) and pads. With the original's member
  order (`--order`) the simulation ends exactly at 0x6f3300 and puts every named member at its original address.
- **The +64 of the common area, completely**: our LIBC .bss ends +48 (0x6f3330), the first common (shot's 496 bytes)
  is 32-aligned -> 0x6f3340. The +48 = strerror.obj's 40-byte .bss (ours only) + 8 bytes of alignment pads from the
  member order. Each half alone keeps the start off (without strerror: end 0x6f3310 -> commons +32; the original
  order with strerror: end 0x6f3328 -> +64). Member by member, ours / original:
  _file 4 / fpinit 8 (ours: _file first; fprintf, which pulls _file, before ch's __fltused), time 24 al8 + strtok 4
  before crt0dat 76 (original: crt0dat first, so no pad before time), strerror 40 (original: absent), wincrt0 12,
  _sftbuf 8 before cvt 13 (original cvt first: fpinit's externals before fprintf's), 87cdisp 9 al16, cfin 24 al8 late
  (ours: pulled by atof's externals after evt; original right after 87cdisp: atof pulled early), then the same
  handler .. a_cmp in both.
- **The same LIBC member set except strerror.obj** (members with .bss / .data; cprintf / woutput / wwincrt0 /
  cscanf / fgetc / mbsdup / wsetenv in `dcp answers` are ambiguous attributions of output / input / wincrt0 code).
  The original links syserr.obj (its .data after dosmap, i.e. pulled by a LIBC member's external in LINK's second
  wave, not by a game object) but neither strerror.obj (40) nor _strerr.obj (134 .bss): of the four members that
  reference _sys_errlist (strerror, _strerr, perror, wperror) only perror / wperror have no .bss, and their text is
  discarded by /OPT:REF with the caller. So a removed function called perror(); gzio's HAVE_STRERROR is a stand-in
  that gets syserr's data (the s9 fix, worth .rdata 809 / .data 180 and the whole game .bss position) at +40 .bss.
  Not fixable without inventing the perror call (decision: no invented dead functions).
- **Every LIBC order difference is a removed function's** (re-checked with the pull triggers): fpinit / ftol before
  udp's fprintf (util or udp: a float -> int in removed code; no surviving function there touches a float), rand
  right after udp's __iob and before ch's sprintf (ch's first rand, line 1441, is far below its first sprintf, line
  528: a removed function of udp or of ch above ch_UpdateLowPoly), atof + crt0dat right after chc's strncpy (chc / kb), fwrite after sb's fread, fgets
  before txt's strncmp. No respelling in a surviving function reproduces any of them.
- **Common extents (s13 re-check)**: every group lies inside its name-order range except amt, txt, ch (cl's +32 bump
  after a huge common, s12). So the total +448 = +64 start + name-order pads + bumps; no extent is a size error.
- **State at s13's end**: unchanged layout (36 steps, total +448, 0 groups placed); the +64 is explained to the byte
  and is not reachable without the removed functions. The remaining .data steps re-checked by strdiff are the
  accepted removed-function literal class ("SHAPBANK" and "..." in d2's run: the only surviving SHAPBANK user is
  shp's d2_BankAppendShape, "..." has no surviving game user; main's run; "!bk_" / "bk_" in rd; am's run: "Keine
  Methode" 0x600354 has no reader, 0x600464 / 0x600478 only cm / amt / lc readers, "gb_" is txt's). Not re-checked:
  cmdump ("handwerker3_MANN" / "buerger2_MANN" order, "!vg_").

### s14 additions (whole-exe data)
- **Align the raw bytes, not the symbols**: a dword-level difflib of the original's range against ours (code
  pointers 0x401000..0x5eb000 and data pointers as wildcards) names every insert / delete between two steps, string
  or float; then `grep -l ADDR build/orig-asm/*.asm` per moved datum gives its readers. A datum whose readers are all
  in later units, inside an earlier unit's run, is a removed function's literal (s14 re-checked every step that way).
- **An 8-byte datum in .rdata at 4 mod 8, or a unit's .rdata starting at 4 mod 8, is no __int64**: he's
  he_FounderOdds starts at 0x5eebc4, so the mask after it is `const unsigned int[2] {low, high}` (an `unsigned
  __int64` 8-aligned he's section: +8 before he_FounderOdds). Masks the code tests as two immediates
  (`lo & 0x807c4110 || hi & 1`) still leave the named const in .rdata, unread: he_ReaperKinds 0x5eebd8,
  he_MeetingKinds 0x5eec48 (he_b's first .rdata datum, after he's last literal 1850.0f).
- **A float literal in a double expression read as `fmul dword [lit]`**: VC6 converts a literal to double at
  compile time (`(1.0 - a) * -666.67f` gives fmul qword of a new __real@c084..), a `static const float` gives the
  dword form but sits first among the unit's named .rdata (cl test: a function-scope static const is in the obj's
  main .rdata section too). The original's operand sits inside the function's literal run, so it is a float
  product: `(float)(1.0 - a) * -666.6667f` (no store / reload under /O2): sv_MouseCamera byte, the literal at
  0x5eeb78.
- **A zero tail inside initialised .data belongs to the object before it** (all-zero data go to .bss, so no zero
  datum of its own can sit there): hst_ListModes "_SET" "_USE" with zeros up to 0x601b10 is char[3][5] like
  hst_Modes (+4, the hst steps gone).
- **A >= 64-byte array at 4 mod 8 in .data is two objects** (again): ai_TutorialStateNames char *[18] at 0x6291b4
  -> [13] tutorial states + [5] bezier animation states (ai_TutorialBezierNames 0x6291e8); the strings stay in
  reverse source order. The new global moved sv_t's tie-break (Chapter2 shape -> byte, Chapter3 shape -> draft):
  removing one unused extern above them (gm_MoodRanges) restored both (the symbol count, s6 / matching notes).
- **A data value bug shows only in a byte compare of each named datum** (pointers masked): sv_SkyKeysAlt[6].w was
  0.0 for the original's 472.0 (the only one of 1150 named data).
- **An unread .bss hole re-read after a shift change**: d3_UnreadBss2 is 12 bytes from 0x633460 (after
  d3_NoTextures 0x63345d), not 8 from 0x633464: s9's reading was under a +4 that the .data end then hid.
- **The steps that remain are the removed-function class** (each with its readers): .rdata d3_tools 255.0 /
  0.002 / 0.59f / 4.0f / 0.25 / 0.2857 (readers d3_engine, ai, d3_interface, am, d3_light, cmfight), 100f / 256f /
  0.0015625f / 512f around -pi/2 (d2.., he, he, f3gmt), 6.0f in d3_fl's run (am), sv's 1.47 (he_b), he's 1850.0f
  (he_b), lc's 0.0013333 (lcdom); after the fixes the game .rdata holds exactly the original's literals plus 8 more
  zero pads (+32 at its end), all from those literals' 8-alignment at their first surviving user. .data: sblib's
  "%s" / "rt" / "%s\n" / "wb" / "." (evt, tr), "gb_" (txt), d3_engine's EvictManagedTextures text, d3_io_t's
  FULLSCREEN / DIRECTWINDOW and its ".TXS" / ".BGF" before d3iot_LoadTexSet's own text (a removed function between
  DeleteStockObject and LoadTexSet), d2's SHAPBANK / "...", am's "Keine Methode" (no reader at all), rd's "!bk_" /
  "bk_", cmscene's "!vg_" / "vg_" / "pfl_" (f3init / lc) and "handwerker3_MANN" / "buerger2_MANN" first used
  between cm_DrawFightTime and cm_RunCouncilSession (only cm_RunAuction / ai_ShowBldCarts read them), main's
  "%ia[%s]" / Kartentisch / STADTPUNKT / CHOOSEPROFESSION / wimpel order, lc's "Handel\Handel_Transport"
  (lcdom), lcdom's "special\training" before ai_EquipWindow's text. Alignment-only steps follow from them
  (d2_ShpDataOfs .. ai_PlayerCountYear: a 77-byte string 8-aligned at another shift; snd_VoiceVolume: snd's
  8-aligned block). The .bss -16 is the .data end -12 (game -16: the two readerless strings; LIBC +4, s13).
- **Not data**: the menu option-form strings ("Gamedata/saves/GILDE_SAVEGAME_%i.SAV", menu\options_gfx / sfx /
  game, NeuesUpgrade_s, the gypsy window texts) stand where menu's functions stand in address order; ours defines
  the option screens below their callers (menu.h), so the run follows the function placement.
- **State at s14's end**: steps 37 -> 32, symbols at their address 78 -> 72 (not monotonic: the old .rdata tail +8
  was -16 of missing masks cancelling +24 of pads).

### s16 additions (removed functions for data)
- **The comment form dcp accepts**: a function with no address needs `/* unlinked, ...` (dcp's L.src regex is
  `\A\s*unlinked`), so a removed function carries `/* unlinked, removed by /OPT:REF: <evidence> */`: which literal
  or string it is the first user of, between which neighbours of the original's run, and its first surviving user.
  No address in it. One function per piece of evidence, as small as the evidence allows.
- **Literal and string order (cl tests)**: `__real@` and `??_C@` COMDATs go to the first object in link order that
  uses them; inside it in function definition order; inside a function in the REVERSE of first use in the generated
  code (arguments push right to left, so `g("a1", "a2")` gives a1, a2; `a || b || c` of three strncmp gives c, b, a).
  A removed function's literal stays when a surviving user exists elsewhere (only the place changes); a literal no
  function survives to read goes with /OPT:REF. So a readerless text the original still holds is no string literal
  but an initialised array (amt_ai's "Keine Methode": `char ai_NoMethodText[]`, in the unit's .data before its
  strings) or a datum of the unit's .data (d3_wr_io's 01 01).
- **cl pitfalls for float literals**: a constant only stored goes in as an immediate (no COMDAT), it must be loaded
  (fmul / fcomp); VC6 folds constant chains (`x / 256.0f * 100.0f` -> `x * 0.390625`, `l * 256.0f / 100.0f` -> 2.56)
  and turns a division by a constant into the reciprocal's multiply (`/ 100.0f` -> 0.01f); unsigned -> double needs
  no literal. `__fltused` comes only with a real FP operation: a bare `(int)x` gives `__ftol` alone.
- **External symbol order**: the undefined externals of an object stand in its symbol table per function in
  definition order, inside a function in reverse first use; LINK pulls LIBC members over that list (all game
  externals first, then the members' own externals in waves; libbss --pulls models it). A member pulled later
  lands later in every section: syserr.obj (the _sys_errlist texts, .rdata 0x5ef274; .data pointer table) loads
  after common.obj only when its puller (perror.obj, whose code /OPT:REF drops) is first referenced after acos
  (d3_CreateObject, d3_engine): the game's perror call is in d3_io_t (d3iot_MeshFilesExist), not in vfs.
  remove (unlink.obj) loads dosmap.obj; strerror.obj (gzio's HAVE_STRERROR) is not the original's.
- **A game string can replace a LIBC one**: game strings are `??_C@` COMDATs in .data; when a game object defines
  the same COMDAT as a LIBC member (`??_C@_03NAME@?4?4?4?$AA@`, "..."), the first definition wins and LIBC's
  .rdata copy goes: the original has no "..." among assert.obj's strings because d2's removed d2_ShortenText holds
  it in .data.
- **Not removed functions, other layout**: the readerless 01 01 before the wr_object text (0x5fbe88) is the first
  .data datum of a TU of its own: d3_WriteObject .. d3_SaveScene (0x44a2c0..0x44abb0) split from d3_interface into
  d3_wr_io (`dcp unit split`); in d3_int_io instead rd_object falls (it then sees d3_SceneVersion's body). The 4
  zero bytes before d3_light's strings are d3_AmbientColor's w (D3VECTOR4).
- **Removed functions shift VC6's tie-breaks**: every new string literal (and file-scope symbol) before a function
  moves the running symbol ordinal (period 64) of everything after it; locals do not count. cmscene's
  "handwerker3_MANN" / "buerger2_MANN" (any form, any place between cm_DrawFightTime and cm_RunCouncilSession) put
  cm_RunCouncilSession to draft and cm_RunTrial to shape; only +12 / +13 / +16.. extra symbols bring them back (no
  plausible body has them). lc's "Handel\Handel_Transport" (between the contact listener and ai_FarTradeContact)
  puts ai_TradeSearchWindow to shape (a reload order) and no symbol-count shift brings it back (dcp headers sweep):
  both steps stay open (ai_MapScrollEnabled -24 .. ai_AmountTabs, cmscene's run +36 inside its own strings).
- **d3sndw_Update's zero**: the original's fmul reads the pooled 0.0f (0x5eb788); the literal gives 4 bytes of
  reload order (shape, every form), a named datum is M8 (draft), so the function static stays and costs 4 bytes of
  .bss after d3sndw_Scene (dd_DevCombo +4; LIBC .bss +8, its end +16, the common area +32 behind it).
- **ICF**: every removed function enters the /OPT:ICF array and reshuffles the survivors: the at-address count
  jumps (147 / 1960 / 1188 / 1086 / 147 in this session) and the order pairs move between 3 and 4; read the pairs,
  never the count.
- **State at s16's end**: datameasure steps 32 -> 5 (two of them lc's, one d3_snd's, bio_CrcTable / ai_AmountTabs
  are delta 0), symbols at their address 72 -> 489; game .rdata and .data have the original's sizes; .rdata
  differs only in the import tables and the strmiids GUID order (CLSID_FilgraphManager last in the original: each
  GUID is its own strmiids.lib member, pulled in LINK's own order); .data in cmscene's / lc's two runs and the code
  pointers (.text not at its addresses).

### Whole-exe: .text placement
- **How LINK 6.00.8447 /OPT:ICF picks the survivor** (read from LINK.EXE with Ghidra: 0x4627e0 pushes, 0x433690
  sorts, 0x433fd0 folds, 0x434630 prints /VERBOSE; checked against `link /VERBOSE` of the whole exe, every group and
  its member order): in pass 1 every code COMDAT (executable, size > 0, not `_$E..`) is appended to one array in
  load order: the command-line objects in order, each object's COMDATs in symbol-table order, then the library
  members in load order (the `Loaded LIB(member)` lines of /VERBOSE; LIBC's code COMDATs and the thunk COMDATs of
  old long-format import members such as DXSDK61's ddraw.lib count, short-format imports do not). The array is
  sorted with msvcrt's qsort (not stable) by (raw size, relocation count) only; then within each run of equal keys
  every later identical copy folds into the earlier one. So the survivor is the identical copy that the unstable
  qsort leaves first, a function of the WHOLE array: adding or removing one COMDAT anywhere reshuffles every group,
  moving a function inside its object rarely does. Functions /OPT:REF discards stay in the array with their keys
  (the original's removed functions were in it too). Identity needs the same bytes, relocation targets and
  storage class: a static COMDAT folds only with static ones (main_CheckCD; the s12 "a static copy is never
  folded" was wrong: two statics fold, a static and an external do not). Simulator and the qsort through ctypes:
  scratch `text/sim3.py`, `treesim.py` (the session's scratch dir; rebuild from this description).
- **The exe's two `ret` bodies are the two storage classes**: 0x44ee40 (d3io_NoopCallback, reached from d2, gfx,
  cmscene, main, lobby, he, he_b, d3_engine) and 0x4b70f0 (ai_MsgNoOp, reached from _tr_init and f3init). zlib's
  tr_static_init is `local` (static), so rmsg's ai_MsgNoOp and f3init's two empty calls are static too (kept).
- **amr | amr_b at 0x495ce0**: ai_ChooseSubAction (0x495a50) defined above its callers in one file changes eleven
  byte callers (VC6 learns that it lets neither out pointer escape and moves the callers' out-record stores behind
  the argument pushes); the original's callers did not see its body: a TU boundary between 0x495a50 and 0x4960b0
  (an escape of o1 and o2 in its text, dead code included, also keeps them byte; the boundary is the plain reading).
- **menu in address order**: the option screens, save windows and gypsy / theatre listeners were defined below
  their callers only while their bodies were side-effect-free stubs; with the real bodies every function stays byte
  in address order (three prototypes moved up), and menu's string run follows.
- **Removed functions (user decision, s15)**: a function the original had and /OPT:REF removed may be written
  when concrete evidence shows the original had it (definition-order position, literals, library pulls, ICF twins):
  plausible 2001 code with an address-less `/* removed by /OPT:REF: <evidence> */` comment; gate ok, no grade
  falls. Its body never reaches the exe, but its COMDAT stays in the /OPT:ICF array with its (size, relocations)
  key, so every removed function also reshuffles every ICF group (see the survivor bullet above).
- **The ICF survivors are not fixable yet (s15)**: wanted d3io_NoopCallback (`ret`, extern), sv_ReturnZero
  (`xor eax,eax; ret`), ai_AlwaysTrue (`mov eax,1; ret`), ai_MsgNoOp (`ret`, static); the tree gives
  cm_SceneNothing, evtc_Print, d3e_NoHandler, tr_static_init (4 order pairs). With only the surviving functions
  no layout reaches them: every single twin move inside its object (1879), every drop of up to 3 twins (4991,
  best 3 of 4, sv_ReturnZero never first) and 1.95M single inserted COMDATs (every command-line position x keys
  (16a, b)) give no 4 of 4; the winners are bimodal (ret: cm_SceneNothing or d2_ScrolledNotify; xor:
  ai_MayorUpgradeExec or evtc_Print). A hill climb over 3..5 inserted removed-function COMDATs (object boundary,
  size, no relocations; 6 runs x 200 rounds x 60 candidates, checked against a real link with naked dummy objects)
  gets d3io_NoopCallback and ai_AlwaysTrue first, but never sv_ReturnZero (best: 3rd of 20) together with
  ai_MsgNoOp (always last of the 4 statics). So the survivors need the original's own array (its removed
  functions and their places, not known), and no evidence picks a fitted one; any key change anywhere (d3fl_Draw's
  +16, the three functions below byte, any later removed function) reshuffles every group again. The survivors
  are therefore the last layout step, after every size is final. Until then the at-address count is dominated by
  this chaos (2558 -> 3714 -> 147 from a single storage-class or TU change) and by d3fl_Draw's +16 at 0x446180
  that ripples to the end of .text once the `ret` group survives in d3_io; read the order pairs instead of the count. Pitfall for helpers: VC6's static LIBC
  qsort (/ML) sorts differently from msvcrt.dll's, which LINK uses; build sort helpers /MD or use ctypes.

### Whole-exe: imports and header
- **Descriptor order** (import directory) = the order LINK pulls each `__IMPORT_DESCRIPTOR_x` = the import
  libraries' command-line order: KERNEL32, USER32, GDI32, ADVAPI32, ole32, WINMM, WS2_32, DINPUT, mss32, DDRAW
  (the AppWizard list kernel32 user32 gdi32 advapi32 ole32 + winmm ws2_32 dinput mss32 ddraw). dcp sorts the
  import libraries alphabetically, hence ours. Wanted line: `kernel32 user32 gdi32 advapi32 ole32 winmm ws2_32
  DINPUT.LIB mss32 ddraw dxguid strmiids` (LIBC may stay last or go: it is a default library, output identical;
  DXSDK61's dinput.lib behind VC98's DINPUT.LIB adds nothing). The long /INCLUDE list changes nothing (byte-equal
  exe without it). Import libraries before LIBC also drop the 10 bytes of padding after the `_RtlUnwind@16` thunk
  (strupr.obj at 0x5ea986 as in the original).
- **Hint/name strings and DLL names** (.idata$6) lie in pull order, never sorted: per library search one batch, a
  DLL's imports in first-reference order (object link order, then the object's symbol-table index), its DLL name
  after its first batch; KERNEL32's second batch (LIBC's imports) follows DDRAW's name. With the library order
  above the string area is byte-equal.
- **Hints**: the original's libraries are a 2003 Platform SDK and DX 8.x (FreeConsole 236 / ours 177;
  DirectDrawEnumerateExA 11 / DXSDK61's 10). A copy of the stock short-format library with the hint word
  (import header offset 16) set to the image's hint gives them; the copy must keep the stock file name
  (kernel32.lib), else LIBC's `/DEFAULTLIB:kernel32.lib` opens VC98's and LIBC's imports keep the old hints.
  ddraw needs a short library from the image with the decorated symbol (`_DirectDrawCreate@12`, name type
  UNDECORATE). WS2_32 imports by ordinal: VC98's library is right.
- **IAT / INT order is a qsort** (LINK.EXE 0x40f580 from 0x442020, `.idata$4` and `.idata$5` only): the group's
  contributions in insertion (= pull) order, msvcrt `qsort` by module name (comparator 0x40f630, strcmp of the
  archive member name "KERNEL32.dll"; hence IAT blocks in ASCII order ADVAPI32 .. WS2_32, mss32, ole32), then
  0x40f680 moves each NULL_THUNK_DATA to the end of its run. Within a DLL the order is the unstable qsort's, a
  function of the whole array; imports /OPT:REF drops later stay in it (ours: DeleteFileA, IsBadWritePtr,
  SetConsoleCtrlHandler, all LIBC's). A model of it (scratch `imports/sim.py`) reproduces our IAT exactly with
  Windows 11's msvcrt qsort. The original's is not reproducible here: its array held the imports of its removed
  functions (see the Rich arithmetic: 20 mss32 and 8 more PSDK imports) and its link ran on a 2003 msvcrt. With 20
  + 8 hidden imports placed by annealing, the old (VC6-CRT, middle pivot, no median-of-three) qsort matches 6 of the
  10 DLLs exactly and the rest nearly (KERNEL32 82/88, USER32 41/48, WS2_32 17/21, mss32 30/31 in common order);
  Windows 11's matches none (121 of 262 score points vs 224). So the original LINK most likely ran with the old
  qsort (Windows 2000 / 9x msvcrt.dll). That also concerns /OPT:ICF (same msvcrt qsort): on the current link the
  old qsort makes d3io_NoopCallback and ai_MsgNoOp the survivors, as in the original; Windows 11's neither.
- **strmiids GUID order is section order**: the 7 GUIDs come from one object; LINK keeps the referenced COMDATs
  in the object's section order. DX 8.0's strmiids.obj (DXSDK8, 28.8830) has CLSID_FilgraphManager in section
  264, before IBasicVideo..IMediaControl; the original's DX 8.1 object (28.9178) has it last. Not a pull-order
  question. A generated object (the image's GUIDs as selectany COMDATs, defined in REVERSE order since cl emits
  COMDAT sections backwards, @comp.id patched to 28.9178) as strmiids.lib reproduces the 112 bytes.
- **Rich header** = one entry per comp id over every object LINK loads (library members included, also those
  /OPT:REF drops; short import members count as 1.0 = Import0). The original, entry by entry: 48.9044 x157 game C
  objects (ours 116 incl. mss32's library unit: 41 TUs still merged into others); 6.1735 x1 CVTRES 5.00.1735
  (dcp's resources.obj has no @comp.id; with 0x000606c7 and the object last on the command line it lands last,
  as in the original); 0.0 x2 dinput's c_dfDIKeyboard / c_dfDIMouse objects (ours +aliases.obj, +resources.obj);
  LIBC 10.8047 x136 / 14.7299 x30 / 11.8047 x1 (ours 133/30/1) and OLDNAMES 12.7291 x10 (ours 7): the original
  called 3 more CRT functions by their old names (no underscore), pulling 3 more LIBC members (removed functions
  most likely, as .text has no extra CRT code); 93.2179 x13 + 93.2067 x2 Platform SDK libraries (descriptor + null
  thunk each, __NULL_IMPORT_DESCRIPTOR from kernel32); 19.9049 x3 dinput.lib with DirectInputCreateA as a long
  member (exactly x3 in a scratch link); 25.9210 x2 a short DX 8.x ddraw.lib; 29.9178 / 28.9178 DX 8.1 dxguid /
  strmiids; 4.8447 x53 and 1.0 x191: 191 short imports cannot hold mss32's 31 too (PSDK 178 + ddraw 2 + LIBC's 3
  dropped = 183 already), so mss32.lib was long-format (31 + 2 + 20 dropped mss32 imports = 53) and the original
  pulled 8 more PSDK imports than we do (191 - 183). Every other assignment contradicts a count.
- **ddraw's format moves .text**: DXSDK61's long-format ddraw.lib puts two thunk COMDATs into the /OPT:ICF array;
  the original's short one does not. With a short ddraw.lib the survivors change and .text differs from the
  original in 604,392 bytes instead of 1,884,590 (scratch o9). A long DirectInputCreateA or a long mss32.lib alone
  makes it worse again (1.25M / 1.33M): ICF needs the whole original array and its qsort.
- **Scratch result** (o9: library order + hint-patched libraries + short ddraw + generated strmiids): import
  directory, hint/name area, DLL names and the GUID block byte-equal; .rdata 4559 -> 717 differing bytes (IAT 351 +
  INT 351 + 15 pointers into .text / .data); PE header fields equal except TimeDateStamp (link clock, 0x3f7a867a
  in the original) and the .text / .data sizes owned by those slices; the Rich header (15 vs 12 entries, hence
  e_lfanew 0x118 vs 0x108) stays different.

### Whole-exe: LINK with VC6 LIBC qsort
- **Toolchain** `C:\Tools\MSVC600-SP5PP-qsort` (s17; rebuild: `python tools/toolchain/build_lnkcrt.py`, README beside
  it): a copy of MSVC600-SP5PP whose LINK.EXE imports from `LNKCRT.dll` instead of `MSVCRT.dll` (3 bytes at file
  0x68cac, PE checksum 0). LNKCRT.dll beside it exports qsort = LIBC.LIB's qsort.obj, byte-identical, and forwards
  LINK's 114 other MSVCRT imports to msvcrt. CL, C1, C2 and every library are the original files. LIB / DUMPBIN /
  EDITBIN are stubs that run this LINK (the `lib /DEF` output is unchanged).
- **LINK's qsort calls** (trace DLL, whole exe): 0x40f630 x2 (INT / IAT, n 225), 0x4337f0 (ICF, n 5074) and
  0x464ce0 (generic sorted-symbol array keyed on sym+0x18, n 12760; the map's order of symbols that share an
  address). MSPDB60.DLL imports qsort too, but it keeps msvcrt's (PDB only, and our link has no /DEBUG).
- **Result on the current link.rsp** (stock relink = dcp's exe up to the time stamp): the ICF survivors are
  d3io_NoopCallback (0x44ee70) and ai_MsgNoOp (0x4b7120), as the earlier prediction said. ai_AlwaysTrue stays
  d3e_NoHandler and sv_ReturnZero becomes an ai upgrade Exec stub instead of evtc_Print. Stock gives
  cm_SceneNothing / evtc_Print / d3e_NoHandler / tr_static_init. Functions at their original address 147 -> 792,
  order pairs 4 -> 2, .text bytes differing from the original 1,885,698 -> 1,692,964. The IAT doesn't improve: of the
  212 IAT entries, 10 -> 16 are at the original's index and the LCS falls 74 -> 53. That is expected, because
  without the original's hidden (dropped) imports and library set the array isn't the original's, and its order
  is a function of the whole array.
- **Python port** `imports/qs.py`'s `qsort` (VC6 qsort.c: middle pivot, CUTOFF 8, shortsort = max selection)
  equals LIBC's qsort on 300 random key arrays (n 2..5074, many ties). Use it, or the trace DLL, to simulate.

### Whole-exe: the common area order (LINK's rule)
- **No sort is involved** (LINK.EXE 6.00.8447 read with Ghidra): a module's symbol pass (0x461b20) prepends every
  COMM symbol it is the first to see (extern neither defined nor common yet) to the module's common list (pmod+0x54,
  insert 0x464030); a later COMM elsewhere only raises the size (max). Modules are prepended to their library's
  module list when created (0x40ea45). After pass 1, 0x441f50 walks the libraries (command-line objects first, then
  the libraries), each library's modules newest first, and 0x441ee0 / 0x441dc0 append one .bss contribution per
  common in list order (alignment from the final size: < 2 -> 1, < 3 -> 2, < 5 -> 4, < 9 -> 8, < 17 -> 16, else 32).
  So groups in REVERSE load order (LIBC's members after all objects, also reversed), inside a group the REVERSE of
  the object's COFF symbol order. A common that gets a real definition later is skipped. msvcrt's qsort plays no
  part: the common area does not depend on the Windows the original was linked on.
- **The object's order is C1's symbol table** (C1.DLL): every global sits in a 1024-bucket table, bucket =
  fold16(h) & 0x3ff with h = (h >> 4) + h * 4 + c over the name's bytes (32-bit; fold16 = (h >> 16) ^ (h & 0xffff);
  the lexer's identifier table 0x10605a8d keeps fold16, the symbol table masks it with 0x3ff), a bucket's chain
  prepended at the name's FIRST DECLARATION (an `extern` in a header counts; insert 0x1060a385, walks 0x1064afcf /
  0x106451a8 go buckets 0..1023, chain newest first). The object lists the commons in the reverse of that walk;
  LINK reverses again. Result: inside a group the commons lie in ascending bucket order, names of one bucket newest
  declared first. Sizes, alignment, definition order and link order play no part in the in-group order; declaration
  order decides only inside a bucket. (s7's "4*c1 + c2" for two-letter names is this hash.)
- **cl's COMM bump, exact**: a common of size S >= 0x2000 with S % 0x2000 < 0x40 is written as
  S + (65 - S % 64) // 2 when the NEXT common of the same TU in that walk (the next one up in the group, when the TU
  owns it) has >= 0x1000 bytes (0xfff: none; S 0x1fff: none; 0x203f -> +1, 0x2040 -> 0; chains bump each). Externs,
  defined data and functions between the two do not count; a smaller common between them stops it. A pad against
  8 KB cache aliasing between big arrays, by the look of it; the routine itself was not found (the value lands in
  C2's symbol record +0x10, emitted by 0x1071a569 case 3). gm_QueryStack's 0x14030 (s8) and the original's seven
  +32 (ai_Evidence, ch_Ground0, d3_Noise, txt_Keys, txt_Random, txt_Names, txt_Ptrs) are this rule.
- **Validation** (`tools/exe/commonorder.py`): (1) the LINK rule from our objects' symbol tables and LIBC's load
  order (/VERBOSE relink) puts all 593 commons of our map (568 game + 25 LIBC) at their map address; (2) the cl
  rule from the names alone predicts the common order of all 57 objects with commons (6 shared buckets settled by
  the first declaration in `cl /E` output) and every COMM size (4 bumps); (3) random TUs (55, up to 250 commons,
  some names declared `extern` first, sizes around the bump edges): order and COMM sizes exact, 1253 bumps; (4) the
  original: alignment + the bump along the original's own order explain every gap between its 568 commons. So the
  original was built with the same rule; only its names differ.
- **Found on the way**: ord_RatingBytes (0x91b460) and ord_StatisticsClock (0x91b470) lie inside ord's group in the
  original (between ai_Grid and ord_MessageRecord), but f3gm.c defines them, so ours sit in f3gm's group: ord.c's
  tentative definitions (s7 rule). Not moved in this session.
- **Cost of the original's in-group order**: names are the only lever. 363 of the 568 commons need another name
  (strictly ascending buckets, no shared bucket; >= 360 if shared buckets ordered by declaration are used), in all 44
  groups with more than one common (the 13 others hold one each): d3_engine 67/78, dd_vesa 32/40, sv 25/33, main
  22/30, cm 22/36, gfx 20/29, d2 16/23, f3gmt 15/21, d3_fl 13/18, shp 11/16, cmscene 10/14, d3s 10/16, ts_texture /
  di_input 9/14, lcdom / cmfight / ai 7, lc / ord / evt 5, txt / path / ch / d3_tools / d3_interface 4, f3gm 3, and
  1-2 in 18 more. That is what random names give (n - longest ascending run); keeping the 205 others fixes
  each renamed name to a bucket window: median 62 of 1024 buckets (about 1 random name in 16 hits), 10th
  percentile 10, 18 names with < 4 (d3_engine's run between d3_RadixCount 227 and d3_FogEnd 235 takes six); renaming
  more names widens the windows. `commonorder.py --orig -v` lists per group which names stay and each other's window.
  Renames change no code: 60 commons renamed by /D in main, cm, gfx, dd_vesa, sv gave identical function bytes and
  function order (only symbol indices move). The extents and the bumps follow once the order matches. Renaming is
  the user's decision (s7 "Decision: commons are placed per group" stands).

### Whole-exe: s17
- **State at the start** (patched LINK = VC6 LIBC qsort, dcp bb8b421 with the image's import area): 2680 of 4655
  functions at their original address; .text 975,895 / .rdata 2,709 / .data 10,431 differing bytes. Every .text shift
  left is an /OPT:ICF survivor: the brief's "+16 chc / +32 d3fl_BlendC / +32 init_block / +16 ai_DumpPersonHead"
  were the stock-LINK picture; with the old qsort and the new import area the shifts are exactly the survivors
  (d2_DrawNothing +16 at 0x476b90 for d3io_NoopCallback, tr_static_init at 0x465e60 for ai_MsgNoOp,
  ai_UpgradeBusinessApDecide at 0x492fe0 for sv_ReturnZero, ai_UseGoodNoEffect at 0x5bd050 for ai_AlwaysTrue).
- **ord_RatingBytes / ord_StatisticsClock** are ord.c's tentative definitions (f3gm.c only declares them): `dcp data
  commons` moved=2 -> 0, no grade moved.
- **The GUID block 0x5eee50..0x5eef50 (2.7 KB of .rdata)** lands after LIBC's assert.obj strings because dcp keeps
  the "given" library order when the image's chains contradict each other; the contradiction is false: the only
  KERNEL32 thunk in .text (`_RtlUnwind@16`, LIBC's) is pulled in a later search pass, so `.text: libc < kernel32` is
  no command-line order. A scratch link with LIBC.LIB after dxguid / strmiids puts the GUIDs at 0x5eee50 (.rdata
  2709 -> ~15 with dcp's IAT reorder; .data -91 pointers). Needs a dcp fix or the archives in decompanion.toml as
  [DINPUT, dxguid, strmiids, LIBC] (user decision; improvement report library-order-thunk-pass.md).
- **d3sndw_Update's zero**: every literal form (`* 0.0f`, a constant local, `zero * zero`, `(float)0`, `dist - 39.37f`,
  an earlier user of 0.0f in the file, unused statics / externs) gives the same 4-instruction reload order at the
  probe loop's latch (shape); `* 0.0` (double) is draft. Not the symbol ordinal (an earlier literal user changes
  nothing): VC6 knows the constant. The static stays (4 bytes .bss, commons +32).
- **Unit splits to the Rich count (132 -> 157 Utc12_2_C objects, `dcp rich` now equal)**. Method: for every unit,
  the lowest split point whose tail owns no data (a tail's data block would move: dcp moves "data only the moved
  functions use" into the new object's block); among the points at or above it, the first function of a new topic
  (another prefix, another kind of window, the I/O half). Each split built and kept only if: every grade unchanged
  (byte 4656), every data symbol of the map at the same address, `dcp data commons` gaps=0 moved=0, gate=ok. The
  at-address count is an ICF effect (2680 -> 1728 -> 2438 while the first splits reordered COMDATs; constant 2438 for
  the last 30): judged last, not per split. Kept: he_gypsy, he_council, he_grave, he_secret, he_recipe, he_c,
  he_person, am_law, am_grave, usegood, alchwin, contacts2, surface, trialwin, crimewin, townwin, tutchap, cabinet,
  options, gvcannon, d3_scene, chwalk (ch at 0x408ab0), cmlobby, rdpoint, aicannon, ordgrid, ahm_net, d3_mat, bio_rw,
  domizmsg, agi_geom, sndclick, dd_color, rdroad, d3_bganim, rt_cargo, tex_alias, msx_amb, mission_io, d3_shade,
  evt_glue (some joined by others' splits earlier in the session; the total is what `dcp rich` counts).
- **Evidence against a boundary (kept as evidence, reverted)**: a split that lowers a grade means the function needs
  a callee of the same TU (VC6's IPA knows callees compiled earlier in the file):
  lcamt below 0x5cd400 (ai_ChangeProfessionWindow needs lcamt's text helpers 0x5bd0c0..), lc 0x59e210 (enter
  building), ch 0x408490 (ch_InitWalk; 0x408ab0 is fine), cm 0x4c6a20 (cm_ExDeleteObject needs cm_ResolveId),
  main 0x539870, ls 0x51cee0, d2 0x476220, cmfight 0x4d6ba0, grave 0x4f01d0, ahm 0x4eb480, hmt 0x4ada80,
  ts_texture 0x461230, svtip 0x589400. d3_tools 0x417170: d3t_FadeInSunRays shares the statics d3t_SunFade /
  d3t_SunFadeOutArg with d3t_FadeOutSunRays (one TU). am_core (amr 0x494e70) would move the action table's data.
  **Commons as evidence**: a common group is one object's and contiguous. di_input at 0x410620 (kb_ / di_) gives a
  gap: the original interleaves di_Hwnd / di_Mouse / di_Hinst, the kb_ / dm_ arrays and di_Event / kb_Last / di_Main /
  kb_Pressed in one group, so di_input is one object. cmlobby agrees: cm_LobbyChat .. cm_LobbyHelloValue lie first in
  cm's group (a later object's group comes first) with cm_JoinChar among them, which no cm function uses (main and
  lobby do): it moved to cmlobby; renames needed 363 -> 360, data reproduced 1619 before and after.
  **String literals as evidence**: sblib at 0x426fa0 (sample playing) reorders sblib's literals (".mp3" / ".wav" go
  after "%s" / "rt" / "wb"): the original's literal order says the boundary is not there.
- **Unobservable choices** (byte-identical image, every candidate equally correct; picked by topic): the exact point
  inside a data-free tail (e.g. chwalk 0x408ab0 vs later; ordgrid; d3_mat) and which unit among the remaining
  candidates gave the last few objects (mission_io, d3_shade, msx_amb, tex_alias, evt_glue were chosen over evt /
  he / f3init / svtip keys / sblib, which either failed above or have weaker topics). agi_geom splits the AGI chunk
  readers (bitmaps | materials, polygons, points) although d3_io_b's bgi_ readers stay one unit: both are
  unobservable. A dcp unit cannot be empty (`dcp unit new` refuses an empty extent), so zlib's compress.c / uncompr.c
  (whole-file /OPT:REF removals, a plausible pair of objects the Rich header would count) cannot be tried.
- **Still different after the splits**: three ICF survivors (`dcp layout icf`: sv_ReturnZero's group keeps
  ai_BuyObjectApExec, ai_AlwaysTrue's keeps ai_UseGoodNoEffect, d3io_NoopCallback's keeps another); the survivor is
  LINK's unstable qsort over all code COMDATs, a function of the whole array, not of one boundary.
- **Commons renamed into C1's bucket order (user decision, s17)**: 370 names in 57 of the 58 groups, so that inside
  every group the names' C1 buckets ascend in the original's address order (`dcp data commons`: renames 360 -> 25,
  gaps 0, moved 0). Method: per group a DP over strictly ascending buckets; per common the candidates are its own
  name (cost 0) and sense-keeping variants (one or two synonyms from a curated table, word order, role words
  _arr / _tbl / _ptr / _cnt / _idx / _val / Var / Rec, Hungarian prefixes of the 2001 Windows convention, the
  owning unit's module prefix), cost 4 per rename plus 1..5 by kind; a random 2..4 letter suffix (cost 100) only when
  the group has no other ascending solution. Names already in the sources are never taken; names ending in five hex
  digits are avoided (Q2 reads them as placeholders: d2_ItemListSurface64 failed it). Applied with `dcp rename`
  per batch of groups (no function's bytes or grade moved). Result: every common sits at a uniform offset from its
  original address: +32 for the groups before sv (shot .. main: the .bss start, d3sndw_Update's static `zero` and
  its alignment), +160 after sv (sv's group is still out of order: +128).
  **Left**: sv's group (25 renames) is infeasible while sv_SelectionFlags, ai_SceneChars, sv_ClickedBuilding,
  sv_ClickedItem and sv_SelectedChar keep their names: sv_HandleSelectionMouse (another session's) uses them.
  **Random suffixes (30)**: he_TipOrder_gzu2, main_Family_gw7, main_PlatformNT_dx7, gm_StockBlocks_abu7,
  gm_QueryDepth_gxu7, gm_Offers_xx7, ai_NEntries_pt7, d2_Views_jzo5, d3s_SpanRow_asu2, di_Main_hz6,
  d3_TextureBytes_az7, d3s_CL_ps7, d3_ScreenW_ey6, d3_FovX_apu7, d3_ViewY_fz7, d3_ZScale_jsu7, d3_FogEnd2_ay6,
  d3_Noise_aho5, d3_Scenes_afa5, d3_ViewX_py9, d3_UOfs_ati5, d3s_Dst16_py7, d3s_Area_kz7, d3_RadixSrc_tz8,
  d3_ViewW_afi5, d3_DrawnVerts_ari3, dd_GLoss_abi2, dd_RLoss_apu7, dd_Devices_ay7, d3d_hr_ayu7 (d3_engine's group
  of 78 needs nearly every bucket in order: 16 of them are there).
- **Measured after splits and renames**: 2438 of 4655 functions at their original address (ICF survivors);
  .text 995,837 / .rdata 2,709 / .data 10,548 differing bytes; Rich Utc12_2_C 157 = 157. The .text difference is
  the shift after the first differing ICF survivor (sv_ReturnZero's group, 0x52a040) and the +32 / +160 common
  offsets; .rdata is the GUID library order; .data the removed-function data and LIBC pointers into .rdata.

### Whole-exe: ICF survivors (s18)
- **Question**: are the wrong /OPT:ICF survivors LINK's "unstable sort" and not fixable from the sources (A), or a
  deterministic function of the COMDAT array that a change of the array can reach (B)? **B for the mechanism and
  the fix, A only for what the survivors can tell about the original**: the sort is deterministic and the survivors
  are reproduced (survivor_differs 3 -> 0, every function at its address), but the survivors carry about 13 bits,
  so they neither identify nor confirm the original's array; the fix is a fit of two bodies we had invented anyway.
- **Mechanism, checked again** (LINK.EXE: 0x4627e0 appends in pass 1, filter 0x433610; 0x433690 sorts and walks the
  runs; comparator 0x4337f0; 0x433fd0 folds; 0x4340e0 compares two COMDATs): the array holds a pointer per
  executable COMDAT with raw data (not `_$E`, not a linker-defined module), in load order; `qsort(array, n, 4, cmp)`
  with cmp = (raw size, relocation count), null entries last; in every run of equal keys each not yet folded entry i
  takes every later entry j of the same storage class (+0x14) that 0x4340e0 calls identical (flags, selection,
  relocation targets, bytes), so the first identical copy in sorted order survives. cl pads a /Gy function's raw
  data to 16 bytes: `ret`, `xor eax,eax; ret` and `mov eax,1; ret` all have the key (16, 0), one run of 61
  entries in our link; LIBC's members are not padded (strncnt 43).
- **The qsort is LIBC's**: LNKCRT.dll's .text at RVA 0x1000 holds qsort.obj's three COMDATs (340, 78, 44 bytes)
  byte for byte outside the 5 relocated fields. `tools/icf/icfsim.py` (the array from link.rsp and link.log, a
  port of VC6's qsort.c, the fold) predicts all 7 groups of our link with every member in /VERBOSE's order, before
  and after the fix; `tools/icf/icfs.c` is the same sort in C for searches (`icfsim.py --dump`).
- **What the original shows**: five real constraints: sv_ReturnZero of 20 (0x52a040), ai_AlwaysTrue of 6 (0x4a8c10),
  d3io_NoopCallback of 8 (0x44ee40), the static ai_MsgNoOp of 4 (0x4b70f0) and a_map's strncnt of LIBC's two
  (the original's only copy, 0x5e63a1, lies behind __crtLCMapStringA; ours kept a_cmp's: `dcp layout icf` calls
  the static groups "unknown"). bio_wr_i / bio_wr_f and gm_SumListAmounts / gm_SumListMoney are neighbours in one
  object: either survivor gives the same bytes at the same address (no constraint).
- **How much the survivors say**: k random COMDATs inserted among the game objects (keys drawn from the game's)
  give all five in 0 of 300,000 (k = 1), 34 of 300,000 (k = 2), 53 of 300,000 (k = 4): about 1 in 10^4, 13 bits.
  Every single insertion (4763 positions x 2417 key classes up to raw 3000, 5.75M sorts): exactly one hit, a
  COMDAT of raw 848 with 52 relocations before cm_FightOutro. Moving one folded stub inside its object (2062
  moves, n and the key multiset unchanged): at most 2 of 5. Another key for one of the 31 invented removed
  functions (75,000 tries): at most 3 of 5. Pairs of them (raw size -112 .. +160, relocations -3 .. +4, 5.33M
  sorts): 1060 hits in three families: ch_SetPosXZ (raw 80 or 96) with cm_IsVegetation (raw 112 .. 240; 96 with 9
  relocations), udp_Query (32 / 48) with he_CharsNear (16), he_CharsNear with ai_WindowFadeAlpha. The result is
  constant over wide key ranges (only the comparisons against the pivots count), so a hit is a region, not a point.
- **Why nothing here is evidence for the original's array**: our array holds 31 removed functions whose sizes we
  invented, lacks the original's other removed functions and its import members (Rich: Linker600 53 against our 4,
  Linker512 3 against 17, Implib 7.x 17 against 0, Import0 191 against 215), and 13 bits cannot test a hypothesis
  while those stay open: zlib's compress.c / uncompr.c (compress2 176,5; compress 32,1; uncompress 160,5 between
  adler32 | crc32 and trees | unzip) gives 1 of 5 on today's array, which refutes nothing. A fitted array is one
  of very many (two inserted COMDATs alone: ~10^-4 x 10^13 pairs).
- **The fix (the variant that claims nothing new)**: no new function; two removed functions whose bodies were ours
  got other bodies with the same evidence (ch_SetPosXZ still the first user of 3.0f, cm_IsVegetation of "pfl_" /
  "vg_" / "!vg_"): ch_SetPosXZ raw 128,4 -> 80,3 (sets y + 3.0f and calls ch_PlaceOnGround), cm_IsVegetation
  80,6 -> 112,6 (the parent test of ai_VgFilter in front). Result: survivor_differs 3 -> 0 (both static groups
  right too), functions at their original address 2438 -> 4655 of 4655, differing bytes .text 995,837 -> 51,013,
  .rdata 2,709 -> 2,699, .data 10,548 -> 9,985; grades unchanged, gate ok.
- **It is the last layout step and it breaks easily**: from the fitted array two more random COMDATs keep all
  survivors in 11% of the trials. After any change of the array (a removed function added or resized, a function
  whose padded size or relocation count moves, another library member) run
  `python tools/icf/icfsim.py --dump F` and `icfs F mod2 -7 10 -3 4 <the removed functions>` again (20 minutes for
  all 31; start with the two above) and resize two invented bodies into a hit's range.
- **Open**: whether the original's LINK sorted with this qsort cannot be read from the survivors (any qsort can be
  fitted the same way); the IAT order is the stronger test of it, and it needs the original's import members.

### Whole-exe: s19
- **Breakdown at the start** (all 4655 functions at their address; scratch `s19w/cls.py`: every differing byte is
  either inside a dword that holds an image address on both sides, classified by our target (section, map symbol,
  delta ours - original), or else by the function it lies in):

  | cause | .text | .data |
  |---|---:|---:|
  | common area after sv's group, +160 (= +32 below + sv's group 128 bytes too long) | 34,168 | - |
  | d3sndw_Update's `static float zero`: .bss +4 at dd_DevCombo, +8 from qnt_G (alignment) to d2_Pics, LIBC .bss +16, commons before sv +32, the reference itself | 13,008 (10,993 + 177 + 147 + 1,688 + 3) | - |
  | sv's common group out of order (33 commons, 25 renames, 5 of them used by sv_HandleSelectionMouse) | 1,793 | - |
  | cmscene's string run -36 (removed function's "handwerker3_MANN" / "buerger2_MANN" at 0x60d38c missing) | 432 (404 + 28) | 4,805 |
  | lc's string run -24 ("Handel\Handel_Transport" at 0x62b490 missing) | 308 (306 + 2) | 5,081 |
  | functions below byte (sv_HandleSelectionMouse 481, ai_TutorialInitChapter3 73, ai_CalcMeisterWache 10, rt_EditPointDialog 9, d3anim_CreateMorphAnim 4, ai_CalcMeisterDiebe 3, main_RoundReport 2; immediates the dword test misreads 72) | 654 | - |
  | the "" literal: 20 readers point at ocmd's `??_C@_00A@` (0x631094), the original's at ch_EmptyName 0x631090 | 20 | - |
  | functions graded byte only through G.tiebreak (proven under a declaration set, not in the built object): ai_TutorialInitChapter2 6 (tutchap), d3anim_CreatePath 4 (d3_anim), d3_AddFLChunk 4 (d3_io_fl) | 14 | - |
  | pointers in .data to the common area / LIBC (d3_DefaultScene, __iob, ai_NearRingCursorState) | - | 8 |
  | **total** | **50,397** | **9,894** |

  No import thunk, IAT address, LIBC code or padding byte differs any more (IAT order and GUIDs are s17's; the
  dword test classifies pointers in `cmp eax, imm32` / `mov [m], imm32` by their window, so ~80 bytes of the +160
  shift show up under odd deltas). .rdata's 1 byte was a LIBC pointer into .bss (the zero's +4). The 334 header
  bytes: our Rich header has fewer entries (e_lfanew 0x100 vs 0x118: everything after the stub is compared 0x18
  apart), plus TimeDateStamp and the .text / .data VirtualSize (the latter is the commons' +128).
- **The four "dropped" functions (ai_CalcMeisterDiebe, rt_EditPointDialog, main_RoundReport,
  ai_TutorialInitChapter3) did not change**: their compiled bytes are identical at 4fb4a09e (before the s17
  renames, worktree build) and at HEAD (3 / 9 / 2 / 75 bytes off the original, as ai_CalcMeisterWache's 10). At
  4fb4a09e dcp graded them byte through G.tiebreak (the ledger's sweep record "byte under k unused typedefs at the
  unit's start", Diebe 16, rt 18, main 3, tutchap 25), not through the built object; the renames changed the units'
  inputs, the records were re-swept and the credit went. No rename flipped their code: the exe bytes never were
  the original's. Restoring them is a real declaration set per unit (postponed to the end, every later change in
  the unit shifts the count again). Found on the way (scratch `s19w/tb/hsweep.py`: one extra `#include` after the
  unit's last include, every function of the unit compiled and compared with the image): main all byte with rt.h
  (main calls 23 of rt.h's functions) or 12 other headers; rt with 31 headers; ai (Diebe and Wache together) only
  with d3_int_io.h; tutchap only with qnt.h. Check commons / data / ICF when applying one.
- **The zero (fixed, s19)**: no literal form gives byte (s16 / s17 / s19: `* 0.0f`, `(float)(nfound * nfound)`, a
  local set to 0.0f, `h * 0.0f`, volatile: shape or draft). A file static `d3sndw_Zero` declared between
  d3sndw_N (unsigned short, 0x631140) and the 8-aligned d3sndw_Snd (0x631148) lands in the alignment hole at
  0x631144: .bss keeps the original's extent, every .bss / LIBC / common shift below sv is gone (.text 50,397 ->
  35,086, .rdata 1 -> 0). The fmul's operand stays our datum (3 bytes; the original's pooled 0.0f). Grades and ICF
  unchanged.
- **cmscene's string run (fixed, s19)**: the removed function cm_RandomCitizenModel (first user of "handwerker3_MANN"
  / "buerger2_MANN", between cm_DrawFightTime and cm_RunCouncilSession) costs the later functions 3 symbol
  ordinals (s16: cm_RunCouncilSession draft, cm_RunTrial shape). An extra header in the head region compensates:
  one `#include` after the unit's last include, each of 119 headers tried, every function of the unit compiled and
  compared with the image (scratch `s19w/tb/hsweep.py`): 14 headers give all byte with the 32-byte body, 18 with
  the strcpy body; rt.h is one of both (cmscene calls 26 of rt.h's names), kept. The body (`strcpy` into buf,
  raw 112 / 10 relocations) keeps every ICF survivor without a refit (the 32-byte body broke two). .data 9,893 ->
  5,088, .text -432.
- **lc's "Handel\Handel_Transport" (open, ICF)**: the same pair works for the code (ai_OpenTransportForm between
  ai_CriminalContact and ai_FarTradeContact, `d2_OpenForm(0, 0, "Handel\\Handel_Transport")`; with sfx.h, or
  d3_par / dd_vesa / evtc / mov / net / poker / shp_bank, every lc function byte; s16's "no symbol-count shift" was
  the typedef sweep only), and .data falls to 710 bytes. But the new code COMDAT breaks the ICF fit (sv_ReturnZero,
  ai_AlwaysTrue and a_map's strncnt lose) and nothing refits it: pairs of all 33 invented removed functions with
  ai_OpenTransportForm (raw -7..+16 x 16, relocations -3..+10: 0 hits of 22.6M, best 6 of 7) and ai_OpenTransportForm
  fixed at 12 keys x pairs of the others (0 hits). A static removed function would not enter the array, but VC6
  drops an unreferenced static with its literal. Reverted; worth 5,081 .data + 308 .text once the ICF fit has
  more freedom (a third invented key, or the original's own removed functions).
- **sv's common group (decision)**: the group's extent is 128 bytes too long because its order is wrong, and that
  shifts every common after it (31,841 .text bytes). Simulated from the layout rule (scratch `s19w/svmeasure.py`,
  reproduces today's 35,086 exactly): (a) the full original order (25 renames, 5 of them in sv_HandleSelectionMouse:
  sv_SelectionFlags, ai_SceneChars, sv_ClickedBuilding, sv_ClickedItem, sv_SelectedChar) -> .text 35,086 -> 1,669;
  (b) a fitted order that keeps those 5 names (their buckets 177 < 562 < 646 < 657 < 935 cannot follow the
  original's order; annealing over the other 28 for the original's end 0x766320 and the most references at
  their address, 508 of 752; 20 renames, most with random suffixes) -> 2,095. (b) places commons at addresses the
  original does not have and must be redone for (a) later; both are naming decisions.
- **State at s19's end**: .text 34,654 (sv after-group +128 31,841, sv in-group ~1,800, lc -24 308, functions
  below byte 582, G.tiebreak-only byte 14, "" 20, the zero's operand 3), .rdata 0, .data 5,088 (lc 5,081, pointers
  7), headers 334. ICF survivor_differs 0. Units touched: d3_snd, cmscene.

### Whole-exe: s20

- **sv's common group, option (a)** (a9fff583): 28 names renamed into C1's bucket order of the original (the 5 in
  sv_HandleSelectionMouse included; synonyms, word order, role words, no random suffixes; `dcp rename --from`, 31
  files). The group's extent is the original's and every common after it sits at its address: `dcp data commons`
  renames=0 gaps=0 moved=0, .text 34,654 -> 937, .data 5,088 -> 5,081.
- **lc's "Handel\Handel_Transport"** (050b8621): ai_OpenTransportForm (raw 32, 2 relocations) plus `#include
  "sfx.h"`, as in s19. The ICF fit came back by resizing four invented removed functions (all four are unlinked;
  their keys are only levers in LIBC qsort's array): ch_SlowDown 48,1 -> 64,2, chc_ArgFloat 48,3 -> 64,3,
  he_CharsNear 112,1 -> 32,2, udp_Query 64,2 -> 16,2. The fitted region (scratch `s19w/reg2.py`): with he 32,2
  and udp 16,2 fixed, ch and chc each need a key above (48,3) (48,4..48,11 or any 64..224 with 0..11 relocations);
  48,3 itself leaves 3 survivors wrong. None of the four bodies adds a literal that lands in .rdata (.rdata stays
  0). survivor_differs=0, every lc / ch / chc / he_c / udp function byte, no cause line of the exe diff got worse.
  .text 937 -> 629, .data 5,081 -> 0.
- **State at s20's end**: headers 334 (Rich header / import libraries), .text 629, .rdata 0, .data 0, .rsrc 0.
  The .text bytes: functions below byte (sv_HandleSelectionMouse 481 + 8 relocations into commons it touches,
  ai_TutorialInitChapter3 73 + 2, ai_CalcMeisterWache 10, rt_EditPointDialog 9, d3anim_CreateMorphAnim 4,
  main_RoundReport 2), G.tiebreak-only functions that are byte by grade but not in the built object
  (ai_TutorialInitChapter2 6, d3anim_CreatePath 4, d3_AddFLChunk 4, ai_CalcMeisterDiebe 3), "" (the empty
  literal's address, +4: 20) and d3sndw_Update's zero operand (3). Units touched in s19/s20: d3_snd, cmscene, lc,
  ch, chc, he_c, udp, and the units of the sv rename (cm, cmfight, cmorders, cmscene, crimewin, f3init, f3snd,
  he*, lc, lcdom, ls, main, sndclick, sv, svgrave, svtip) for the later tie-break pass.

### Whole-exe: s21 (tie-breaks)

- **Goal**: the functions dcp counted byte only through G.tiebreak (a sweep record "byte under k unused typedefs")
  or below byte by a tie-break, byte in the BUILT object under a real declaration set per unit. Lever everywhere:
  extra `#include`s after the unit's last include (no text, no typedef filler). Tools (scratch `s19w/tb/`):
  `hs3.py UNIT FUNC [h1,h2|-]` (s19's hsweep plus the control `-`: one header after the last include, every
  function of the unit compiled with the build's flags and compared with the image), `pos.py` (a header at every
  head-include position), `k2.py UNIT FUNC LINE K1 K2` (k1 typedefs at the start, k2 before LINE, `EXTRA=n:text|..`
  for extra lines: pairs / triples of headers), `use.py` (which of a header's names a unit uses), `../../calls.py
  UNIT` (the units whose functions the unit calls and whether their header is included). Each compile ~0.2-1.5 s,
  a whole header sweep 25-60 s.
- **Choice rule**: of the headers that make every function of the unit byte, the one the unit calls into or uses
  names of; s19's single-header leads were re-swept on today's tree (the s20 renames moved some).
  | unit | functions | header(s) | why that one |
  |---|---|---|---|
  | main | main_RoundReport | rt.h | declares 25 names main calls (d2_OpenForm, d2_SetObjValue, d2_RadioAdd ..) |
  | rt | rt_EditPointDialog | anm.h (31 headers work) | home of d3_PointToWorld / d3_GetHeightAt, which rt calls |
  | d3_io_fl | d3_AddFLChunk | d3_int_io.h (48 work) | the sibling scene reader (bio_rd_c / bio_rd_v3); d3_fl.h works too but is the floor cache, not this FastLoad format |
  | d3_anim | d3anim_CreatePath | d3_io_b.h (ai.h / am.h / cm_types.h also) | d3_LoadBinaryAnimStream, the reader of the D3ANIMDATA the cache keeps; d3anim_CreateMorphAnim stays at its text's 4 bytes (same bytes as before) |
  | tutchap | ai_TutorialInitChapter2 / 3 | rt.h + evtc.h | single: only qnt.h (unused); rt.h (9 names used) alone leaves Chapter3 67; the pairs rt.h + every header: only evtc.h (d3_Time for the markers) |
  | ai | ai_CalcMeisterWache / Diebe | lcmap.h + menu.h | single: only d3_int_io.h (no name used); pairs: amt.h + rt.h / d3s.h, menu.h + lcmap.h / lcdom.h / lcamt.h / mem.h / d3_io_t.h / d3_pose.h / d3_sky.h, f3gmt.h + mem.h / d3_int_io.h; none of the 12 headers of units ai calls (pairs, triples) |
- **ai, measured shape of the requirement**: k typedefs at the start alone never give both (Wache byte at k = 1,
  5..17, 29, 30, 62; Diebe never together with it). k1 at the start plus k2 before Diebe (line before its address
  comment): every k1 of Wache's set has 4-6 k2 (k1 1: 11, 12, 38, 49..51; k1 5: 7, 8, 34, 45..47; k1 6..13: k1 + k2
  = 39, 50..52). Forward declarations of functions already declared (`void ai_CalcMeisterDiebe(AICHAR *ch);`,
  with or without the parameter name, or two in one) shift nothing. f3gmt.h, an EMPTY header (only its guard
  macro), changes the codegen like one typedef (Wache byte, Diebe 3): the guard's `#define` / the include itself
  seems to count (not isolated).
- **tutchap, requirement**: k typedefs at the start: byte at k = 39, 40, 49 only (Chapter3 has 27 codegens).
- **Result**: all eight functions byte in the built object (dcp grade experiment=byte, dist 0); .text 629 -> 516,
  .data / .rdata / .rsrc 0, headers 334; ICF survivor_differs=0 after every unit (no code COMDAT changed: no
  refit); commons gaps=0 moved=0. The 516: sv_HandleSelectionMouse (text), d3anim_CreateMorphAnim 4 (text), ""
  literal's address 20, d3sndw_Update's zero operand 3.

### Whole-exe: s22

- **The "" literal (fixed, 48833092)**: VC6 emits "" as the all-zero COMDAT `??_C@_00A@?$AA@` in .bss (align 4,
  1 byte); LINK keeps the copy of the first object in link order that uses it, placed after that object's own
  .bss. The original's 152 readers of 0x631090 (ch_CreateMesh first, so ch.obj is the owner) are all this
  COMDAT: `strcpy(x, "")` (VC6 inlines it as a byte load from the literal), `char buf[N] = ""` (the same load +
  rep stos) and "" arguments, zlib's z_errmsg "" included. A separate `char ch_EmptyName[1]` at ch's .bss end can
  never be it: the initializer forms cannot be written with it, and our 20 real "" readers (ocmd, txt, vfs x2,
  d3_engine, d2, amr x4, f3init x4, sv, main x2, he_c, svtip, lc) bound ecmd's copy at 0x631094. Fix: every
  ch_EmptyName use -> "" (46 files; `x[0] = ch_EmptyName[0]` -> `strcpy(x, "")`), the datum and its 21
  declarations removed. 0x631094..0x631097 is then 4 unread bytes before di_input's .bss (di's .bss section is
  align 4, so it is data, not padding): `ch_UnreadBss2` in chwalk (the first object after ch; unobservable which
  of chwalk / evtc / chc / ecmd / sndc / reg). Tie-breaks it moved, restored in the built object: io_CharacterName
  (1 byte, regs: `A[0] = ""[0]; memset(A + 1, 0, 0xff)`, VC6's own lowering of `char A[0x100] = ""`, gives byte;
  the initializer form and strcpy keep the swapped pair, no single header and no k 0..63 helps),
  ai_CalcMeisterDiebe (the removed header declaration of ch_EmptyName; single headers that work are all unused
  split headers; used-header pairs: amt.h + d3_io_a.h / f3gm_carry.h / shp.h, f3snd.h + mem.h / d3_int_io.h; kept
  f3snd.h (5 names used) + mem.h), ai_TutorialInitChapter3 (d3_io_t.h, d3_Time; 63 single headers work, the only
  one with a used name). No code COMDAT key changed (survivor_differs 0), commons gaps 0 moved 0. .text 516 -> 496.
- **d3sndw_Update's zero (open)**: the original's fmul reads 0x5eb788 = `__real@00000000`, the pooled 0.0f
  COMDAT in .rdata, ch.obj's copy (first user ch_UpdateFades), shared by 457 readers in many units. So the
  original wrote a float 0 constant there; a literal binds to that COMDAT by itself. But every literal form keeps
  the latch swap (`mov esi, [esp+0x50]` / `inc eax` / `mov ebp, [esp+0x18]`, 4 bytes): tried in s22 on top of
  s16/s17/s19: 170 single extra headers, typedef shift k1 0..63 at the start x k2 {0,8,..,56} before the function
  (512 sets), every move of a local declaration (307 frame-keeping moves), dummy reads (`(void)global`), loop /
  `dist += 39.37` forms, int zeros (`* 0`, `* k * k` with k = 0, `* nfound`: VC6 folds them away, draft),
  `static const` / global `const float` (byte code, but its own .rdata datum: .rdata would move). The latch
  order is not a symbol-count tie-break; the static (a memory leaf of its own) is the only form found. Stays:
  3 bytes.
- **Headers (334 = 1 + 147 + 186)**: e_lfanew 1 byte (0x100 vs 0x118); the Rich region 0x80..0x118 147 bytes; 186
  bytes from 0x118 on, all from the 0x18 shift: compared aligned, PE header + optional header + section table
  differ only in TimeDateStamp (4 bytes, 0x3f7a867a). SizeOfCode / data / VirtualSize of .text and .data are equal
  now (s19's VirtualSize claim is gone with the commons), CheckSum 0 on both sides. Scratch `s22/rich.py`
  reproduces both keys (MS's checksum over the DOS header minus e_lfanew plus rol(comp id, count)); with the
  original's 15 entries in its order our DOS header gives the original's key and block, and `s22/patchhdr.py`
  (our exe, the original's entries, PE header moved to 0x118) leaves exactly 4 header bytes: TimeDateStamp.
  Rich is all-or-nothing per region: 15 entries of any content remove the shift (+183: e_lfanew 1 + 182 of the
  186), the exact set in LINK's order the other 147.
  What each entry needs (ours -> original):
  | entry | ours | orig | needs |
  |---|---:|---:|---|
  | 12.7291 OLDNAMES / 10.8047 LIBC | 7 / 133 | 10 / 136 | 3 more CRT calls by their old names in removed functions (sources; which ones unknown) |
  | 0.0 | 3 | 2 | dcp's aliases.obj (6 weak externals for doubly named data) is an object without @comp.id: the aliases resolved in the sources or dcp not emitting the object |
  | 29.8830 -> 29.9178 | DX 8.0 dxguid.lib | DX 8.1 dxguid.lib | DirectX 8.1 SDK lib/dxguid.lib |
  | 25.9210 x2 | - | 2 | DX 8.1 SDK ddraw.lib (short format, LIB 7.00.9210: descriptor + null thunk) |
  | 19.9049 x3 | - | 3 | DX 8.x dinput.lib with DirectInputCreateA a long member (LIB 5.12.9049) |
  | 93.2179 x13 + 93.2067 x2 | - | 15 | Platform SDK import libs built by LIB 7.10 (Feb 2003 PSDK): kernel32 user32 gdi32 advapi32 ole32 winmm ws2_32 (7 x descriptor + null thunk + __NULL_IMPORT_DESCRIPTOR; one library from build 2067) |
  | 19.8034 x17 | 17 | - | goes with the VC98 libraries above |
  | 4.8447 | 4 | 53 | Miles mss32.lib in long format made by VC6 LIB (31 used + 2 + 20 AIL_ imports of removed functions); ours 4 = the generated mss32 / ddraw descriptor + thunk |
  | 1.0 Import0 | 215 | 191 | after the libraries above 215 - 31 (mss32 long) - 1 (DirectInputCreateA long) = 183: 8 more PSDK imports of removed functions |
  None of these libraries is on this machine (searched C:\Tools, Program Files (x86), Program Files, the user
  folders and D:; only DXSDK61, DXSDK8's dxguid / strmiids, VC98's and zig / llvm-mingw's GNU-format libraries).
  Even with them the counts need 3 old-name CRT calls, 20 AIL_ imports and 8 PSDK imports from removed functions
  (invented code: new code COMDATs move the ICF fit, s18) before the 147 Rich bytes can match; and LINK's entry order
  (ours puts 1.0 before 0.0, the original 0.0 before 19.9049 / 93.x / 1.0) is only checkable with them.
- **State at s22's end**: .text 496 (sv_HandleSelectionMouse 489 incl. relocations, d3anim_CreateMorphAnim 4,
  d3sndw_Update's zero 3), .rdata / .data / .rsrc 0, headers 334. ICF survivor_differs=0, commons gaps 0 moved 0.

### Whole-exe: s23 (d3sndw_Update 0.0f)

- **Result (byte in the built object)**: `(d3sndw_Vol[type] * 0.0f) / (..)` with the literal, plus `int nfound = 0;`
  at the declaration (a dead initializer, no code; the `nfound = 0;` before the probe stays). The fmul binds
  `__real@00000000` (0x5eb788, ch.obj's copy), the static `d3sndw_Zero` is gone; 0x631144 is the alignment hole
  between d3sndw_N (unsigned short, 0x631140) and the 8-aligned d3sndw_Snd (0x631148) again, so .bss keeps its
  extent with nothing there. .text 496 -> 493 (sv_HandleSelectionMouse 489, d3anim_CreateMorphAnim 4), .rdata /
  .data / .rsrc 0, headers 334; ICF survivor_differs=0, commons gaps=0 moved=0, every d3_snd function byte.
- **The 4 bytes**: the probe loop's latch reloads two split pieces, original `mov eax,[k]` / `mov ebp,[esp+0x18]`
  (nfound) / `inc eax` / `mov esi,[esp+0x50]` (found[1].pan); every literal form had esi first, then ebp (`8b 74 24
  50` and `8b 6c 24 18` swapped around the `inc`, the scheduler's order of the two LOADs).
- **Mechanism** (`C2TRACE_IDS=1 c2trace.py --raw`, the CNEW / CFREE lines; static, literal, double literal and
  int-store forms compared):
  1. The two reloads at one edge follow the candidate record ids of their pieces (here the larger id first), and
     records come from a LIFO free stack ("Two reloads of callee-saved values", vc6-matching.md). The pieces in
     question are made by the bulk split after d3sndw_Type takes ebx; they pop the stack in ascending old id.
  2. A float constant is an allocation candidate only when its weighted reference count (1 << loop depth per
     reference) reaches 2. `dir.y = 0.0f` alone is one reference (an immediate store of the constant's bits; no
     candidate, the peephole then uses the zero register esi); the fmul alone is one reference too (int store of
     dir.y + literal: no record for `__real@00000000`). Both together make it a candidate that is live from
     dir.y to the fmul, across d3_Normalize and map_Region; a float candidate cannot live in a register across
     a call, so pass 0 splits it at both (SPLITMARK `extra{ _dist __real@00000000 }` at both calls): two extra
     pieces (CNEW 39, 38).
  3. Pass 0's pieces pop the stack left by the freed float locals: seven records on top (the batch `e c 5 2c 14
     13 25`), below them 0x39 0x38 0x37 (three float fields first used in the k loop). The static form pops seven
     (dist x2, the five other float constants) and stays inside the batch; the literal pops nine and takes 0x39 /
     0x38, frees them again right above the record of the 63.0f constant, and the later split hands 0x38 to
     found[1].pan's piece (static: 0xe) while nfound's piece keeps the batch's fourth record (0x2c; static 0x2a).
     0x38 > 0x2c: the order flips.
  4. Why no declaration set helped: the single-use frees are a hash walk over symbol ordinals, which only
     permutes the seven-record batch; the two extra pops always reach below it, so found[1].pan's piece is
     always 0x38 / 0x39 and nfound's is always one of the seven (all smaller). (Read from the stack model, not re-measured per set.) 170 headers, 512 typedef shifts and
     307 declaration moves were all the control's code for that reason. The double literal `0.0` has the
     original's latch (a real8 constant with one reference is no candidate) but `fmul qword`.
  5. The fix moves nfound instead: the webs are created in order of first assignment, so `int nfound = 0;`
     makes nfound the first local web (record 5 instead of 0x10; the three float fields before it move to c / e
     / f). The split re-creates its pieces among the constants (0x53, 0x52) and nfound's 0x52 stays above
     found[1].pan's 0x38: the original's order. Any initializer value works (0, -1, 1: the store is dead and
     deleted); a statement `nfound = 0;` before the first `if` is the same code.
- **Search that found it**: a dead-initializer sweep on the literal form (every scalar local with 0 / -1 / 1 or
  0.0f / 1.0f, the struct locals with `= {0}`: 53 variants, 1.3 s in one `dcp try`): only nfound gives byte, every
  other scalar is the literal's code, the out-parameters and structs change the frame. flip.py on the literal
  base (821 mutants, 51 s, --want the latch order plus `fmul DWORD PTR __real@00000000`) showed the lever class
  first: one more float-constant candidate (`1.0f -> 2.0f` in one of its uses, `0.0005f -> 1.0005f`) or another
  `k` start turns the latch, i.e. anything that moves the record stack by the right amount.
- **Ruled out on the way** (all on the literal): spellings of the zero (`0.0`, `0.`, `0e0f`, `0.0L`, `(float)0`,
  `-0.0f`, `0.0f * 0.0f`, `(0.0f + 0.0f)`, `(39.37f - 39.37f)`, `(dist - dist)`, `(float)(nfound * nfound)`,
  operand order: C1 / the optimizer fold all float forms to the same constant reference before allocation; the
  double forms give `fmul qword`); forms of `dir.y = 0.0f` (`= 0`, `= 0.0`, casts, `dir.v.y`, through a float
  pointer: the same code; through an int / pointer lvalue or memset: the latch is right but the store takes
  ebx, the general zero, instead of esi); memset / chained clears of dir (stores stay, no dead-store removal
  on an address-taken struct). The parentheses are part of the form: `Vol * 0.0f / (..)` without them moves the
  `mov [esp+0x14],eax` across the fdivp (2 ins).
- **Rule for the next reload-order hunk**: run the dead-initializer sweep (one `dcp try`) before any header or
  typedef sweep; and when a constant gains a second reference across calls, expect two more pass-0 pieces.

### Whole-exe: s24 (last two functions)

- **Result**: neither function byte, no source change. .text 493 before and after (sv_HandleSelectionMouse 489,
  d3anim_CreateMorphAnim 4); the s23 method (record stack, dead initializers, flip.py) was run on both and does
  not decide either hunk. The per-function detail is in the journals (sv s73, d3anim s24); below is what holds
  beyond them.
- **sv_HandleSelectionMouse** (`push ebx` vs `push 0` at d3_FindObject):
  1. Not a record-id hunk: 137 dead-initializer variants, 131 the control's code, the rest worse.
  2. Not a plain region boundary: with the sprintf block in its own bulk-1 region (probe without the strcpy
     `if`, the IV preheader lands there) `push 0` appears, but `t = -1` then is `or ebp,-1` instead of the
     original's `mov ebp,edi`. The original has the -1 web's register live through the block and the 0 web's
     not, though both webs are in the same bulk-1 set.
  3. Not pressure: the counts at the two calls are 3..5 of 7 (`C2TRACE_CNT=e`); forcing them (`C2CNTADD`) spills
     t first. Not one score: 640 single `C2HACKQ` runs (queue ordinals 1..80, 8 deltas) give no diff 0 and no
     run with `push 0` and `mov ebp,edi` together.
  4. Left: a split of the zero web alone (one-by-one GROW / CUT) or a later bulk split that holds it after -1
     has edi; no source form found.
- **d3anim_CreateMorphAnim** (order of the mesh / dmesh reloads at 0x434319):
  1. Two independent toggles, both dead initializers: `float z = 0.0f;` swaps only the bone-loop spill slots,
     `int i = 0;` swaps only the dframe / a reload pair at 0x43498c. Neither moves the mesh / dmesh pair, and
     no declaration set makes either text byte.
  2. From the record trace the original's order needs the pass-1 piece of mesh above the bone temps' ids
     (> 0x4b); the only mutations that do it change the int constant table (`k < 4` -> `k <= 4`, `k++` ->
     `k--`: the site is right, three other order pairs and the constant are wrong).
- **Equal-arm trees, when they survive to allocation** (measured on both functions): a single-level `if / else`
  with identical arms, and any tree whose leaves are constants or copies of a local, fold before allocation
  (same block count and candidate set as without them: the control's code). Leaves that repeat a global load
  survive and vanish afterwards (the known form). Leaves with an indirect load (`x = src->nbones`) get
  different temp registers per arm and do not vanish (300+ ins). Arms that are calls are never merged.
- **A float 0.0f store through an int or float lvalue cast gives no `__real@` record** (trace identical to the
  control), so it cannot be used to move the record stack.

### Whole-exe: s25 (d3anim_CreateMorphAnim)

- **Result (byte in the built object)**: three changes together, none adds code. (1) no local `z` in the packed
  block: `tmp[i].z = dmesh->vtx[i].z - mesh->vtx[i].z;` and `min / max(.., tmp[i].z)` (the compiler forwards the
  stored value itself: same `fst [ebp+0x10]`); (2) the vertex copy as `static __inline void d3anim_Copy3(void
  *dst, void *src, int len) { __asm {..} }` above the function instead of the D3ANIM_COPY3 block macro (macro
  removed from d3_anim.h); (3) the unit's tie-break include `d3_io_t.h` (home of D3BGF) instead of `d3_io_b.h`
  (which includes it). .text 493 -> 489 (sv_HandleSelectionMouse alone), .rdata / .data / .rsrc 0, headers 334;
  ICF survivor_differs=0; every d3_anim function byte (d3anim_CreatePath too); only sv_HandleSelectionMouse is
  below byte. The 15-line `if (0)` block stays (13..24 lines work now, none: sib 32).
- **Mechanism, measured with a new proxy knob** `C2STK=N:i0.i1.i2..` (c2trace.c: after the Nth record creation
  relink the top K records of the candidate free stack, new order = old[i0], old[i1], ..; an index left out drops
  the record). Swapping one pass-1 piece's record with a deeper one, for all 14 pieces x 25 deeper records:
  1. The stack the pass-1 pieces pop is, from the top: the int constants freed at pass-1 start (0x58, 0xc, 3:
     ids 15 12 11), then the **float batch**: the float candidates that end pass 0 unsplit, freed in ascending
     id (mx.z on the FP stack, v.x, the three hoisted reciprocals temp#559 / 562 / 569: 1d 32 43 44 45), then
     older frees. The pieces pop in ascending old id (const 0, count, dmesh, const 2, mesh, frame, dst, a,
     dframe, n).
  2. Site 3 (0x434319, mesh / dmesh) is right iff the pass-1 record of mesh is above the bone-loop temps:
     mesh <-> 57 or 72 gives diff 0, every id below 0x4e does not (the s24 condition, now measured).
  3. The a / dframe reload pair at 0x43498c is right iff the pass-1 record of a is below dframe's (on the base
     of 4.: a <-> any id below dframe's 31 gives diff 0, above not).
  4. Without the local z the forwarded `tmp[i].z` is a compiler temporary with a high record (0x56):
     it is a float candidate, ends pass 0 unsplit and lands on TOP of the float batch. A named float local can
     never do that (locals get low records; z was 2e and was split). With it the fourth pop is 0x56; which piece
     pops fourth, and whether a pops before dframe, is the hash order of the first webs' records (the
     single-use constants' frees), i.e. the unit's symbol count at the function.
  5. Symbol count: on the z-less text with `int i = 0` (count's web last) the macro form is byte with 18..22
     more symbols before the function body (unused locals in it = typedefs before it; 14..17 typedefs at the
     unit's start), while d3anim_CreatePath needs -8..+12 at the unit's start: no single header gives both (187
     headers added / replacing, with and without D3ANIMBOX moved up: none). The inline function form has a
     second window at -6..-3 symbols (and 17..21); headers replacing d3_io_b.h that give it with CreatePath byte:
     d3_io_t.h, cm_bomb.h, d2_types.h, d3_sky.h, f3snd_types.h, poker.h, sv.h, udp_types.h (added after
     d3_io_b.h: ahm.h, chc.h, d3_interface.h, d3_sm.h, dd_vesa.h, mission_types.h, mov.h, net.h). d3_io_t.h is
     the one the unit uses a type of. In that class `int i = 0` is not needed (same code with and without).
     Final pass-1 pops: const 0 15, const 2 12, a 11, mesh 56, frame 45, dst 44, count 43, dframe 31, dmesh 1d.
- **What does not move the hash class**: C1 temporary numbering (`(v.x * 255.0f) * (1.0f / d.x)` = the control's
  code with other temp numbers; if (0) block of 16..24 lines), blank lines / `__LINE__`. Only symbols do
  (locals, typedefs: 1 each; `typedef struct { 2 members }`: 4).
- **Ruled out**: `D3ANIMBOX box` for mn / mx (other frame, 39..47 bytes); sizeof-expression spellings instead
  of the if (0) block (31 combos, sib 32 stays); reciprocal spellings (`v.x * 255.0f / d.x`, `(v.x / d.x) *
  255.0f`: other FPU code; the explicit `* (1.0f / d.x)`: the control's code and records).
- **Rule for the next reload-order hunk**: list the float batch (the last CFREE run before the first `BLOCKS`
  line) and the pass-1 creations; a value the compiler forwards itself gets a high record, a named local a low
  one. Then sweep unused locals 0..63 in the function (one `dcp try`) to see the symbol windows before looking
  for the declaration that supplies the shift.

### Whole-exe: s26 (sv_HandleSelectionMouse)

- **Result (byte in the built object; the exe's .text / .rdata / .data / .rsrc all 0 differing bytes, headers
  334; .text 489 -> 0)**: the last function. Hunk: `push ebx` (the zero register) for the third argument of
  `d3_FindObject(ai_ClickedObject, 0x100, 0, name)` where the original has `push 0`, with `mov ebp,edi` (t = -1
  from the -1 register) three instructions earlier in the same block. Source change: only the sizes of the
  equal-arm trees (now written with a `SV_ARMS(test, body)` macro above the function): depth 5 on
  ai_PlayerBuilding (32 leaves, was 16), a new depth 3 tree on the ai_FallbackBuilding arm (8 leaves), depth 2
  in the contact loop (4 leaves, was 6). ICF survivor_differs=0, commons gaps=0 / moved=0, no function below
  byte, ledger/tiebreak.tsv untouched (no symbol added: a macro is no C1 symbol).
- **What the original's code says**: the zero is in ebx from the walk loop's latch through the three guards
  (`cmp [X],ebx`), an immediate from the name block's `push 0` to `mov [sv_ClickedContact],0`, and re-made
  (`xor ebx,ebx`) behind the contact loop; the -1 register lives through `t = -1`. So the zero web is cut between
  the `dm_L.lup` guard and the push by a split whose set does NOT contain the -1 web. Region marks of a bulk
  split sit only at block starts / ends, so a boundary at the name block in the FIRST bulk split (cell takes ebx;
  its set holds 0, -1, 1) also cuts the -1 web in front of `t = -1`: `or ebp,-1` (C2USED probe, 67). The cut must
  come from a later split, after the -1 piece has edi.
- **Step 1, the cut (c2trace, three new proxy knobs)**: with the 6-leaf loop tree the strength-reduced IV
  `&ai_SceneCharsEntries[j]` had priority 35, above cell (32): assigned (edi) before the first bulk split, its
  blocks leave the main region (block.used holds edi), the contact loop is a region of its own, the main
  region's zero piece never meets b#2 (ebx) and keeps ebx through the name block. With 4 or 5 leaves the IV has
  19, between cell and b#2 (-12): no loop region; c esi, IV edi, b#2 ebx by the tie order; the zero piece spans
  the loop with {ebp} left; t (ebp only) takes it; the zero and the IV tree's address constants are left without
  a register and t's bulk split (6 candidates, regions; t live = ebp used) cuts the zero in front of the name
  block. Its piece there has one use: savings < 1, immediate. `mov ebp,edi` stays. Found by first forcing the
  state with knobs on the old text (`C2HACKQ=33:50 C2AVAILQ=66:4 C2SAVQ=12:-1`: t before the zero piece, the zero
  piece without ebx, skeleton diff 0), then reading which candidate could take ebx from the zero piece: only
  b#2, behind the loop region.
- **Step 2, the 0 / 1 pair**: after that split the zero piece (prio -41) chose before the constant 1's piece
  (-75) and took ebp, the 1 ebx (119 ins, all a register swap): the waiting byte constant k#0 (the 0x40 of
  `c->scene->flags.fading`, `test byte ptr [eax+0x8c],0x40`; byte-flagged, live across the rebuild loop's calls
  = ebx only, savings 1 = one use at loop depth 1 minus one load) charges 100 x savings on ebx for whoever
  chooses first. `C2SAVQ=12:-1` (k#0 unprofitable) on that text: skeleton diff 0. In source: the piece that
  chooses FIRST takes ebp, so the 1 must be first. Each block a candidate lives through unreferenced costs it
  P(b) * w(b); the zero lives through the top trees, the constant 1 is not live there (its first use is the
  off[] initialiser). About -3 per leaf: top 16 leaves -41, 32 leaves -73 / -71 (5- / 4-leaf loop tree), 33
  -76 / -74, 34 -77, 35 -80 / -82, 40 -97. Window: below the 1 (-75; equal goes to the later-created), above
  k#0 (-84; below it k#0 takes ebx first: 43 ins). Byte: loop 4 + top 34 / 35; loop 5 + top 33..35; top 16 +
  fallback tree 19..21 (loop 4) / 18..20 (loop 5); top 32 + fallback 5..8 (loop 4) / 3..8 (loop 5). Kept the
  one of three full trees (32 + 8 + 4).
- **Ruled out (no source form found, all on the 16 / 6 tree text)**: 580 C2STK record relinks (no `push 0`);
  later bulk splits forced one by one (diff 1; all one by one 149: the original has regions); `goto l; l:`, a
  bare label, `do { t = -1; } while (0)` (no IL block boundary), `__asm { l: }` (slots only), `memset(name, 0,
  0)` (code); equal arms around the sprintf or the FindObject test (arms with calls keep their own argument
  registers: +24 bytes and still `push ebx`); `static __inline` helpers for the name block or the call
  (control, or other argument order); every typed zero for the third argument (char / short / float / pointer
  parameter through a function pointer cast, K&R call, `(void *)0`, `0L`: control); spellings of the fading
  test (`flags.all & 0x40`, byte views, nested if: control). A natural pressure mark is not available: at a
  call the count is 3 + the assigned callee-saved values live across it (sprintf: 2 of 4), at `t = -1` 1 of 7.
- **New proxy knobs (tools/c2dag/c2trace.c, listed in hkdiff.py)**: `C2USED=lo-hi:mask[:nth]` (extra used
  registers of the block at IL lines lo..hi in the nth bulk split: a region boundary on demand),
  `C2BLOCKS=N:nth,..` (the forced block count only in those bulk calls), `C2CNTAT=n,..` (C2CNTADD only inside
  those AF7 calls: a pressure mark made by one chosen assignment).
- **Rule for the next "zero register where the original pushes an immediate" hunk**: read where the original
  re-makes the constant (`xor r,r` / `mov r,1` behind a loop = a piece ended in front of it) and which other
  constant registers survive the same stretch; a web that survives was assigned before the split that cut the
  other. Then look for the candidate that takes the constant's last register inside the stretch (here b#2 in
  the loop) and check that no earlier region boundary (a value assigned before the first bulk split) keeps the
  constant's piece away from it.

### Whole-exe: s27 (original SDK libraries)
- **Which releases** (Rich ids and hints, each checked library against the image): the Platform SDK is **5.2.3672.1
  (August 2002)**, not the Feb 2003 one. download.microsoft.com still serves the PSDK-FULL cab chains of 3672.1 (20
  parts), 3718.1 (16) and 3790.0 (13, Feb 2003), all Authenticode-signed by Microsoft. Only 3672.1 fits: its x86
  kernel32 user32 gdi32 advapi32 ole32 winmm ws2_32 (setup\CoreSDK-common.2.0.cab) give all 178 of the image's
  hints/ordinals, and are LIB 7.10.2179 except User32.Lib = 7.10.2067, which is exactly the original's 93.2179 x13 (6 x
  descriptor + null thunk, kernel32's __NULL_IMPORT_DESCRIPTOR) + 93.2067 x2. 3718.1 and 3790.0 are all 2179, and
  their kernel32 (NeedCurrentDirectoryForExePathA/W, Wow64EnableWow64FsRedirection added) and user32 (one export
  fewer before RegisterClassA) miss 23 + 20 hints by 1..3. DirectX: **8.1** (dx81sdk_full.exe, archive.org item
  dx81sdk_full, md5/sha1 as listed there, signed by Microsoft 2001): ddraw.lib short, LIB 7.00.9210 (25.9210 x2,
  hints 7 / 11 = the image's), dxguid.lib 29.9178, strmiids.lib 28.9178. The original's **dinput.lib is DirectX
  7.0(a)'s** (dx7adxf.exe, archive.org dx7adxf, signed; byte-equal to the DX 7.0 disc's): long-format members of
  LINK 5.12.9049 (19.9049 x3 = DirectInputCreateA + descriptor + thunk) and c_dfDI* objects without a comp id
  (0.0 x2). VC98's (19.8034, short), DX 6.1's (no comp ids at all), DX 8.0's (37.8755 / 28.8830) and DX 8.1's
  (25.9210 / 28.9178) are not it. Sources, hashes and the setup: tools/bootstrap.ps1 (formerly sdk_libs.py).
- **mss32.lib**: VC6 LIB /DEF, LIB /DEF with objects and LINK /DLL all write short import members (tested, also
  `name=internal`, `@n`, NONAME, DATA, CONSTANT): no VC6 tool run on a .def gives the long-format 4.8447 members the
  Rich count (53) asks for. A long mss32.lib (s22's generator, 4.8447 per member) in scratch: Rich 4.8447 2 -> 35,
  Import0 215 -> 184, but .text 496 -> 641,856 and .data 0 -> 544 (its 31 thunk COMDATs join the ICF array).
- **Scratch links** (copy of link.rsp, the patched LINK, LIB = the PSDK first so LIBC's /DEFAULTLIB:kernel32.lib
  opens the same file; scratch s27/measure.py):
  | link | .text | .rdata | .data | headers | IAT at index | Rich entries differing |
  |---|---:|---:|---:|---:|---:|---:|
  | before (VC98 + hint-patched copies, dcp-built ddraw, DX 8.0 GUIDs) | 496 | 636 | 0 | 334 | 13/212 | 12 |
  | + PSDK 3672.1 | 496 | 636 | 0 | 148 | 13/212 | 10 |
  | + DX 8.1 ddraw, dxguid (= the new setup; strmiids 8.1 through dcp: same) | 496 | 636 | 0 | 313 | 13/212 | 7 |
  | + DX 7.0a dinput.lib | 1,159,830 | 650 | 718 | 340 | 13/212 | 5 |
  | + long mss32.lib (on the PSDK link) | 641,856 | 636 | 544 | 148 | 13/212 | - |
  DX 8.1's strmiids.lib linked as is: .text 504 / .rdata 656 (its object's own section order); through dcp's
  image-order object it equals DX 8.0's result, with its native 28.9178. Headers: the count depends on the Rich
  entry count through e_lfanew (12 entries: 0x100, 14 and 15: 0x118 = the original's, 16: 0x120); 16 now because
  VC98's DINPUT.LIB (19.8034 x2) remains next to the original's 15.
- **Why the IAT order does not move**: LINK sorts the `.idata$5` / `.idata$4` contributions by module name in pull
  order (s17), and the libraries change neither which imports are pulled nor their order. Short members of any LIB
  version give the same contributions. The same 13 of 212 entries sit at the image's index, KERNEL32 0/88. The
  original's array held more: the imports of its removed functions (Rich: 8 more PSDK imports, 20 more mss32
  imports in long format), the long DirectInputCreateA, and long mss32 members. Those have to come from sources
  (the removed functions); with them and the long libraries, ICF needs the whole original array too (s18/s22).
- **Rich now** (dcp rich: 16 entries, 7 differ; before 17 / 12): exact 93.2179 x13, 93.2067 x2, 25.9210 x2,
  29.9178 x1, 28.9178 x1; still off 12.7291 7/10 and 10.8047 133/136 (3 old-name CRT calls of removed functions),
  0.0 3/2 (dcp's aliases.obj), 19.8034 2/0 + 19.9049 0/3 (dinput, above), 4.8447 2/53 (long mss32), 1.0 215/191
  (= 191 + 31 mss32 + 1 DirectInputCreateA - 8 PSDK imports of removed functions).
- **Project setup**: decompanion.toml `[paths] psdk = C:/Tools/PSDK3672`, `dxsdk81 = C:/Tools/DXSDK81` (dxsdk8
  dropped), `[toolchain] lib_dirs = ["{psdk}/Lib", "{dxsdk81}/lib"]` (dcp takes each DLL's import library by name
  from there, so no hint-patched copies or built ddraw.lib any more), archives dxguid / strmiids from {dxsdk81}. dcp
  build: gate=ok, functions below byte 0, ICF survivor_differs 0, .text 496 / .rdata 636 / .data 0 / .rsrc 0 as
  before. The installed dcp still builds mss32.lib from the image's imports. The decompanion checkout's
  uncommitted "build from source" work drops that, and then needs an import_defs mss32.def.

### Whole-exe: s28 (IAT order)

- **Result**: LINK itself writes the original's import address table: 212/212 entries at the image's index in all
  10 DLLs (was 13/212), from 28 imports of removed functions added to the sources. .text 496 -> 0, .rdata 636 -> 0,
  .data / .rsrc 0: every section is byte-equal. Left: the Rich header and the link time stamp (144 header bytes).
- **The sort (LINK.EXE 0x40f580, comparator 0x40f630, null thunks 0x40f680)**: for the `.idata$5` group (and the
  same for `.idata$4`, so INT order = IAT order) LINK copies the contributions into an array in list order = the
  order the members were loaded (/VERBOSE "Loaded lib(X.dll)"), calls `qsort(arr, n, 4, cmp)` with cmp = strcmp of
  the archive member name ("KERNEL32.dll", "mss32.dll"; case counts: upper case sorts first), and relinks the
  list. Then each DLL's null thunk (`\177X_NULL_THUNK_DATA`) moves behind the last contribution of its name. The
  imports of functions /OPT:REF removes later are still in the array. The key sequence is all that counts: the
  number of contributions per library search and their order; VC6's qsort is not stable (s17/s18), so the order
  inside one DLL is a function of the whole sequence (3-cycles "b c a" are its typical trace).
- **The array** = load order: one batch per library search, the libraries in command-line order; inside a batch
  the imports in first-reference order (object link order, then the object's symbol table: functions in source
  order, inside one function the externals in REVERSE order of first use, s10). A DLL's null thunk comes at the
  end of its first batch. KERNEL32 has three batches: the game's, LIBC's (41) and the old names' (getcwd: 3);
  LIBC's contain DeleteFileA, IsBadWritePtr and SetConsoleCtrlHandler, which /OPT:REF drops (Rich 1.0 counts them).
- **Simulator**: `python tools/iat/iatsim.py [--orig] [--dump FILE] [--dir LINKDIR]` builds the array from link.log
  (Searching / Found / Loaded), sorts it with `vc6_qsort_perm` (tools/icf/icfsim.py) and compares with our image
  or the original's. Validated before use: our link 212/212 (array 225, all 10 DLLs exact), a scratch link with
  DX 7.0a dinput.lib and a long-format mss32.lib 212/212 (long members sort the same; their name is read from
  `.idata$6`). The image's hint/name strings (.idata$6, pull order, 201 strings) equal ours, so the visible named
  imports are pulled in our order; only hidden members and WS2_32's (ordinals, no strings) were free.
- **The input that gives the original's table** (scratch `s28/model.py`, `search*.py`, `final.py`: DFS over the
  hidden counts per search batch, every run capped): extra members per batch [KERNEL32 game, USER32, GDI32,
  ADVAPI32, ole32, WINMM, WS2_32, DINPUT, mss32, DDRAW, KERNEL32 LIBC] = [0, 3, 3, 0, 0, 0, 1, 0, 20, 1, 0],
  array n = 253. It is the only count vector found, and it is the Rich arithmetic of s22 (8 PSDK-side + 20 mss32).
  No extra kernel32 import. Places:
  | DLL | hidden | place in the batch (0-based) | source place |
  |---|---:|---|---|
  | USER32 | 3 | 39..41, after ShowWindow (mov), before UnregisterClassA; also 42..44 or 48..50 | main, before main_DestroyWindow |
  | GDI32 | 3 | 6..8, after CreateCompatibleDC (dd_vesa), before GetStockObject (main_CreateWindow) | the same function |
  | WS2_32 | 1 | 14, and gethostbyname pulled at 13 (ours had it at 17): [udp's 13], gethostbyname, H, getsockopt, shutdown, select, connect, inet_addr, recv, send | end of udp: gethostname() then gethostbyname() in one function |
  | DDRAW | 1 | 1 or 2 (after DirectDrawCreate) | dd_vesa, before dd_Init |
  | mss32 | 20 | 0, 1, 12, 20..26, 30..32, 39, 40, 43, 46..49 of 51 (one of >= 200,000 solutions; the one with the fewest runs, 7) | sfx: 2 before sfx_Startup, 1 before sfx_AllocSample, 7 before sfx_SetSampleVolume, 3 before sfx_SampleStatus, 2 before sfx_SetStreamLoopCount, 1 before sfx_StreamStatus, 4 before sfx_TimerHighestDelay |
  Which imports the hidden ones were is not in the image; only count and place are. Chosen: BeginPaint, FillRect,
  EndPaint / SetBkMode, SetTextColor, TextOutA (main_PaintWindow), gethostname (udp_LocalAddresses),
  DirectDrawEnumerateA (dd_EnumDrivers), 20 AIL_ calls as sample / stream wrappers in sfx's style. All marked
  `/* unlinked, removed by /OPT:REF: IAT order */`. No string or float literal in them (a removed function's
  literals stay in the image, s19).
- **mss32.lib**: the 20 AIL_ imports need a library that has them; dcp's library from the image has only the 31.
  `tools/toolchain/mss_lib.py` builds mss32.lib from the game's Mss32.dll (Miles 6.1c, 351 exports; the image's
  hints are the DLL's export name indexes): a stub DLL with the same export table, VC6 LINK /DLL /IMPLIB.
  `[paths] mss`, `lib_dirs += {mss}/lib`. **`LIB /CONVERT x.lib`** (LINK /LIB /CONVERT, found in LINK's usage
  strings) rewrites short import members as long COFF objects with @comp.id 4.8447: this is how a 4.8447 x53
  library comes about (s27's "no VC6 tool makes long members" was wrong). `{mss}/lib-long` holds it, unused: dcp
  refuses long-format import libraries (decompanion improvement-reports/link-long-import-libraries.md).
- **ICF refit**: 24 new code COMDATs entered LINK's /OPT:ICF array; 4 of 7 survivors moved (.text 664,933).
  `icfs FILE modk 3 ..` (new mode: K named functions with other keys, random trials) found the region: chc_ArgFloat
  64,3 -> 32 with 3 or 4 relocations, udp's new function >= 96 (any relocations), one sfx wrapper >= 96. Done as
  chc_ArgFloat 32,3 (`errno = 0; return atof(evt_Cur->pc);`), udp_LocalAddresses 112,2, sfx_GetSamplePos 96,3:
  survivor_differs=0. With only the new functions as levers no pair and no triple fits (4 of them do).
- **Tie-break**: main_PaintWindow in main flipped main_RoundReport (2 bytes). No header the unit uses helps
  (single extra headers that give byte: amt_ai.h, bio.h, d3_mir.h, d3_par.h, d3s.h, inftrees.h, poker.h, shp.h;
  main uses none of them). The function's own shape does: with 6 parameters (wnd, x, y, text, len, col) every
  function of main is byte; with 1..5 not. Kept that way, said in its comment.
- **cl symbol order rule used** (scratch `s28/symord`): confirmed s10's rule for imports: `f() { a(); b(); }` puts
  __imp__b before __imp__a in the symbol table, so LINK pulls b's member first.
- **The three old-name CRT calls (Rich 12.7291 x10, 10.8047 x136)**: OLDNAMES.LIB's members are alias objects (one
  weak external each, machine 0); scratch `s28/oldc.py` lists the old names whose LIBC member is not loaded yet,
  is one C member (comp id 10.8047) and brings no new import: creat, ecvt / fcvt, eof, fgetchar, filelength,
  fileno, fputchar, gcvt, getw, lfind, lsearch, putw, rmtmp, strlwr, swab, tell, umask (strdup, unlink, chsize,
  the lowio names are loaded already and would add only the alias; strrev / strset / strnset / memicmp / memccpy
  are MASM members). A LIBC member reached only from a removed function leaves no byte in the image (LINK drops
  its sections as it does for unlink.obj's DeleteFileA), so which three they were cannot be read; chosen: strlwr
  (vfs_LowerCase, beside vfs_UpperCase's strupr) and filelength(fileno(fp)) (vfs_RealFileSize). Rich: 12.7291 7 ->
  10, 10.8047 133 -> 136, both exact; the IAT stays 212/212 (no new import, the kernel32 tail keeps its counts).
- **ICF with them**: the three LIBC members put code COMDATs (158,7), (120,7), (8,0) at the array's end: alone they
  move 2 of the 7 survivors, with the two calling functions (16,1), (32,2) in vfs 5. No triple of the candidate members above leaves the fit alone (4,896 ordered triples x two
  places, scratch `s28/trip.py`: at most 5 right), no single inserted function repairs it (icfs ins1), and no three
  functions of one key at one place (trip3.py). `icfs modk 4` found one family, a box: ch_SlowDown raw 144..192,
  vfs_RealFileSize 144 or 160, two sfx wrappers 96 or 112 (875 of 150,000 samples of that box hit; relocation
  counts free). Done: ch_SlowDown 160,7 (clamped blend towards 0.4f, still its only literal), vfs_RealFileSize
  144,6, sfx_GetStreamPan 96,3, sfx_ActiveSamples 112,4. survivor_differs=0, every section 0.
- **Rich now** (dcp rich: 16 entries, 5 differ; s27: 7): the five are dcp's: 4.8447 2/53, 19.9049 0/3, 19.8034
  2/0, 1.0 243/191 (long-format mss32.lib and DX 7.0a dinput.lib, which dcp refuses) and 0.0 3/2 (dcp's
  aliases.obj). A scratch link of dcp's link.rsp with the two long libraries (`s28/lk.sh L3`, before the old
  names) has the original's 15 entries with 4.8447 x53, 19.9049 x3 and 1.0 x191 exact, IAT 212/212, and .text
  507,446 differing: the 52 long members' thunk COMDATs enter the ICF array, so that step needs its own refit.
  The entry order differs there too (ours 28.9178, 29.9178, 25.9210 and 0.0 after 1.0). Reports: decompanion
  improvement-reports/link-long-import-libraries.md, rich-aliases-obj.md.
- **Headers**: 144 differing bytes = the Rich area 0x80..0x107 with its checksum and the link time stamp.
- **State at s28's end**: .text 0, .rdata 0, .data 0, .rsrc 0, headers 144; IAT 212/212; gate=ok, functions
  below byte 0, ICF survivor_differs=0, commons gaps 0 moved 0.

### Whole-exe: s29 (long import libraries, Rich)

- **Result**: the original's long-format import libraries are linked (dcp 704a291af4bb takes an import library as it
  is): every section stays byte-equal, IAT 212/212, ICF survivor_differs=0, and of the PE file 26 bytes differ
  (s28: 144): the Rich entry order and 0.0 count (22 bytes) and the link time stamp (4), all three dcp's (below).
  The Rich checksum (the key) is already the original's: it sums `rol(compid, count)`, order-free, and 0.0 adds 0.
- **Setup**: decompanion.toml `[paths] dxsdk7 = C:/Tools/DXSDK7A`, archives `{dxsdk7}/lib/dinput.lib` in place of
  VC98's DINPUT.LIB (dcp takes the declared archive of that name as DINPUT.dll's import library), `lib_dirs`
  `{mss}/lib-long` (the LIB /CONVERT mss32.lib) in place of `{mss}/lib`; dcp adds the mss32lib unit to its copy as
  before. Rich then: 4.8447 x53, 19.9049 x3, 1.0 x191 exact, 19.8034 gone; 15 entries, 1 differing (0.0 3/2).
- **ICF model fix**: tools/icf/icfsim.py took the wrong member of a long-format library (every member of
  mss32.lib / dinput.lib is named `x.dll`; it matched the found symbol's text anywhere in a member, so
  `__IMPORT_DESCRIPTOR_DINPUT` picked DirectInputCreateW's thunk): it now takes the member that defines the symbol.
  Model then exact 7/7 against link.log, array 5154 (52 new 6-byte thunk COMDATs (6,1) at the libraries' load
  places). Before the refit 2 of 7 survivors right (.text 1,085,754 bytes off).
- **Refit**: `icfs FILE scan1 DSLO DSHI DRLO DRHI [NAME=S,R..] NAME..` (new mode: every single key change of the
  named functions on top of fixed keys, with the mask of right groups) and a beam search over it (scratch
  `s29/beam2.py`) over the 58 functions marked `removed by /OPT:REF`. Groups 1..4 are all key (16,0) (sv_ReturnZero,
  ai_AlwaysTrue, d3io_NoopCallback, ai_MsgNoOp), so only their relative order after the sort counts. Single
  changes fix any one of them, never two; random `modk 3` (2M trials) found 3-lever fits, e.g. {ch_SlowDown >= 288,
  d3iot_ScreenSize 64..144, ai_WindowFadeAlpha 160..192}, each lever with a wide range with the others fixed. Done
  step by step, measuring the real keys after each build: ch_SlowDown 160,7 -> 304,10 (rescales its running
  animation slots slot / sitSlot / morph with the new speed scale, lower clamp 0.4f; no new literal),
  d3iot_ScreenSize 48,3 -> 64,5 (`if (!info || dist <= 0) return 0;`, 0.0 is in d3_io_t's pool before it), and in
  place of ai_WindowFadeAlpha the cheaper main_PaintWindow 128,6 -> 160,6 (range 160..192; a null check and
  `len < 0` -> strlen, an intrinsic: no new extern, so main's import order stays). survivor_differs=0.
- **Tie-breaks**: none flipped; main_RoundReport stays byte with main_PaintWindow's six parameters, every function
  byte after each step.
- **Rich order rule (scratch links of dcp's link.rsp, s29/A, B)**: read backwards the entries are the comp ids in
  LINK's load order: the resource object and the game objects, then the libraries in search order. Ours differs in
  two places: 0.0 sits among the objects (aliases.obj, on the command line), and 25.9210 / 29.9178 are swapped. A:
  ddraw.lib and dxguid.lib swapped on the link line -> 28.9178, 25.9210, 29.9178 as the original, every section
  identical (dxguid has only GUID data, ddraw only imports). B: A without aliases.obj -> all 15 entries and the
  order exactly the original's. So the original searched dxguid.lib before ddraw.lib; dcp puts the import
  libraries (import directory order) before every declared archive and cannot express it.
- **aliases.obj**: still written by the new dcp, for six view macros (`#define sv_ZoomStartAngleW (*(int
  *)&sv_ZoomStartAngle) /* 0x6f23ac */` ...): link.rs collects every source name of a data address and does not skip
  views. Not worked around in the sources (the address comments are the views' declarations).
- **Time stamp**: LINK 6 stamps time(NULL); LINK.EXE's `time` comes from LNKCRT.dll (our qsort redirect). Scratch
  `s29/tlink`: LNKCRT.def with `time=lnkcrt_time` returning %LNKCRT_TIME% when set; link B with
  LNKCRT_TIME=0x3f7a867a differs from B only in the 4 stamp bytes, and its header equals the original's (apart from
  the pre-refit .text size of that link). With A + B + the stamp the whole file would be the original's.
- **Report**: decompanion improvement-reports/link-rich-order-views-timestamp.md (views in aliases.obj, a declared
  library search order, a declared link time).
- **State at s29's end**: .text 0, .rdata 0, .data 0, .rsrc 0, headers 26 (Rich 0x80..0x107: order and 0.0; stamp
  0x120..0x123); Rich 15 entries, 1 differing count, order no; IAT 212/212; gate=ok, functions below byte 0, ICF
  survivor_differs=0, commons gaps 0 moved 0.

### Whole-exe: s30 (dcp library order, link time)

- **Result**: the linked GildeGold.exe is the original file byte for byte (`cmp` silent; s29: 26 header bytes).
  dcp's link report: `header: the image's (4096 bytes byte for byte)`, `dcp rich`: 15 entries, differ=0,
  original_order=yes; IAT 212/212, every section 0, gate=ok, functions below byte 0, ICF survivor_differs=0,
  commons gaps 0. dcp 9e1a7af (installed e1d7e6b16aae).
- **What the new dcp changed by itself**: aliases.obj is no longer written (views are never aliases, and no object
  references any of the six names): Rich 0.0 x2 and its place between 4.8447 and 19.9049 are the original's with
  no project change. strmiids.lib and dxguid.lib now link unchanged (no GUID object rewritten into the image's
  order): with `&CLSID_FilgraphManager` in mov the strmiids GUIDs moved (.rdata 20, .text 8 differing bytes, first
  0x5eeef0), see below.
- **mov.c**: `CoCreateInstance(&CLSID_FilterGraph, ...)` with `<uuids.h>` (VC98 Include; it declares the GUIDs
  extern without INITGUID). CLSID_FilterGraph and CLSID_FilgraphManager are the same 16 bytes, but each is its own
  COMDAT section of strmiids.obj and LINK places one member's data in its section order; the image's order is the
  member's with FilterGraph (dcp's note `data of strmiids.lib`: the image's 7 at the image's addresses). The
  function stays byte (same code, other relocation target).
- **library_order = ["dxguid.lib", "ddraw.lib"]**: s29's experiment A as a declaration; dcp reports `library order
  declared: dxguid.lib < ddraw.lib (computed: ddraw.lib < dxguid.lib)`, Rich order now the original's.
- **link_time = "0x3f7a867a"** (2003-10-01 07:47:06 UTC): dcp sets LNKCRT_TIME for LINK and refuses a LNKCRT.dll
  that forwards `time`. tools/toolchain/build_lnkcrt.py now builds LNKCRT.dll with `time=lnkcrt_time` (own hex /
  decimal parser, no CRT code; else msvcrt's time() via GetProcAddress), so both DLLs import KERNEL32; qsort moves
  to RVA 0x10c0. Checked on a scratch link (s30/tt): no variable -> the clock, `0x3f7a867a` -> 0x3f7a867a,
  `1234` -> 0x4d2. The toolchain at C:/Tools/MSVC600-SP5PP-qsort is rebuilt (README hashes).
- **mss32: lib_dirs `{mss}/lib-long`, not import_defs**. dcp resolves an import library from import_defs, a
  declared archive, or the first of its name on the library path; the long library is found by the last, and the
  link needs no .def. import_defs cannot give the original's library with VC6 LIB: (1) LIB /DEF writes short
  members only, so Rich 4.8447 x53 / 1.0 x191 and the 52 thunk COMDATs of the ICF fit would be lost; (2) for the
  DLL's decorated exports it cannot make the symbol `_AIL_x@4` importing the name `_AIL_x@4` (scratch s30/deft:
  entry `_AIL_startup@0` -> symbol `__AIL_startup@0` (import name `_AIL_startup@0`, no prefix); `AIL_startup@0`
  and `X=Y` forms -> symbol `_AIL_startup@0` importing `AIL_startup@0`). Tried: `dcp libs def mss32.dll`'s draft
  (31 `_AIL_..@N` entries) with import_defs and without lib-long: link error, the library defines none of the 31
  `__imp__AIL_..` symbols. mss_lib.py's stub DLL + LINK /IMPLIB (name type NAME) + LIB /CONVERT stays VC6's way
  to it. Report: decompanion improvement-reports/import-defs-decorated-long.md.
- **State at s30's end**: the whole file 0 differing bytes (headers 0, .text 0, .rdata 0, .data 0, .rsrc 0); Rich
  15/15, order yes; IAT 212/212; gate=ok, functions below byte 0, survivor_differs=0, commons gaps 0.

### Whole-server: the /OPT:ICF fit (server.dll byte-identical)

- **Result**: the linked server.dll is the original file byte for byte (`cmp` silent; dc4e04a5: 1701 differing
  bytes, all from /OPT:ICF survivors). Header the image's, Rich 9/9 differ=0, IAT 101/101, .reloc estimate 0xef34
  (raw 0xf000), every section 0, 314/314 functions byte, the exe byte-identical, gate=ok for both targets.
- **How**: the knobs are the 12 minimal removed `*GoodBldSum` functions of the .reloc gap (one per trimmed file,
  N reads of gm_GoodBld = N DIR32, key (16 * ceil(8 N / 16), N), sum 474 fixed by the estimate). `icfs anneal`
  (tools/icf/icfs.c, spec tools/icf/server_anneal.spec) moves reads between them and their places within their
  files; tools/icf/minfn.py writes the result:
  `ai=147 cmfight=101@cm_CharWeaponAny f3gmt=51 f3gm=32 ahm=25 gs=24 ls=25 cm=22 amt=19 hmt=18 gv=2 grave=8`
  (dc4e04a5's proportional shares: cmfight at its file's end, f3gmt 48, f3gm 25, ls 23, cm 21, gv 16, grave 7).
- **The reference was wrong for group 2**: server_survivors.json named cm_ExUpdateSmoke as the survivor of cm's 38
  `return 0` handlers (key 16,0); the image's survivor is cm_ExDecisionValue (ledger 0x1000e7e0; the 16-byte
  `xor eax,eax; ret` lies after cm_ExApplication / cm_ExOfficeMessage). A first fit for the old reference matched
  the model 7/7 but left 205 bytes (.text 0x46 at 0x1000e7a0, 135 cm_Handlers pointers): with the reference
  corrected, the next fit is the image.
- **Why group 2 is hard**: its key (16,0) is next to the smallest of the array (only LIBCMT's 3,0 / 8,0 / 13,1
  sort below it), so the 52 elements of the (16,0) run sit in the low part of nearly every partition and their
  relative order is the product of the swaps of every recursion level. A knob changes it mainly when its key falls
  among those partitions or its place shifts the cm handlers' range (array 296 .. 413): the best 7/7 fits all have gv's
  function at (16,2) (2 reads), right above the run, and cmfight's function moved forward in its file (the object before cm). Reads
  alone, or places and pads alone (no read moved), stopped at 6/7 in our runs (groups 1 / 2 / 5 trade).
