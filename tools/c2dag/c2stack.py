"""c2stack.py RAW HEAD [K...]: the candidate-record free stack at a split, and what each drop count would give.

RAW is a raw allocator trace with record events (C2TRACE_IDS=1, `c2trace.py --raw` or the trace file itself),
HEAD the candidate whose assignment starts the split as the trace names it in `T ASSIGN` (e.g. temp#74e).
Replays CNEW / CFREE up to that split, prints the stack (top first) and the split's members in creation order,
then for every K the record each member would take if K records were dropped first, and the members in
ascending new id (the order of the split's reload lists). Compare the K that `C2POPAT=N:K` makes byte with
those it does not: the relations that separate them are what the original's history must give
(notes/vc6-matching.md, "Two reloads of callee-saved values").
"""
import re
import sys


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    raw = open(sys.argv[1], encoding='latin-1').read().split('\n')
    head = 'T ASSIGN ' + sys.argv[2]
    stack, start = [], None
    for n, line in enumerate(raw):
        if start is None and line.startswith(head) and not line[len(head):len(head) + 1].isalnum():
            start = n
        m = re.match(r'T CNEW (\w+) (\S+?)@', line)
        if m:
            if start is not None:
                break
            rec = int(m.group(1), 16)
            if stack and stack[-1] == rec:
                stack.pop()
            elif rec in stack:
                print('line %d: record %x taken from inside the stack' % (n + 1, rec))
                stack.remove(rec)
            continue
        m = re.match(r'T CFREE (\w+)', line)
        if m:
            stack.append(int(m.group(1), 16))
    if start is None:
        sys.exit('no `%s` in the trace' % head)
    top = stack[::-1]
    print('stack at the split, top first:', ' '.join('%x' % x for x in top))
    members = []
    for line in raw[start:]:
        m = re.match(r'T CNEW (\w+) (\S+?)@(\w+)', line)
        if m:
            members.append('%s@%s' % (m.group(2), m.group(3)))
        elif line.startswith('T CFREE') and members:
            break
    print('members in creation order:', ' '.join(members))
    for k in [int(x) for x in sys.argv[3:]]:
        ids = top[k:k + len(members)]
        print('drop %d: %s' % (k, '  '.join('%s=%x' % (a, b) for a, b in zip(members, ids))))
        print('    ascending: %s' % ' '.join(b for a, b in sorted(zip(ids, members))))


if __name__ == '__main__':
    main()
