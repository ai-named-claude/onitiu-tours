"""sym.py FILE...: for each tour, has the circuit of the square numbers a symmetry of its own?  Read off the board, apart from the formulas in onitiu.py."""
import sys
from test_tour import tours
from onitiu import check
def kinds(n, T):
    pos = {t: divmod(c, n) for c, t in enumerate(T)}; P = [pos[k*k] for k in range(1, n+1)]; E = {frozenset((P[i], P[(i+1) % n])) for i in range(n)}; ys = [y for y, x in P]; xs = [x for y, x in P]; out = []
    A, B = min(ys)+max(ys), min(xs)+max(xs)
    maps = {'half turn': lambda y, x: (A-y, B-x), 'mirror up-down': lambda y, x: (A-y, x), 'mirror left-right': lambda y, x: (y, B-x)}
    d, e = [x-y for y, x in P], [x+y for y, x in P]; F, G = min(d)+max(d), min(e)+max(e)
    if F % 2 == 0: maps['mirror \\'] = lambda y, x: (x-F//2, y+F//2)
    if G % 2 == 0: maps['mirror /'] = lambda y, x: (G//2-x, G//2-y)
    if A % 2 == B % 2: maps['quarter turn'] = lambda y, x: ((A-B)//2+x, (A+B)//2-y)
    M = [(b[0]-a[0], b[1]-a[1]) for a, b in zip(P, P[1:]+P[:1])]                                            # skew mirror lines: only if all moves are along two crossed directions, see onitiu.skew
    for (y1, x1), (y2, x2) in (((1, 2), (2, -1)), ((2, 1), (1, -2))):
        if all(m in ((y1, x1), (-y1, -x1), (y2, x2), (-y2, -x2)) for m in M):
            U = [((y*y1+x*x1), (y*y2+x*x2)) for y, x in P]; W = [frozenset((U[i], U[(i+1) % n])) for i in range(n)]
            home = lambda G: (lambda a, b: {frozenset((u-a, v-b) for u, v in e) for e in G})(min(u for e in G for u, v in e), min(v for e in G for u, v in e))
            for f in (lambda u, v: (u, -v), lambda u, v: (v, u), lambda u, v: (-v, -u), lambda u, v: (-u, v)):
                if home([frozenset(f(*p) for p in e) for e in W]) == home(W): maps['skew mirror'] = lambda y, x: (y, x)
    return [k for k, f in maps.items() if {frozenset(f(*p) for p in q) for q in E} == E]
def turned(n, T): return tuple(T[(n-1-x)*n+y] for y in range(n) for x in range(n))
def mirrored(n, T): return tuple(T[y*n+n-1-x] for y in range(n) for x in range(n))
def least(n, T):
    L = []; T = tuple(T)
    for _ in range(4): T = turned(n, T); L += [T, mirrored(n, T)]
    return min(L)
def circuit(n, T):
    """the cells of 1, 4, 9, ... in the least of the eight ways to turn and mirror the board: the same for all tours with the same circuit"""
    L = []; T = tuple(T)
    for _ in range(4):
        T = turned(n, T)
        for A in (T, mirrored(n, T)): q = {t: c for c, t in enumerate(A)}; L.append(tuple(q[k*k] for k in range(1, n+1)))
    return min(L)
if __name__ == '__main__':
    from collections import Counter
    for f in sys.argv[1:]:
        C = Counter(); S = set(); circ = set(); k = 0
        for n, turn, T in tours(f): check(n, turn, T); k += 1; C[tuple(kinds(n, T))] += 1; S.add(least(n, T)); circ.add(circuit(n, T))
        print(f, k, 'tours,', len(S), 'different up to turning and mirroring, with', len(circ), 'circuits of squares:', dict(C))
