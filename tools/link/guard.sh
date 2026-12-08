#!/bin/bash
# guard.sh: the guard and evaluation run after a change to the server (or any second target's) sources.
#
#   bash tools/link/guard.sh [TARGET]        (default server; run from anywhere)
#
# 1. dcp --target TARGET build: the grade counts and any error / failed line;
# 2. the target's Rich header entries that differ, the IAT and header lines of build/link/TARGET/link.json;
# 3. tools/link/imgcmp.py: the section tables, the differing bytes per section, the .reloc estimate;
# 4. the ICF survivors (tools/icf/icfsim.py) and the IAT prediction (tools/iat/iatsim.py, against the image);
# 5. the exe stays byte-identical: dcp build, cmp against the original exe, `dcp check` of both targets.
T=${1:-server}
cd "$(dirname "$0")/../.." || exit 1
echo "== $T build"
dcp --target "$T" build 2>&1 | grep -E "grades|errors=[1-9]|failed=[1-9]|error" | head -8
echo "== $T rich (differing entries)"
dcp --target "$T" rich 2>&1 | grep -v "diff=-$"
uv run python -c "
import json; d = json.load(open('build/link/$T/link.json')); print('iat:', d['iat'][1:]); print('header:', d['header'])" | cut -c1-400
echo "== $T image"
uv run python tools/link/imgcmp.py --target "$T"
echo "== $T ICF survivors"
uv run python tools/icf/icfsim.py --target "$T" | grep -vE " same$"
echo "== $T IAT prediction"
uv run python tools/iat/iatsim.py --target "$T" --orig | grep -E "at_index=[0-9]+/[0-9]+$|DIFFERS|predicted"
echo "== exe"
dcp build 2>&1 | grep -E "grades|errors=[1-9]" | head -3
EXE=$(uv run python -c "import sys; sys.path.insert(0, 'tools'); import target; print(target.original())")
cmp build/link/exe/GildeGold.exe "$EXE" && echo "exe: byte-identical"
dcp check 2>&1 | grep -i "gate" | head -3
