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

The spaces and their names (all the game's own spellings): `ob` the object prototypes (Data/A_Obj.dat, "ob_" +
the record name), `gb` the building types (Data/A_Geb.dat, "gb_" + the record name), `gt` the building classes
(AIBTYPE.kind; the gt_ list of Resources/textbin_german.bin's Text_D_Gebaeude.res, gt_KONTOR / gt_STATUE ours).
The query functions' argument grammar (which criteria take a value) is QUERIES in scan.py, read from their
switches: gm_Query (0 1 3 4), gm_BuildQuery (0 .. 5).

The defines stand in include/ai_types.h. The names never change the
bytes, so dcp cannot check them: the sink set is the evidence. Note: libclang's Python binding has no
`binary_operator`; scan.py reads the operator token behind the left operand.
