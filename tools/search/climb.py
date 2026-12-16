"""Climb: an unattended search for the source form of one function (a beam search over source mutations).

    python tools/search/climb.py NAME --target tl                 # from the tree's text, until byte or --rounds
    python tools/search/climb.py NAME --target tl --rounds 6 --beam 6 --width 150
    python tools/search/climb.py NAME --target tl --ops swap,move,declin   # only these operators (see OPS)
    python tools/search/climb.py NAME --target tl --last-resort    # also the `if (0)` id-shift block (OURS-IDSHIFT)
    python tools/search/climb.py NAME --target tl --declset        # only REPORT the declaration counts that give byte
    python tools/search/climb.py NAME --target tl --base FILE      # start from another whole-definition text
    python tools/search/climb.py NAME --target tl --apply          # a byte result written into the source

The Zig dcp's `dcp try [TARGET] NAME FILE` measures the mutants: FILE holds sections `//-- label`, each the whole
definition (the comment above it stays the unit's). The variants of one round go to dcp try in chunks (dcp compiles
a chunk in parallel, each variant in build/dcp/try/TARGET/K/); dcp try runs are never started concurrently (two runs
share those directories). A definition dcp try cannot find (K&R parameters) or that holds `#if` lines is judged by
the fallback: the unit copied to the scratch directory with the variant spliced in, compiled with the build's own
command (`ninja -t commands`), the function's COMDAT bytes compared with the original's at decompanion/addrs/TARGET.txt's
address, relocation fields masked.

The score of a mutant: (size off the image's, frame off the image's, differing bytes). The frame is read from the
compiled object (`sub esp, N` / `mov eax, N; call __chkstk` at the entry). The beam keeps --beam texts (the best,
and a few random others of the next ranks: the distance is not monotone). Round 1 tries every single mutation;
later rounds --width mutants of each beam text. Nothing is written into the tree unless --apply and byte. The best
text and its diff against the tree go to the cache dir (--out, default the session scratch or build/climb/TARGET).

A mutant need not keep the meaning: a byte result HAS the original's meaning (it compiles to the original's bytes).
Read the result anyway and apply it as the plain code it suggests.
"""
import argparse, concurrent.futures, difflib, hashlib, json, os, random, re, shutil, struct, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "tl"))
import target  # noqa: E402  (tools/target.py: decompanion.toml, the build's command lines)
import coff    # noqa: E402  (tools/tl/coff.py: COFF objects, PE images)

ROOT = target.ROOT
TARGET = "exe"
OUT = None
KEYWORD = re.compile(r"^\s*(if|else|for|while|do|switch|case|default|return|goto|break|continue|\}|\{|#)")
MEMBER = re.compile(r"(?<![\w\.>\]])([A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[A-Za-z_0-9]\w*(?: [+\-] \d+)?\])+)(?!\s*\()")
IDENT = re.compile(r"[A-Za-z_]\w*")
TYPES = ["int", "float"]
CHUNK = 160


def run(cmd, cwd=ROOT, timeout=3600):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=timeout)
    return r.returncode, r.stdout + r.stderr


# --- the function: where it is, its text --------------------------------------------------------------------

class Fn:
    pass


def item(name):
    """the item's facts from `dcp diff TARGET NAME`'s first line"""
    rc, out = run(["dcp", "diff", TARGET, name, "--context", "0"])
    first = out.splitlines()[0] if out else ""
    m = re.match(r"^(\w+) 0x([0-9a-f]{8}) (\S+)\s+ours=0x([0-9a-f]+) size=(\d+) room=(\d+) differing=(\d+).*\bunit=(\S+)", first)
    if not m:
        raise SystemExit("dcp diff %s %s: %s" % (TARGET, name, first or out[:400]))
    f = Fn()
    f.state, f.addr, f.name, f.size, f.room, f.diff, f.unit = m.group(1), int(m.group(2), 16), m.group(3), int(m.group(5)), int(m.group(6)), int(m.group(7)), m.group(8)
    return f


def compile_command(unit):
    """(the build's compile command line of the unit for TARGET, its source path)"""
    for line in target.commands(TARGET):
        if "CL.EXE " not in line.upper() or " /c " not in line:
            continue
        src = line.split()[-1]
        if os.path.splitext(os.path.basename(src))[0] == unit:
            return line, src
    raise SystemExit("no compile command of unit %s for %s" % (unit, TARGET))


def definition_span(text, name, nth=1):
    """(start, end) of NAME's nth definition (ANSI or K&R): from its first line to the closing brace at depth 0"""
    pat = re.compile(r"^[A-Za-z_][^;{}()\n]*\b" + re.escape(name) + r"\s*\([^;{}]*?\)\s*(?:[^;{}()]*;\s*)*\{", re.M)
    ms = list(pat.finditer(text))
    if len(ms) < nth:
        return None
    m = ms[nth - 1]
    i, depth, cm = m.end() - 1, 0, False
    while i < len(text):
        c = text[i]
        if cm:
            if text.startswith("*/", i):
                cm = False
                i += 1
        elif text.startswith("/*", i):
            cm = True
            i += 1
        elif text.startswith("//", i):
            i = text.index("\n", i)
        elif c in "\"'":
            j = i + 1
            while text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return m.start(), i + 1
        i += 1
    return None


def load(name, nth=1):
    f = item(name)
    f.cmd, src = compile_command(f.unit)
    f.path = src.replace("\\", "/")
    f.text = open(f.path, encoding="latin-1", newline="").read()   # latin-1: the bytes round-trip unchanged
    span = definition_span(f.text, name, nth)
    if not span:
        raise SystemExit("no definition of %s in %s" % (name, f.path))
    f.span = span
    f.lines = f.text[span[0]:span[1]].replace("\r\n", "\n").split("\n")
    head = f.text[span[0]:f.text.index("{", span[0])]
    f.knr = not re.search(r"\(\s*(void\s*)?\)\s*$", head.strip()) and bool(re.search(r"\)\s*[A-Za-z_][^;{}]*;\s*$", head.strip()))
    f.fallback = f.knr or any(l.lstrip().startswith("#") for l in f.lines)
    img = coff.Image(target.original(TARGET))
    f.orig = img.read(f.addr, f.room)
    f.oframe = frame_of(f.orig)
    raw = f.orig[:f.size]
    while raw and raw[-1] in (0xcc, 0x90):
        raw = raw[:-1]
    f.oraw = len(raw)
    return f


def frame_of(b):
    """the frame size an entry allocates: sub esp, N (after pushes / push ebp; mov ebp, esp) or mov eax, N; call"""
    i = 0
    while i < 8 and i < len(b):
        if b[i] in (0x50, 0x51, 0x52, 0x53, 0x55, 0x56, 0x57):
            i += 1
        elif b[i:i + 2] in (b"\x8b\xec",):
            i += 2
        elif b[i:i + 2] == b"\x83\xec":
            return b[i + 2]
        elif b[i:i + 2] == b"\x81\xec":
            return struct.unpack_from("<I", b, i + 2)[0]
        elif b[i] == 0xb8 and i + 5 < len(b) and b[i + 5] == 0xe8:
            return struct.unpack_from("<I", b, i + 1)[0]
        else:
            break
    return 0


def obj_function(path, name):
    """(bytes, relocation offsets) of the function's COMDAT in an object"""
    o = coff.Obj(open(path, "rb").read())
    for s in o.symbols:
        if s and coff.undecorate(s[0]) == name and s[2] > 0 and s[4] in (2, 3):
            sec = o.sections[s[2] - 1]
            if sec.chars & coff.IMAGE_SCN_CNT_CODE:
                return sec.data[s[1]:], [r[0] - s[1] for r in sec.relocs]
    return None, None


# --- measuring ----------------------------------------------------------------------------------------------

ROW = re.compile(r"^(\d+) (.*?): (byte|draft|missing) differing=(\d+) size=(\d+)(?: first=\+0x[0-9a-f]+)?(?: grow=([+-]\d+))?")


def measure_try(f, variants):
    """[(label, text)] -> {label: (grow, frame, differing)} through dcp try (chunks, serially)"""
    out = {}
    for at in range(0, len(variants), CHUNK):
        chunk = variants[at:at + CHUNK]
        path = os.path.join(OUT, "%s.try.txt" % f.name)
        with open(path, "w", encoding="latin-1", newline="\n") as fh:
            for k, (label, text) in enumerate(chunk):
                fh.write("//-- %d\n%s\n" % (k, text))
        rc, text = run(["dcp", "try", TARGET, f.name, path])
        if "variants=" not in text:
            if "by a plain scan" in text:              # dcp try does not find the definition: the fallback
                f.fallback = True
                out.update(measure_fallback(f, variants[at:]))
                return out
            sys.stderr.write(text[:2000] + "\n")
            raise SystemExit("dcp try failed")
        for l in text.splitlines():
            m = ROW.match(l)
            if not m:
                continue
            k = int(m.group(1)) - 1
            fr = None
            obj = os.path.join(ROOT, "build", "dcp", "try", TARGET, str(k + 1), f.unit + ".obj")
            if os.path.exists(obj):
                code, _ = obj_function(obj, f.name)
                if code is not None:
                    fr = frame_of(code)
            out[chunk[k][0]] = (abs(int(m.group(6) or 0)), 0 if fr is None or fr == f.oframe else 1, int(m.group(4)))
    return out


def fallback_one(f, k, text):
    d = os.path.join(OUT, "fb", f.name, str(k))   # per function: two climbs may run at once
    os.makedirs(d, exist_ok=True)
    src = os.path.join(d, os.path.basename(f.path))
    with open(src, "w", encoding="latin-1", newline="") as fh:
        fh.write(f.text[:f.span[0]] + text + f.text[f.span[1]:])
    obj = os.path.join(d, f.unit + ".obj")
    if os.path.exists(obj):
        os.unlink(obj)
    cmd = f.cmd.split()
    srcdir = os.path.dirname(os.path.join(ROOT, f.path)).replace("/", "\\")
    new = []
    for x in cmd[:-1]:
        if x.startswith("/Fo"):
            x = "/Fo" + obj
        elif x.startswith("--vc6-depfile="):
            x = "--vc6-depfile=" + obj + ".d"
        new.append(x)
    i = new.index("/c")
    new.insert(i + 1, "/I" + srcdir)
    new.append(src)
    rc, log = run(new, cwd=target.build_dir())
    if not os.path.exists(obj):
        return None
    code, rel = obj_function(obj, f.name)
    if code is None:
        return None
    mask = set()
    for r in rel:
        mask.update(range(r, r + 4))
    while code and code[-1] in (0xcc, 0x90) and len(code) > f.oraw:
        code = code[:-1]                              # trailing padding: compared as the original's is stripped
    n = min(len(code), len(f.orig))
    diff = sum(1 for i in range(n) if i not in mask and code[i] != f.orig[i]) + abs(len(code) - f.oraw)
    grow = 0 if (len(code) + 15) // 16 == (f.oraw + 15) // 16 else abs(len(code) - f.oraw)
    fr = frame_of(code)
    return (grow, 0 if fr == f.oframe else 1, diff)


def measure_fallback(f, variants):
    out = {}
    with concurrent.futures.ThreadPoolExecutor(max(2, (os.cpu_count() or 4) - 1)) as ex:
        futs = {ex.submit(fallback_one, f, k, text): label for k, (label, text) in enumerate(variants)}
        for fu in futs:
            r = fu.result()
            if r is not None:
                out[futs[fu]] = r
    return out


def measure(f, variants):
    return measure_fallback(f, variants) if f.fallback else measure_try(f, variants)


def indent(l):
    return len(l) - len(l.lstrip(" "))


def simple(l):
    """a one-line statement: ends with `;`, no control keyword, parentheses balanced"""
    s = l.strip()
    return bool(s) and s.endswith(";") and not KEYWORD.match(l) and s.count("(") == s.count(")") and not s.startswith("/*") and ":" not in s.split("?")[0][-1:]


def is_decl(l):
    return bool(re.match(r"^\s+(?:(?:struct|union|unsigned|signed|const|static|register)\s+)*[A-Za-z_]\w*[\s\*]+[A-Za-z_]\w*(?:\[[^\]]*\])*(?:\s*=[^;]*)?(?:\s*,\s*\**[A-Za-z_]\w*(?:\[[^\]]*\])*(?:\s*=[^;]*)?)*;\s*(/\*.*\*/)?\s*$", l)) \
        and not re.match(r"^\s+(return|goto|else|break|continue)\b", l)


def body_start(lines):
    """index of the first line after the function's opening brace and its top declarations"""
    k = 0
    # the opening brace on its own line, or (clang-format LLVM style) at the end of the signature's last line
    depth = 0
    while k < len(lines):
        depth += lines[k].count("(") - lines[k].count(")")
        if depth == 0 and lines[k].rstrip().endswith("{"):
            break
        k += 1
    k += 1
    first = k
    while k < len(lines) and (is_decl(lines[k]) or not lines[k].strip()):
        k += 1
    return first, k


UNSAFE = False                                            # --unsafe: moves and swaps without the check below
WORD = re.compile(r"\b[A-Za-z_]\w*")
EXIT = re.compile(r"\b(return|break|continue|goto|case|default)\b|^\s*[A-Za-z_]\w*:\s*$")
ASSIGN_T = re.compile(r"(\*?\s*[A-Za-z_][\w\.]*(?:->[\w\.]+|\[[^\]=]*\])*)\s*(?:[-+*/|&^%]|<<|>>)?=(?!=)")


def _targets(l):
    """what a statement writes, as access paths: `m.time`, `*o2`, `p->x`; an element write is its array (`q[`), a
    ++ / -- operand its name"""
    out = set()
    for m in ASSIGN_T.finditer(l):
        t = re.sub(r"\s+", "", m.group(1))
        out.add(re.sub(r"\[.*", "[", t))
    for m in re.finditer(r"(?:\+\+|--)\s*([A-Za-z_][\w\.]*(?:->[\w\.]+)*)|([A-Za-z_][\w\.]*(?:->[\w\.]+)*)\s*(?:\+\+|--)", l):
        out.add(m.group(1) or m.group(2))
    return out


def _touches(t, l):
    """does line l read or write what target t names (or the whole of which t is a part)"""
    base = WORD.search(t).group(0)
    if t == base or t.startswith("*"):
        return re.search(r"\b%s\b" % re.escape(base), l) is not None
    if t.endswith("["):
        return t in re.sub(r"\s+", "", l)
    flat = re.sub(r"\s+", "", l)
    if t in flat:
        return True
    # the whole object used or written as such (`m = s`, `&m`, `f(m)`): the name not followed by a member access
    return re.search(r"\b%s\b(?!\s*(\.|->|\[))" % re.escape(base), l) is not None


def _call(l):
    l = re.sub(r"\b(if|while|for|switch|return|sizeof)\s*\(", "(", l)
    return re.search(r"\b[A-Za-z_]\w*\s*\(", l) is not None


def _memory(l):
    """a store through a pointer, an element, a field or a global-looking name (what a call may read or write)"""
    return any(("->" in t or "[" in t or "." in t or t.startswith("*") or "_" in t) for t in _targets(l))


def independent(a, crossed):
    """can statement a move over the crossed lines without changing the meaning: no exit or label among them, no
    access path one writes and the other uses, no two calls, no call against a store through memory"""
    if UNSAFE:
        return True
    ta, ca, ma = _targets(a), _call(a), _memory(a)
    for c in crossed:
        s = c.strip()
        if not s or s.startswith(("/*", "//", "{", "}")):
            continue
        if EXIT.search(c):
            return False
        tc, cc = _targets(c), _call(c)
        if any(_touches(t, c) for t in ta) or any(_touches(t, a) for t in tc):
            return False
        if (ca and (cc or _memory(c))) or (cc and ma):
            return False
    return True


# --- the operators: each yields (label, new lines) for the sites it finds -------------------------------------

def op_swap(lines, rng):
    for i in range(len(lines) - 1):
        a, b = lines[i], lines[i + 1]
        if simple(a) and simple(b) and indent(a) == indent(b) and not is_decl(a) and not is_decl(b) and independent(a, [b]):
            yield "swap@%d" % i, lines[:i] + [b, a] + lines[i + 2:]
        elif is_decl(a) and is_decl(b) and "=" in a and "=" in b and indent(a) == indent(b) \
                and not any(re.search(r"\b%s\b" % re.escape(n), b) for n in re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*=", a)) \
                and not any(re.search(r"\b%s\b" % re.escape(n), a) for n in re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*=", b)) \
                and not (_call(a) and _call(b)):
            # two initialised declarations: their initialisers run in declaration order (d3anim_ApplyMotionTo)
            yield "swapinit@%d" % i, lines[:i] + [b, a] + lines[i + 2:]


def op_move(lines, rng):
    for i, a in enumerate(lines):
        if not simple(a) or is_decl(a):
            continue
        for d in (-6, -5, -4, -3, -2, 2, 3, 4, 5, 6):
            j = i + d
            if j < 1 or j >= len(lines):
                continue
            lo, hi = min(i, j), max(i, j)
            if any(indent(lines[k]) < indent(a) and lines[k].strip() for k in range(lo, hi + 1)):
                continue                                  # do not leave the block
            crossed = [lines[k] for k in range(lo, hi + 1) if k != i]
            if not UNSAFE and sum(l.count("{") - l.count("}") for l in crossed) != 0:
                continue                                  # would land inside a block (a loop body runs it again)
            if not independent(a, crossed):
                continue                                  # the move would change the meaning
            rest = lines[:i] + lines[i + 1:]
            at = j if d < 0 else j
            if not UNSAFE and at > 0 and KEYWORD.match(rest[at - 1]) and not rest[at - 1].rstrip().endswith((";", "{", "}")):
                continue                                  # would become the body of a braceless if / else / loop
            if is_decl(rest[min(at, len(rest) - 1)]) and d < 0:
                continue
            yield "move@%d%+d" % (i, d), rest[:at] + [a] + rest[at:]


def op_commute(lines, rng):
    pat = re.compile(r"(?<![\w\.>\)\]])([\w\.\->\[\]]+) (\+|\*|&|\||\^|==|!=|<=|>=|<|>) ([\w\.\->\[\]]+)(?![\w\.\(\[])")
    flip = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
    for i, l in enumerate(lines):
        if l.strip().startswith("for (") or is_decl(l):
            continue
        for m in pat.finditer(l):
            a, o, b = m.groups()
            if a == b or a.endswith("-") or "->" == a[-2:]:
                continue
            # only a whole operand pair: `0x2d + scale * 15` must not become `scale + 0x2d * 15`, nor
            # `x - a + b` become `x - b + a`. The neighbours outside the pair must bind less than any operator.
            before, after = l[:m.start()].rstrip(), l[m.end():].lstrip()
            if not (before == "" or before.endswith(("(", "=", ",", "?", ":", "&&", "||", "return", "{", ";"))
                    and not before.endswith(("==", "!=", "<=", ">="))):
                continue
            if not after.startswith((")", ";", ",", "?", ":", "&&", "||", "]")):
                continue
            new = l[:m.start()] + "%s %s %s" % (b, flip.get(o, o), a) + l[m.end():]
            yield "commute@%d:%d" % (i, m.start()), lines[:i] + [new] + lines[i + 1:]


def op_compound(lines, rng):
    for i, l in enumerate(lines):
        m = re.match(r"^(\s*)([\w\.\->\[\]]+) = \2 ([+\-*|&]) (.*);$", l)
        if m:
            yield "compound@%d" % i, lines[:i] + ["%s%s %s= %s;" % (m.group(1), m.group(2), m.group(3), m.group(4))] + lines[i + 1:]
        m = re.match(r"^(\s*)([\w\.\->\[\]]+) ([+\-*|&])= (.*);$", l)
        if m:
            rhs = m.group(4) if re.match(r"^[\w\.\->\[\]]+$", m.group(4)) else "(%s)" % m.group(4)
            yield "expand@%d" % i, lines[:i] + ["%s%s = %s %s %s;" % (m.group(1), m.group(2), m.group(2), m.group(3), rhs)] + lines[i + 1:]


def fresh(lines):
    used = set(IDENT.findall("\n".join(lines)))
    for n in ("t", "v", "k", "n", "p", "q", "r", "s", "u", "w"):
        if n not in used:
            return n
    k = 0
    while "t%d" % k in used:
        k += 1
    return "t%d" % k


def op_local(lines, rng):
    """a named local for a member / element read that occurs twice or more: assigned before the statement of its
    first use, used in the next few lines"""
    first, start = body_start(lines)
    text = "\n".join(lines[start:])
    seen = {}
    for m in MEMBER.finditer(text):
        seen.setdefault(m.group(1), 0)
        seen[m.group(1)] += 1
    name = fresh(lines)
    wr = r"\s*(=[^=]|\+=|-=|\+\+|--|\*=|\|=|&=)"
    for expr, n in seen.items():
        if n < 2:
            continue
        idx = [i for i in range(start, len(lines)) if expr in lines[i]]
        for a0 in idx:
            if re.search(re.escape(expr) + wr, lines[a0]):
                continue                                  # this use writes it
            # the statement boundary before this use: back up over a multi-line statement's continuation lines
            i0 = a0
            while i0 > start and not (lines[i0 - 1].rstrip().endswith((";", "{", "}")) or (KEYWORD.match(lines[i0 - 1]) and lines[i0 - 1].rstrip().endswith((")", "else")))):
                i0 -= 1
            if KEYWORD.match(lines[i0]) and lines[i0].strip().startswith(("else", "}", "case", "default")):
                continue
            # only uses inside the block that holds the assignment: leaving it (a `}` below its depth, e.g. into a
            # sibling else arm) would read the new local uninitialised on the other path
            inside, d = set(), 0
            for k in range(i0, len(lines)):
                left = False
                for ch in lines[k]:                   # char by char: `} else {` leaves the block, then re-enters
                    d += (ch == "{") - (ch == "}")
                    left = left or d < 0
                if left:
                    break
                inside.add(k)
            done = set()
            for span in (3, 10, 30, 400):
                last = max(k for k in idx if a0 <= k and k - a0 <= span and k in inside)
                if last in done or (last == a0 and lines[a0].count(expr) < 2):
                    continue
                done.add(last)
                for ty in TYPES:
                    new = list(lines)
                    for k in idx:
                        if a0 <= k <= last:
                            new[k] = re.sub(r"(?<![\w\.>])" + re.escape(expr) + r"(?![\w\[]|" + wr + ")", name, new[k])
                    new.insert(i0, " " * indent(lines[i0]) + "%s = %s;" % (name, expr))
                    new.insert(first, "    %s%s%s;" % (ty, "" if ty.endswith("*") else " ", name))
                    yield "local:%s@%d:%s:%d" % (expr, a0, ty, last - a0), new

def op_inline(lines, rng):
    """a local assigned once by a one-line statement, written out at its uses"""
    first, start = body_start(lines)
    for i in range(start, len(lines)):
        m = re.match(r"^\s+([A-Za-z_]\w*) = (.*);$", lines[i])
        if not m or not simple(lines[i]):
            continue
        v, e = m.groups()
        pat = re.compile(r"(?<![\w\.>])" + re.escape(v) + r"(?![\w])")
        writes = [k for k in range(start, len(lines)) if re.search(r"(?<![\w\.>])" + re.escape(v) + r"\s*(=[^=]|\+=|-=|\+\+|--|\*=|\|=|&=)", lines[k]) or re.search(r"&" + re.escape(v) + r"\b", lines[k])]
        uses = [k for k in range(i + 1, len(lines)) if pat.search(lines[k])]
        if writes != [i] or not (1 <= len(uses) <= 4) or pat.search(e):
            continue
        rep = e if re.match(r"^[\w\.\->\[\]]+$", e) else "(%s)" % e
        new = [pat.sub(lambda _: rep, l) if k in uses else l for k, l in enumerate(lines)]
        del new[i]
        yield "inline:%s@%d" % (v, i), new


def op_assign_in_expr(lines, rng):
    """`v = e;` directly before the one statement that reads v: `(v = e)` in that statement"""
    for i in range(len(lines) - 1):
        m = re.match(r"^\s+([A-Za-z_][\w\.\->\[\]]*) = (.*);$", lines[i])
        if not m or not simple(lines[i]) or is_decl(lines[i]):
            continue
        v, e = m.groups()
        pat = re.compile(r"(?<![\w\.>])" + re.escape(v) + r"(?![\w\[\.]|->|\s*(?:=[^=]|\+=|-=|\+\+|--))")
        nxt = lines[i + 1]
        if len(pat.findall(nxt)) >= 1 and not nxt.strip().startswith(("for (", "while (", "do")):
            new = pat.sub(lambda _: "(%s = %s)" % (v, e), nxt, count=1)
            yield "inexpr:%s@%d" % (v, i), lines[:i] + [new] + lines[i + 2:]


def block_end(lines, i):
    """the index of the line that closes the block opened at the end of line i (a line ending with `{`); a
    `} else {` line closes it"""
    if not lines[i].rstrip().endswith("{"):
        return None
    depth = 0
    for k in range(i, len(lines)):
        s = re.sub(r"/\*.*?\*/|\"(?:\\.|[^\"])*\"|'(?:\\.|[^'])*'", "", lines[k])
        if k == i:
            s = s[s.rstrip().rfind("{"):]
        for ch in s:
            depth += (ch == "{") - (ch == "}")
            if depth == 0:
                return k
    return None


def op_arms(lines, rng):
    """a statement after an if { } else { } written at the end of both arms, and the reverse"""
    for i, l in enumerate(lines):
        if not re.match(r"^\s+if \(.*\) \{$", l):
            continue
        e = block_end(lines, i)
        if e is None or not re.match(r"^\s+\} else \{$", lines[e]) or indent(lines[e]) != indent(l):
            continue
        f = block_end(lines, e)
        if f is None or lines[f].strip() != "}":
            continue
        pad = " " * (indent(l) + 4)
        if f + 1 < len(lines) and simple(lines[f + 1]) and indent(lines[f + 1]) == indent(l) and not is_decl(lines[f + 1]):
            s = lines[f + 1].strip()
            yield "botharms@%d" % i, lines[:e] + [pad + s] + lines[e:f] + [pad + s] + [lines[f]] + lines[f + 2:]
        if e - 1 > i and f - 1 > e and lines[e - 1].strip() == lines[f - 1].strip() and simple(lines[e - 1]):
            s = lines[e - 1].strip()
            yield "joinarms@%d" % i, lines[:e - 1] + lines[e:f - 1] + [lines[f], " " * indent(l) + s] + lines[f + 1:]


def op_ifelse(lines, rng):
    """if (c) A; else B;  ->  if (!(c)) B; else A;   and   x = c ? a : b;  <->  if (c) x = a; else x = b;"""
    for i in range(len(lines) - 3):
        m = re.match(r"^(\s+)if \((.*)\)$", lines[i])
        if m and simple(lines[i + 1]) and lines[i + 2].strip() == "else" and simple(lines[i + 3]) and indent(lines[i + 2]) == len(m.group(1)):
            c = m.group(2)
            neg = c[2:-1] if c.startswith("!(") and c.endswith(")") else "!(%s)" % c
            yield "swaparms@%d" % i, lines[:i] + ["%sif (%s)" % (m.group(1), neg), lines[i + 3], lines[i + 2], lines[i + 1]] + lines[i + 4:]
            a = re.match(r"^\s+([\w\.\->\[\]]+) = (.*);$", lines[i + 1])
            b = re.match(r"^\s+([\w\.\->\[\]]+) = (.*);$", lines[i + 3])
            if a and b and a.group(1) == b.group(1):
                yield "ternary@%d" % i, lines[:i] + ["%s%s = %s ? %s : %s;" % (m.group(1), a.group(1), c, a.group(2), b.group(2))] + lines[i + 4:]
    for i, l in enumerate(lines):
        m = re.match(r"^(\s+)([\w\.\->\[\]]+) = ([^?;]+) \? ([^:;]+) : ([^;]+);$", l)
        if m:
            p, x, c, a, b = m.groups()
            c = c[1:-1] if c.startswith("(") and c.endswith(")") and c.count("(") == 1 else c
            yield "ifelse@%d" % i, lines[:i] + ["%sif (%s)" % (p, c), "%s    %s = %s;" % (p, x, a), "%selse" % p, "%s    %s = %s;" % (p, x, b)] + lines[i + 1:]


def op_paren(lines, rng):
    first, start = body_start(lines)
    for i in range(start, len(lines)):
        l = lines[i]
        if "=" not in l:
            continue
        for m in MEMBER.finditer(l):
            if l[:m.start()].rstrip().endswith("(") and l[m.end():].lstrip().startswith(")"):
                continue
            if re.match(r"\s*(=[^=]|\+=|-=|\+\+|--|\*=|\|=|&=)", l[m.end():]) or l[:m.start()].rstrip().endswith("&"):
                continue
            yield "paren@%d:%d" % (i, m.start()), lines[:i] + [l[:m.start()] + "(" + m.group(1) + ")" + l[m.end():]] + lines[i + 1:]


def op_init(lines, rng):
    """an initialiser at a top declaration as the first statement"""
    first, start = body_start(lines)
    for i in range(first, start):
        m = re.match(r"^(\s+)((?:(?:struct|union|unsigned|signed|const|static)\s+)*[A-Za-z_]\w*[\s\*]+)([A-Za-z_]\w*) = ([^,;]+);(.*)$", lines[i])
        if m:
            p, ty, v, e, rest = m.groups()
            new = lines[:i] + ["%s%s%s;%s" % (p, ty, v, rest)] + lines[i + 1:]
            new.insert(start, "    %s = %s;" % (v, e))
            yield "init@%d" % i, new


OPS = {"swap": op_swap, "move": op_move, "local": op_local, "inline": op_inline, "inexpr": op_assign_in_expr,
       "arms": op_arms, "ifelse": op_ifelse, "commute": op_commute, "compound": op_compound, "paren": op_paren,
       "init": op_init}



# --- the operators of rounds 11..17 (declarations, loops, conditions, sums) -----------------------------------

DECL = re.compile(r"^(\s*)((?:(?:struct|union|unsigned|signed|const|register)\s+)*[A-Za-z_]\w*)\s+([^;=()]+);\s*$")


def declarators(l):
    """(indent, base type, [(stars, name, suffix)]) of a plain declaration line without initialisers, else None"""
    m = DECL.match(l)
    if not m or re.match(r"^\s*(return|goto|else|break|continue)\b", l):
        return None
    out = []
    for d in m.group(3).split(","):
        dm = re.match(r"^\s*(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*$", d)
        if not dm:
            return None
        out.append(dm.groups())
    return m.group(1), m.group(2), out


def decl_line(ind, base, ds):
    return "%s%s %s;" % (ind, base, ", ".join("%s%s%s" % d for d in ds))


def blocks_at(lines, lo):
    """per line from lo: the stack of open block lines (each a line ending with `{`) the line is inside"""
    st, out = [], []
    for k in range(len(lines)):
        out.append(tuple(st))
        if k < lo:
            continue
        s = re.sub(r"/\*.*?\*/", "", lines[k])
        for ch in s:
            if ch == "{":
                st.append(k)
            elif ch == "}" and st:
                st.pop()
    return out


def op_declin(lines, rng):
    """a top declaration moved into the innermost block that holds all its uses (frame slot sharing)"""
    first, start = body_start(lines)
    stacks = blocks_at(lines, first)
    for i in range(first, start):
        dd = declarators(lines[i])
        if not dd:
            continue
        ind, base, ds = dd
        for j, (stars, name, suf) in enumerate(ds):
            pat = re.compile(r"(?<![\w\.>])%s\b" % re.escape(name))
            uses = [k for k in range(start, len(lines)) if pat.search(lines[k])]
            if not uses:
                continue
            common = None
            for k in uses:
                s = list(stacks[k])
                if common is None:
                    common = s
                    continue
                n = 0
                while n < min(len(common), len(s)) and common[n] == s[n]:
                    n += 1
                common = common[:n]
            if not common:
                continue
            for b in common[::-1][:2]:
                if b < start:
                    continue
                rest = [x for x in ds if x[1] != name]
                new = list(lines)
                new.insert(b + 1, " " * (indent(lines[b + 1]) if b + 1 < len(lines) and lines[b + 1].strip() else indent(lines[b]) + 2) + "%s %s%s%s;" % (base, stars, name, suf))
                if rest:
                    new[i] = decl_line(ind, base, rest)
                else:
                    del new[i]
                yield "declin:%s@%d" % (name, b), new


def op_declout(lines, rng):
    """a block's declaration moved to the function's top"""
    first, start = body_start(lines)
    top = set()
    for i in range(first, start):
        dd = declarators(lines[i])
        if dd:
            top.update(x[1] for x in dd[2])
    for i in range(start, len(lines)):
        dd = declarators(lines[i])
        if not dd or not (lines[i - 1].rstrip().endswith("{") or declarators(lines[i - 1])):
            continue
        ind, base, ds = dd
        if any(x[1] in top for x in ds):
            continue
        new = list(lines)
        del new[i]
        new.insert(start, "%s%s %s;" % (" " * indent(lines[first]) if first < start else "  ", base, ", ".join("%s%s%s" % x for x in ds)))
        yield "declout@%d" % i, new


def op_declorder(lines, rng):
    """two top declarations swapped, or one declarator moved to the front of its line"""
    first, start = body_start(lines)
    for i in range(first, start - 1):
        if declarators(lines[i]) and declarators(lines[i + 1]):
            yield "declswap@%d" % i, lines[:i] + [lines[i + 1], lines[i]] + lines[i + 2:]
    for i in range(first, start):
        dd = declarators(lines[i])
        if dd and len(dd[2]) > 1:
            ind, base, ds = dd
            for j in range(1, len(ds)):
                yield "declfront@%d:%d" % (i, j), lines[:i] + [decl_line(ind, base, [ds[j]] + ds[:j] + ds[j + 1:])] + lines[i + 1:]
            for j in range(len(ds)):
                rest = ds[:j] + ds[j + 1:]
                yield "declsplit@%d:%d" % (i, j), lines[:i] + [decl_line(ind, base, rest), decl_line(ind, base, [ds[j]])] + lines[i + 1:]


def op_unsigned(lines, rng):
    """an int local declared unsigned int (and back)"""
    first, start = body_start(lines)
    for i in range(first, start):
        dd = declarators(lines[i])
        if not dd or dd[1] not in ("int", "unsigned int", "unsigned"):
            continue
        ind, base, ds = dd
        other = "int" if base.startswith("unsigned") else "unsigned int"
        for j, d in enumerate(ds):
            if d[0] or d[2]:
                continue
            rest = ds[:j] + ds[j + 1:]
            new = lines[:i] + ([decl_line(ind, base, rest)] if rest else []) + [decl_line(ind, other, [d])] + lines[i + 1:]
            yield "unsigned:%s" % d[1], new


FOR = re.compile(r"^(\s*)for \(([^;]*); ([^;]*); ([^)]*)\)(.*)$")


def op_loops(lines, rng):
    """for step order swapped; a loop's counter renamed to another int local not used inside the loop"""
    first, start = body_start(lines)
    ints = []
    for i in range(first, start):
        dd = declarators(lines[i])
        if dd and dd[1] in ("int", "unsigned int", "short", "unsigned"):
            ints += [d[1] for d in dd[2] if not d[0] and not d[2]]
    for i, l in enumerate(lines):
        m = FOR.match(l)
        if not m:
            continue
        p, init, cond, step, tail = m.groups()
        parts = [s.strip() for s in step.split(",")]
        if len(parts) == 2:
            yield "forstep@%d" % i, lines[:i] + ["%sfor (%s; %s; %s, %s)%s" % (p, init, cond, parts[1], parts[0], tail)] + lines[i + 1:]
        ip = [s.strip() for s in init.split(",")]
        if len(ip) == 2:
            yield "forinit@%d" % i, lines[:i] + ["%sfor (%s, %s; %s; %s)%s" % (p, ip[1], ip[0], cond, step, tail)] + lines[i + 1:]
        cm = re.match(r"^([A-Za-z_]\w*) = ", init)
        if not cm:
            continue
        v = cm.group(1)
        end = block_end(lines, i) if l.rstrip().endswith("{") else i + 1
        if end is None:
            continue
        region = "\n".join(lines[i:end + 1])
        for w in ints:
            if w == v or re.search(r"\b%s\b" % w, region):
                continue
            pat = re.compile(r"(?<![\w\.>])%s\b" % re.escape(v))
            new = lines[:i] + [pat.sub(w, x) for x in lines[i:end + 1]] + lines[end + 1:]
            yield "counter:%s>%s@%d" % (v, w, i), new


def elem_type(lines, name, unit_text):
    """the element type of an array or pointer NAME: its declaration in the function, the unit or include/*.h"""
    pat = re.compile(r"(?:^|[;{(,]\s*|\bextern\s+|\bstatic\s+)((?:struct\s+|unsigned\s+)?[A-Za-z_]\w*)\s+(\*?)\s*%s\s*(\[|;|,|\)|=)" % re.escape(name), re.M)
    texts = ["\n".join(lines), unit_text]
    inc = os.path.join(ROOT, "include")
    for root, _d, files in os.walk(inc):
        for fn in files:
            if fn.endswith(".h"):
                texts.append(open(os.path.join(root, fn), encoding="latin-1").read())
    for t in texts:
        m = pat.search(t)
        if m and m.group(1) not in ("return", "else", "sizeof"):
            if m.group(2) == "*" and m.group(3) == "[":
                continue
            return m.group(1)
    return None


UNIT_TEXT = ""


def op_ptr(lines, rng):
    """a[i].f in a loop body as p = &a[i] at the body's head and p->f"""
    first, start = body_start(lines)
    for i, l in enumerate(lines):
        if not (l.lstrip().startswith(("for (", "while (")) and l.rstrip().endswith("{")):
            continue
        end = block_end(lines, i)
        if end is None:
            continue
        body = "\n".join(lines[i + 1:end])
        found = {}
        for m in re.finditer(r"(?<![\w\.>])([A-Za-z_]\w*)\[([A-Za-z_]\w*)\]\.", body):
            found.setdefault((m.group(1), m.group(2)), 0)
            found[(m.group(1), m.group(2))] += 1
        for (a, ix), n in found.items():
            if re.search(r"(?<![\w\.>])%s\s*(=[^=]|\+=|-=|\+\+|--)|(\+\+|--)\s*%s\b" % (ix, ix), body):
                continue
            ty = elem_type(lines, a, UNIT_TEXT)
            if not ty:
                continue
            p = fresh(lines)
            new = list(lines)
            for k in range(i + 1, end):
                new[k] = re.sub(r"(?<![\w\.>])%s\[%s\]\." % (re.escape(a), re.escape(ix)), p + "->", new[k])
            new.insert(i + 1, " " * (indent(l) + 2) + "%s = &%s[%s];" % (p, a, ix))
            new.insert(first, " " * (indent(lines[first]) if first < start else 2) + "%s *%s;" % (ty, p))
            yield "ptr:%s[%s]@%d" % (a, ix, i), new


def op_bracearms(lines, rng):
    """if (c) { A } else { B } -> if (!(c)) { B } else { A }"""
    for i, l in enumerate(lines):
        m = re.match(r"^(\s*)(\}? ?else )?if \((.*)\) \{$", l)
        if not m:
            continue
        e = block_end(lines, i)
        if e is None or not re.match(r"^\s*\} else \{$", lines[e]):
            continue
        f2 = block_end(lines, e)
        if f2 is None or lines[f2].strip() != "}":
            continue
        c = m.group(3)
        neg = c[2:-1] if c.startswith("!(") and c.endswith(")") else "!(%s)" % c
        head = "%s%sif (%s) {" % (m.group(1), m.group(2) or "", neg)
        yield "bracearms@%d" % i, lines[:i] + [head] + lines[e + 1:f2] + [lines[e]] + lines[i + 1:e] + [lines[f2]] + lines[f2 + 1:]


def split_top(s, op):
    """s split at the top-level occurrences of op (outside parentheses)"""
    out, d, cur, i = [], 0, "", 0
    while i < len(s):
        ch = s[i]
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        if d == 0 and s.startswith(op, i):
            out.append(cur)
            cur = ""
            i += len(op)
            continue
        cur += ch
        i += 1
    out.append(cur)
    return [x.strip() for x in out]


def op_andor(lines, rng):
    """an `&&` / `||` chain of an if / while condition reordered (adjacent terms swapped)"""
    for i, l in enumerate(lines):
        m = re.match(r"^(\s*(?:\} else )?(?:if|while) \()(.*)(\)(?: \{)?)$", l)
        if not m:
            continue
        for op in (" && ", " || "):
            terms = split_top(m.group(2), op.strip())
            if len(terms) < 2 or len(terms) > 5:
                continue
            for j in range(len(terms) - 1):
                t = terms[:j] + [terms[j + 1], terms[j]] + terms[j + 2:]
                yield "andor@%d:%d" % (i, j), lines[:i] + [m.group(1) + op.join(t) + m.group(3)] + lines[i + 1:]


def op_minmax(lines, rng):
    """if (a < b) a = b;  <->  a = a < b ? b : a;  and  max / min macros"""
    for i in range(len(lines) - 1):
        m = re.match(r"^(\s*)if \(([^()]+?) (<|>|<=|>=) ([^()]+?)\)$", lines[i])
        a = re.match(r"^\s*([\w\.\->\[\]]+) = ([^;]+);$", lines[i + 1])
        if not (m and a):
            continue
        p, x, op, y = m.groups()
        lhs, rhs = a.groups()
        if {x, y} != {lhs, rhs}:
            continue
        yield "ternary2@%d" % i, lines[:i] + ["%s%s = %s %s %s ? %s : %s;" % (p, lhs, x, op, y, rhs, lhs)] + lines[i + 2:]
        flip = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}[op]
        yield "notif@%d" % i, lines[:i] + ["%sif (!(%s %s %s))" % (p, y, {"<": ">=", ">": "<=", "<=": ">", ">=": "<"}[flip], x), lines[i + 1]] + lines[i + 2:]
        big = (op in ("<", "<=")) == (x == lhs)      # lhs takes the larger value
        yield "minmax@%d" % i, lines[:i] + ["%s%s = %s(%s, %s);" % (p, lhs, "max" if big else "min", lhs, rhs)] + lines[i + 2:]
    for i, l in enumerate(lines):
        m = re.match(r"^(\s*)([\w\.\->\[\]]+) = (max|min)\(([^,()]+), ([^()]+)\);$", l)
        if m:
            p, v, f2, a1, a2 = m.groups()
            if a1.strip() == v:
                op = "<" if f2 == "max" else ">"
                yield "unminmax@%d" % i, lines[:i] + ["%sif (%s %s %s)" % (p, v, op, a2), "%s  %s = %s;" % (p, v, a2)] + lines[i + 1:]


def op_chain(lines, rng):
    """a = b = x;  <->  b = x; a = b;  (and a = x; b = x; -> a = b = x;)"""
    for i, l in enumerate(lines):
        m = re.match(r"^(\s*)([\w\.\->\[\]]+) = ([\w\.\->\[\]]+) = ([^;]+);$", l)
        if m:
            p, a, b, x = m.groups()
            yield "unchain@%d" % i, lines[:i] + ["%s%s = %s;" % (p, b, x), "%s%s = %s;" % (p, a, b)] + lines[i + 1:]
            yield "unchain2@%d" % i, lines[:i] + ["%s%s = %s;" % (p, b, x), "%s%s = %s;" % (p, a, x)] + lines[i + 1:]
    for i in range(len(lines) - 1):
        a = re.match(r"^(\s*)([\w\.\->\[\]]+) = ([^;=]+);$", lines[i])
        b = re.match(r"^(\s*)([\w\.\->\[\]]+) = ([^;=]+);$", lines[i + 1])
        if a and b and a.group(1) == b.group(1):
            if b.group(3).strip() == a.group(2):
                yield "chain@%d" % i, lines[:i] + ["%s%s = %s = %s;" % (a.group(1), b.group(2), a.group(2), a.group(3))] + lines[i + 2:]
            elif b.group(3).strip() == a.group(3).strip() and re.match(r"^[\w\.\->\[\]]+$", a.group(3).strip()):
                yield "chain2@%d" % i, lines[:i] + ["%s%s = %s = %s;" % (a.group(1), a.group(2), b.group(2), a.group(3))] + lines[i + 2:]
                yield "chain3@%d" % i, lines[:i] + ["%s%s = %s = %s;" % (a.group(1), b.group(2), a.group(2), a.group(3))] + lines[i + 2:]


ATOM = r"(?:[A-Za-z_][\w]*(?:(?:->|\.)\w+|\[[^\[\]]*\])*|\d+(?:\.\d+)?f?|0x[0-9a-fA-F]+)"


def op_assoc(lines, rng):
    """a 3-term sum / product: the other orders and groupings of its terms"""
    import itertools
    pat = re.compile(r"(?<![\w\.>\)\]])(\(?)(%s) ([+*]) (%s)(\)?) \3 (\(?)(%s)(\)?)(?![\w\.\[(])" % (ATOM, ATOM, ATOM))
    for i, l in enumerate(lines):
        if is_decl(l):
            continue
        for m in pat.finditer(l):
            p1, a, op, b, q1, p2, c, q2 = m.groups()
            if (p1 and not q1) or (q1 and not p1) or (p2 and not q2) or (q2 and not p2) or (p1 and p2):
                continue
            before, after = l[:m.start()].rstrip(), l[m.end():].lstrip()
            if before.endswith(("-", "/", "*", "%", "<<", ">>", "&", "!", "~")) or after.startswith(("*", "/", "%", "[", ".", "->")):
                continue
            if op == "+" and (before.endswith("*") or after.startswith("*")):
                continue
            seen = set()
            for x, y, z in itertools.permutations((a, b, c)):
                for form in ("%s %s %s %s %s", "%s %s (%s %s %s)"):
                    s = form % (x, op, y, op, z)
                    if s == m.group(0) or s in seen:
                        continue
                    seen.add(s)
                    yield "assoc@%d:%d:%s" % (i, m.start(), s), lines[:i] + [l[:m.start()] + s + l[m.end():]] + lines[i + 1:]


def op_twice(lines, rng):
    """a local holding a simple read written out at its uses is op_inline; here the reverse for a read that occurs
    twice in ONE statement: `x = a->b * a->b` -> `t = a->b; x = t * t` is op_local; this one keeps a value read
    twice by repeating the read (a local used exactly twice, the assignment directly before)"""
    first, start = body_start(lines)
    for i in range(start, len(lines) - 1):
        m = re.match(r"^\s+([A-Za-z_]\w*) = ([\w\.\->\[\]]+);$", lines[i])
        if not m:
            continue
        v, e = m.groups()
        pat = re.compile(r"(?<![\w\.>])%s\b" % re.escape(v))
        rest = [k for k in range(i + 1, len(lines)) if pat.search(lines[k])]
        if len(rest) == 1 and len(pat.findall(lines[rest[0]])) >= 1:
            k = rest[0]
            new = list(lines)
            new[k] = pat.sub(lambda _: e, new[k])
            yield "readtwice:%s@%d" % (v, i), new


def op_stepjoin(lines, rng):
    """a counter step `v++;` / `v += k;` or a plain assignment after an if / else written in both arms (a second
    definition in a cross-jumped arm lifts the priority, round 46 ai_CreditListWindow): the braceless form of op_arms
    (`if (c) A; else B; v++;`)"""
    for i in range(len(lines) - 4):
        m = re.match(r"^(\s+)if \((.*)\)$", lines[i])
        if not (m and simple(lines[i + 1]) and lines[i + 2].strip() == "else" and simple(lines[i + 3])):
            continue
        s = lines[i + 4]
        if simple(s) and indent(s) == len(m.group(1)) and re.match(r"^\s*([\w\.\->\[\]]+)(\+\+|--| [+-]= \w+| = [^;=]+);$", s):
            p = m.group(1)
            yield "stepboth@%d" % i, lines[:i] + ["%sif (%s) {" % (p, m.group(2)), lines[i + 1], "%s  %s" % (p, s.strip()),
                                                  "%s} else {" % p, lines[i + 3], "%s  %s" % (p, s.strip()), "%s}" % p] + lines[i + 5:]


def op_shiftmul(lines, rng):
    """a power-of-two multiplication spelled as a shift and back (`x *= 2` <-> `x <<= 1`, `a * 4` <-> `a << 2`):
    one code, another C1 tuple, which can break a priority tie (round 46, TL d2_MakeSurface: `th <<= 1`)"""
    pw = {"2": "1", "4": "2", "8": "3", "16": "4", "32": "5", "64": "6", "128": "7", "256": "8"}
    lg = {v: k for k, v in pw.items()}
    first, start = body_start(lines)
    for i in range(start, len(lines)):
        l = lines[i]
        if is_decl(l):
            continue
        for m in re.finditer(r"(\*=|<<=) (\d+);", l):
            op, k = m.groups()
            s = ("<<= %s;" % pw[k]) if op == "*=" and k in pw else ("*= %s;" % lg[k]) if op == "<<=" and k in lg else None
            if s:
                yield "shiftmul@%d:%d" % (i, m.start()), lines[:i] + [l[:m.start()] + s + l[m.end():]] + lines[i + 1:]
        for m in re.finditer(r"(?<![\w\)\]]) ?(%s) (\*|<<) (\d+)\b(?!\s*[\*/\[\.(]|->)" % ATOM, l):
            a, op, k = m.group(1), m.group(2), m.group(3)
            before = l[:m.start()].rstrip()
            if before.endswith(("*", "/", "%", "<<", ">>", "-", "!", "~", "&")):
                continue
            s = ("%s << %s" % (a, pw[k])) if op == "*" and k in pw else ("%s * %s" % (a, lg[k])) if op == "<<" and k in lg else None
            if s:
                st = m.start(1)
                yield "shiftmul@%d:%d" % (i, st), lines[:i] + [l[:st] + "(" + s + ")" + l[m.end():]] + lines[i + 1:]


def op_idshift(lines, rng):
    """LAST RESORT (--last-resort): an `if (0) { .. }` block of k copies of the function's own simple statements
    at its top (moves the optimizer's ids; OURS-IDSHIFT when applied)"""
    first, start = body_start(lines)
    pool = [l.strip() for l in lines[start:] if simple(l) and not is_decl(l) and "return" not in l]
    if not pool:
        return
    ind = " " * (indent(lines[start]) if start < len(lines) else 2)
    for k in range(1, 41):
        body = [ind + "  " + pool[j % len(pool)] for j in range(k)]
        yield "idshift:%d" % k, lines[:start] + [ind + "if (0) {"] + body + [ind + "}"] + lines[start:]



OPS = {"swap": op_swap, "move": op_move, "local": op_local, "inline": op_inline, "inexpr": op_assign_in_expr,
       "arms": op_arms, "ifelse": op_ifelse, "commute": op_commute, "compound": op_compound, "paren": op_paren,
       "init": op_init, "declin": op_declin, "declout": op_declout, "declorder": op_declorder,
       "unsigned": op_unsigned, "loops": op_loops, "ptr": op_ptr, "bracearms": op_bracearms, "andor": op_andor,
       "minmax": op_minmax, "chain": op_chain, "assoc": op_assoc, "readtwice": op_twice, "stepjoin": op_stepjoin,
       "shiftmul": op_shiftmul}
LAST = {"idshift": op_idshift}


def mutants(lines, ops, rng, width):
    """up to `width` mutants of one text, the operators taking turns so that a prolific one does not crowd out
    the others"""
    pools = []
    for n in ops:
        try:
            pool = list((OPS.get(n) or LAST[n])(lines, rng))
        except Exception:                                  # a line model that does not fit this text
            pool = []
        rng.shuffle(pool)
        if pool:
            pools.append(pool)
    out = []
    while pools and len(out) < width:
        for p in list(pools):
            out.append(p.pop())
            if not p:
                pools.remove(p)
            if len(out) >= width:
                break
    return out


def key(b):
    s = b["score"]
    return (s[0], s[1], s[2], len(b["path"]))


def declset(f, lines):
    """--declset: the declaration counts N (1..63 dummy externs in front) under which the text is byte. Only a
    report: the declaration set is fitted at the end with the final headers (tools/tl/declscan.py)"""
    text = "\n".join(lines)
    vs = [("n%d" % n, "".join("extern int climb_declset_%d;\n" % k for k in range(n)) + text) for n in range(0, 64)]
    res = measure(f, vs)
    byte = [n for n in range(64) if res.get("n%d" % n, (1, 1, 1)) == (0, 0, 0)]
    best = min(res.items(), key=lambda kv: kv[1]) if res else None
    print("declset %s: byte at N = %s; best %s" % (f.name, ",".join(map(str, byte)) or "none", best))
    return byte


def main():
    global TARGET, OUT, UNIT_TEXT
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name")
    ap.add_argument("--target", default=target.default(), choices=target.names())
    ap.add_argument("--rounds", type=int, default=6)
    ap.add_argument("--beam", type=int, default=6, help="texts kept per round")
    ap.add_argument("--width", type=int, default=150, help="mutants per kept text and round (round 1: all)")
    ap.add_argument("--ops", default=",".join(OPS))
    ap.add_argument("--skip", default="", help="operators left out")
    ap.add_argument("--last-resort", action="store_true", help="also the if (0) id-shift block (k = 1..40)")
    ap.add_argument("--declset", action="store_true", help="only report the dummy-extern counts that give byte")
    ap.add_argument("--base", help="the start text: a file holding the whole definition")
    ap.add_argument("--nth", type=int, default=1, help="the nth definition of NAME in its file")
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--unsafe", action="store_true", help="move and swap without the meaning check")
    ap.add_argument("--out", default=os.environ.get("CLIMB_OUT") or os.path.join(ROOT, "build", "climb"))
    ap.add_argument("--apply", action="store_true", help="write a byte result into the source")
    ap.add_argument("--c1ids-rel", help="score by tools/c1ids's residue relations first (e.g. `670=1,67c>6fe`, ids "
                    "of the tree's walk, from `c1ids.py need --pairs`): a mutant's score is (relations broken, size "
                    "off + frame off, differing); only mutants that break none are measured against the image")
    ap.add_argument("--fallback", action="store_true", help="judge by the fallback compile even where dcp try works "
                    "(it uses no dcp try directories: a second climb can run beside one on dcp try)")
    a = ap.parse_args()
    global UNSAFE
    UNSAFE = a.unsafe
    TARGET = a.target
    OUT = os.path.join(a.out, TARGET)
    os.makedirs(OUT, exist_ok=True)
    rng = random.Random(a.seed)
    f = load(a.name, a.nth)
    f.fallback = f.fallback or a.fallback
    global measure
    if a.c1ids_rel:                                   # the residue relations as the first score (tools/c1ids)
        sys.path.insert(0, os.path.join(os.path.dirname(HERE), "c1ids"))
        import c1ids                                  # noqa: E402
        c1ids.JOBS = max(2, (os.cpu_count() or 4) - 2)
        scorer = c1ids.RelScorer(c1ids.Func(a.name, a.target, a.nth), a.c1ids_rel)
        real = measure

        def measure(f, variants):
            ms = dict(c1ids.run_many(variants, lambda v: (v[0], scorer.misses(v[1]))))
            ok = [v for v in variants if ms.get(v[0]) == 0]
            res = real(f, ok) if ok else {}
            out = {}
            for l, _ in variants:
                if ms.get(l) is None:
                    continue
                if l in res:
                    g, fr, d = res[l]
                    out[l] = (0, g + fr, d)
                else:
                    out[l] = (ms[l], 0, 1 << 20)
            return out
    UNIT_TEXT = f.text
    start = f.lines
    if a.base:
        start = open(a.base, encoding="latin-1").read().replace("\r\n", "\n").strip("\n").split("\n")
    if a.declset:
        declset(f, start)
        return
    skip = set(a.skip.split(","))
    ops = [o for o in a.ops.split(",") if o in OPS and o not in skip]
    base = measure(f, [("b0", "\n".join(start))])
    if "b0" not in base:
        raise SystemExit("the start text does not compile (%s)" % ("fallback" if f.fallback else "dcp try"))
    s0 = base["b0"]
    if a.last_resort and s0[2] <= 30 and not s0[0]:
        ops.append("idshift")
    print("%s %s: %s, start grow %d frame %s differing %d, ops %s" % (TARGET, a.name, "fallback compile" if f.fallback else "dcp try",
          s0[0], "ok" if not s0[1] else "OFF", s0[2], ",".join(ops)))
    sys.stdout.flush()
    beam = [dict(lines=start, path=[], score=list(s0))]
    seen = {hashlib.md5("\n".join(start).encode("latin-1")).hexdigest()}
    best = beam[0]
    gains = {}
    for rnd in range(1, a.rounds + 1):
        if best["score"] == [0, 0, 0]:
            break
        cand = []
        for bi, b in enumerate(beam):
            for label, lines in mutants(b["lines"], ops, rng, a.width if rnd > 1 else 100000):
                h = hashlib.md5("\n".join(lines).encode("latin-1", "replace")).hexdigest()
                if h in seen:
                    continue
                seen.add(h)
                cand.append(("r%db%dm%d" % (rnd, bi, len(cand)), lines, b["path"] + [label]))
        if not cand:
            print("round %d: no new mutants" % rnd)
            break
        res = measure(f, [(l, "\n".join(t)) for l, t, _ in cand])
        scored = [dict(lines=t, path=p, score=list(res[l])) for l, t, p in cand if l in res]
        parent = {tuple(b["path"]): b["score"] for b in beam}
        for b in scored:                                  # which operator class gained over its parent
            op = re.split(r"[:@]", b["path"][-1])[0]
            ps = parent.get(tuple(b["path"][:-1]))
            if ps is not None and b["score"] < ps:
                gains[op] = gains.get(op, 0) + 1
        pool = sorted(beam + scored, key=key)
        new, codes = [], {}
        for b in pool:                                    # at most two texts per score, the best first
            k = tuple(b["score"])
            if codes.get(k, 0) >= 2:
                continue
            codes[k] = codes.get(k, 0) + 1
            new.append(b)
        keep = new[:max(1, a.beam - 2)]
        rest = new[len(keep):len(keep) + 30]
        rng.shuffle(rest)
        beam = keep + rest[:a.beam - len(keep)]
        best = beam[0]
        print("round %d: %d mutants, %d compiled; best grow %d frame %s differing %d via %s" % (
            rnd, len(cand), len(scored), best["score"][0], "ok" if not best["score"][1] else "OFF", best["score"][2],
            " > ".join(best["path"][-4:]) or "(start)"))
        sys.stdout.flush()
        with open(os.path.join(OUT, a.name + ".best.c"), "w", encoding="latin-1", newline="\n") as fh:
            fh.write("\n".join(best["lines"]) + "\n")
        json.dump(dict(beam=beam), open(os.path.join(OUT, a.name + ".json"), "w"))
    s = best["score"]
    print("\nbest: grow %d frame %s differing %d%s, path: %s" % (s[0], "ok" if not s[1] else "OFF", s[2],
          "  BYTE" if s == [0, 0, 0] else "", " > ".join(best["path"]) or "(start)"))
    print("gains by operator: %s" % (", ".join("%s %d" % kv for kv in sorted(gains.items(), key=lambda kv: -kv[1])) or "none"))
    diff = list(difflib.unified_diff(f.lines, best["lines"], "tree", "best", lineterm="", n=1))
    dpath = os.path.join(OUT, a.name + ".diff")
    open(dpath, "w", encoding="latin-1", newline="\n").write("\n".join(diff) + "\n")
    print("\n".join(diff) if len(diff) <= 60 else "diff: %d lines in %s" % (len(diff), dpath))
    print("text: %s" % os.path.join(OUT, a.name + ".best.c"))
    if a.apply and s == [0, 0, 0] and best["path"]:
        text = open(f.path, encoding="latin-1", newline="").read()
        sp = definition_span(text, a.name, a.nth)
        open(f.path, "w", encoding="latin-1", newline="").write(text[:sp[0]] + "\n".join(best["lines"]) + text[sp[1]:])
        print("applied to %s" % f.path)


if __name__ == "__main__":
    main()
