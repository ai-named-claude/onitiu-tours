"""dawson.py [8] : all symmetrical closed circuits of so many knight's moves through different cells, as figures (moved, turned and mirrored ones count once).
T. R. Dawson counted 106 of eight moves by hand (Fairy Chess Review, June 1948, as told on the page of George Jelliss).  Made twice: by walking all closed circuits and looking for symmetries of the figure,
and from the two ways a symmetry can take a circuit onto itself (half the circuit on, or backwards), as in onitiu.py."""
import sys
from collections import Counter
n = int(sys.argv[1]) if len(sys.argv) > 1 else 8
MOVES = [(a, b) for a in (-2, -1, 1, 2) for b in (-2, -1, 1, 2) if abs(a) != abs(b)]
EIGHT = [lambda y, x: (y, x), lambda y, x: (y, -x), lambda y, x: (-y, x), lambda y, x: (-y, -x), lambda y, x: (x, y), lambda y, x: (x, -y), lambda y, x: (-x, y), lambda y, x: (-x, -y)]; NAME = ['', 'mirror', 'mirror', 'half turn', 'slanting mirror', 'quarter turn', 'quarter turn', 'slanting mirror']
def home(E): a = min(y for e in E for y, x in e); b = min(x for e in E for y, x in e); return tuple(sorted(tuple(sorted((y-a, x-b) for y, x in e)) for e in E))
def figure(P): return [(P[i-1], P[i]) for i in range(len(P))]
def images(P): return [home([[f(*p) for p in e] for e in figure(P)]) for f in EIGHT]
def symmetries(P): I = images(P); return frozenset(NAME[i] for i in range(1, 8) if I[i] == I[0])
found = {}
def keep(P):
    s = symmetries(P)
    if s: found[min(images(P))] = s
def walk(P):
    y, x = P[-1]; left = n-len(P)+1                                          # moves still to make, the last one home to (0, 0)
    for a, b in MOVES:
        q = (y+a, x+b)
        if left == 1:
            if q == (0, 0): keep(P)
        elif q not in P and max(abs(q[0]), abs(q[1])) <= 2*(left-1) and abs(q[0])+abs(q[1]) <= 3*(left-1): walk(P+[q])
walk([(0, 0), (1, 2)]); first = dict(found); found = {}
# second way: moves m1 ... mn; an isometry f takes move i to move i + n/2 (same sense) or to move S - i (opposite sense)
import itertools
def from_moves(M):
    P = [(0, 0)]
    for a, b in M[:-1]: P.append((P[-1][0]+a, P[-1][1]+b))
    if (P[-1][0]+M[-1][0], P[-1][1]+M[-1][1]) == (0, 0) and len(set(P)) == n: keep(P)
for f in EIGHT[1:]:
    if NAME[EIGHT.index(f)] == 'quarter turn': continue                        # these have a half turn as well
    for M in itertools.product(MOVES, repeat=n//2): from_moves(list(M)+[f(*m) for m in M])
    minus = lambda m: (-m[0], -m[1]); fixed = [m for m in MOVES if minus(f(*m)) == m]
    for M in itertools.product(MOVES, repeat=n//2): from_moves(list(M)+[minus(f(*m)) for m in reversed(M)])
    if fixed:                                                                  # two moves go onto themselves
        for M in itertools.product(MOVES, repeat=n//2-1):
            for a in fixed:
                for b in fixed: from_moves([a]+list(M)+[b]+[minus(f(*m)) for m in reversed(M)])
print(n, 'moves:', len(first), 'figures by walking,', len(found), 'from the two ways, the same:', first == found); print(Counter(tuple(sorted(s)) for s in first.values()))
sizes = Counter(); 
for E in first: h = max(y for e in E for y, x in e)+1; w = max(x for e in E for y, x in e)+1; sizes[max(h, w)] += 1
from onitiu import skew
extra = {min(images(P)) for P in skew(n)}-set(first); print('with a mirror line skew to the board and no other symmetry:', len(extra), '- together', len(first)+len(extra))
print('longer side of the frame:', dict(sorted(sizes.items())))
