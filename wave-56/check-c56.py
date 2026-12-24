import sys, itertools
# usage: python3 -I score.py COVER v k t ; prints block count if exact cover, else 10**9
path, v, k, t = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
blocks = []
rows = [list(map(int, l.split())) for l in open(path) if l.strip()]
base = 1 if rows and min(min(r) for r in rows) == 1 else 0  # files are 1-based here
for r in rows:
    b = frozenset(x - base for x in r)
    if len(b) != k or any(x < 0 or x >= v for x in b):
        print(10**9); sys.exit(0)
    blocks.append(b)
if len(set(blocks)) != len(blocks):
    print(10**9); sys.exit(0)
need = set()
for c in itertools.combinations(range(v), t):
    need.add(c)
got = set()
for b in blocks:
    for c in itertools.combinations(sorted(b), t):
        got.add(c)
print(len(blocks) if got >= need else 10**9)
