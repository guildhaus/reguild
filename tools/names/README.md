# tools/names: replacing magic numbers by names, by type

`scan.py` parses every unit of the build (its flags from `ninja -t commands`) with libclang and records each integer
literal with the place it flows into: a struct field (`F:AIOBJ.type`), a function argument (`A:gm_CreateObject#1`),
a parameter or variable (`P:` / `V:`), an array index (`IDX:`), a struct initializer, `gm_Query`'s kind-0 values
(`Q:gm_Query.kind0`); plus the relations between such places (compares, assignments, arguments).

`closure.py` starts from the vetted sinks (`seeds.txt`, `fields.txt`), follows the relations through locals and
parameters only (fields need a human: `closure.py cand` lists them, `deny.txt` keeps the rejected), and writes
`final.json` (the sites) / prints them with `final`. `vars` lists the locals it adopted.

    uv run --no-project --with libclang python tools/names/scan.py <root> find all.json
    python tools/names/closure.py cand|vars|final all.json

Used for the object prototypes (OBJ_* in include/ai_types.h, from Data/A_Obj.dat). The names never change the
bytes, so dcp cannot check them: the sink set is the evidence. Note: libclang's Python binding has no
`binary_operator`; scan.py reads the operator token behind the left operand.
