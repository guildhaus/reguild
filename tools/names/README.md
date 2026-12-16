# tools/names: replacing magic numbers by names, by type

`scan.py` parses every unit of the build (its flags from `ninja -t commands`) with libclang and records each integer
literal with the place it flows into: a struct field (`F:AIOBJ.type`), a function argument (`A:gm_CreateObject#1`),
a parameter or variable (`P:` / `V:`), an array index (`IDX:`), a struct initializer, `gm_Query`'s kind-0 values
(`Q:gm_Query.kind0`); plus the relations between such places (compares, assignments, arguments).

`closure.py SPACE` starts from the vetted sinks of one ID space (`SPACE/seeds.txt`, `SPACE/fields.txt`), follows the relations through locals and
parameters only (fields need a human: `closure.py cand` lists them, `deny.txt` keeps the rejected), and writes
`final.json` (the sites) / prints them with `final`. `vars` lists the locals it adopted.

    uv run --no-project --with libclang python tools/names/scan.py <root> find all.json
    python tools/names/closure.py ob|gb|gt cand|vars|final all.json [game dir]

The spaces and their names (all the game's own spellings; `he` the event types, below): `ob` the object prototypes (Data/A_Obj.dat, "ob_" +
the record name), `gb` the building types (Data/A_Geb.dat, "gb_" + the record name), `gt` the building classes
(AIBTYPE.kind; the gt_ list of Resources/textbin_german.bin's Text_D_Gebaeude.res, gt_KONTOR / gt_STATUE ours).
The query functions' argument grammar (which criteria take a value) is QUERIES in scan.py, read from their
switches: gm_Query (0 1 3 4), gm_BuildQuery (0 .. 5).

The defines stand in include/ai_types.h. The names never change the
bytes, so dcp cannot check them: the sink set is the evidence. Note: libclang's Python binding has no
`binary_operator`; scan.py reads the operator token behind the left operand.

## sizes.py: size arguments as sizeof

`sizes.py` parses the same units and looks at the size arguments of memset / memcpy / memmove / memcmp / strncpy,
GetPrivateProfileStringA, fread / fwrite / vfs_fread / vfs_fwrite / ls_Read and mem_Alloc (SIZED in the script:
the subject argument and the size argument). A literal becomes `sizeof(subject)` when the subject variable has
that size, `sizeof(T)` when the element (or, for mem_Alloc, the target pointer's element) has it, and `N * sizeof(T)`
when the value is a multiple of the element size.

    uv run --no-project --with libclang python tools/names/sizes.py <root> sizes.json

Applied (names round 4) were all `sizeof(var)` / `sizeof(T)` forms and the multiples whose element is a struct
(`0x100 * sizeof(AIBLD)`, `0x5008 * sizeof(AIOBJ)`, `0x58 * sizeof(AIBTYPE)`, ...), with the typedef names for clang's
`struct X`; multiples of plain types (`0x8000 * sizeof(short)`) and forms longer than 48 characters were left as
they were. sizeof is unsigned, but every site is a constant call argument: the images stayed equal.

## textids.py: text ids still written as numbers

`textids.py` lists every literal inside the text arguments of io_PrintText / txt_Format / sv_MessageBox(Green) /
cm_MessageBox (from the format on) and inside txt_Ptrs[..] subscripts, with the call's format argument.

    uv run --no-project --with libclang python tools/names/textids.py <root> tid.json

The slot of a literal is read from the game's text files: each .res file of Resources/textbin_german.bin is
`n, first slot, last slot, n offsets (u32), n keys of 0x50 bytes ("_GROUP+k"), n flag bytes, the text size (u32),
the texts`, so slot first + i has key i. A literal became TXT_GROUP (k == 0) or TXT_GROUP + k when the format token
it feeds takes a text ("%s" "%S" "%t" "%mt"); numbers that only look like slots stayed (amounts for "%T", years, the
window pictures of "%ii" / "%ib", util_Random's counts, record indices). Names round 5 (166 + 39 sites) took the
groups the code reaches only this way into include/txt_views.h. By hand: `month + (TXT_MONATSNAMEN - 1)` and
`column + (TXT_ZM_POLITIK_POLITIK - 1)` (1-based indices; the slot's own key is the group before),
`type * 14 + (TXT_GEB_KEIN_GEBAEUDE_NAME + 14)` (the next building kind's name), and lc.c's
`TXT_OBJ_KEIN_OBJEKT_NAME + 2 * ob_MARKTSTAND_...` (the object named by the string beside it).

Note: libclang's offsets are byte offsets; the tools decode the sources as latin-1 so that they index the text.
(Before names round 5 they decoded UTF-8 and missed the literals behind the first non-ASCII character of a file.)

scan.py also takes character literals ('G', '!', ' '): the decompiler printed some ids as characters
(`bl->type == 'G'` is gb_KONTOR, `bt->kind != '!'` gt_STATUE, ai_FindItemGroup's `c == ' '` gb_MINE). They are named
only where they reach a vetted sink, like any literal. Left as characters, for want of names in the data: the good
type '%' (AIGOOD.type), the job kind '(' and the character action '-' (walk, CHACTION.type).

## he: the event types

`closure.py he` names the event types (AIMSG.type, AIJOB.kind) by the exe's own table cm_EventNames ("HE_NULL" ..
"HE_KILL_PLAYER", 115 x 0x20 bytes at 0x625820, indexed by the type). Seeds: the two fields, he_SetEventHandlers'
type, he_FindKind and he_FindEvent's key 0 (QUERIES in scan.py: n pairs of key and value, keys 0 .. 3). Vetted
fields: AICHAR.jobKind (a copy of the job's kind) and AIINFO.type (ai_SendJobOrders sends it as msg.type). The types
0x73 .. 0xa6 have no name in the table: he/ours.txt names them (ours, in the table's manner, from what each handler
does; the game's own words where it has them), and closure.py appends them to the exe's 115. The defines stand in
include/ai_types.h, ours marked so.
