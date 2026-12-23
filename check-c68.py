import sys, itertools
v, k, t = 68, 13, 4
path = sys.argv[1]
blocks = []
bad = 0
for ln, line in enumerate(open(path), 1):
    s = line.split()
    if not s: continue
    b = sorted(set(int(x) for x in s))
    if len(b) != k or b[0] < 1 or b[-1] > v:
        bad += 1; continue
    blocks.append(tuple(b))
covered = set()
for b in blocks:
    covered.update(itertools.combinations(b, t))
total = 0
from math import comb
missing = 0
for q in itertools.combinations(range(1, v+1), t):
    total += 1
    if q not in covered: missing += 1
print(path.split('/')[-1], 'blocks', len(blocks), 'bad_lines', bad, 'quads', total, 'missing', missing, 'distinct_blocks', len(set(blocks)))
