"""onitiu.py N TURN [all] [seconds N] : closed knight's tours on N by N, numbered 1 to N*N, in which the square numbers 1, 4, 9, ... form a closed circuit of knight moves (in order) and the whole tour is symmetric:
TURN 2: the number t + N*N/2 stands where t goes by a half turn;  TURN 4: t + N*N/4 stands where t goes by a quarter turn.   (George Jelliss calls this the Onitiu problem, rotary and birotary.)
One question to a solver for logical formulas (CaDiCaL or Kissat); `all` finds every solution, turned and mirrored boards counted once.  Every tour is checked by rules of its own.
`circuits` finds one tour for every possible circuit of the square numbers;  `one I` puts number 1 on the I-th of the cells that differ under turning and mirroring (to share out the work).
With `shape turn`, `shape side`, `shape corner`, `shape skew`, `shape quarter` (or several: turn+side) the circuit of the square numbers must have a symmetry of its own as well: a half turn round some point, a mirror line along the board, slanting (45 degrees) or skew (along a knight's direction or between two), a quarter turn (square k*k goes to that of S-k)."""
import itertools, subprocess, sys, os, tempfile
def rot(n, c, q):
    y, x = divmod(c, n)
    for _ in range(q % 4): y, x = x, n-1-y
    return y*n+x
def near(n):
    L = []
    for c in range(n*n):
        y, x = divmod(c, n); L.append([(y+a)*n+x+b for a, b in ((1, 2), (1, -2), (-1, 2), (-1, -2), (2, 1), (2, -1), (-2, 1), (-2, -1)) if 0 <= y+a < n and 0 <= x+b < n])
    return L
def skew(n):
    """all closed circuits of n knight's moves (as lists of (y, x) from (0, 0)) with a mirror line that is skew to the board.  Such a mirror takes knight's moves to knight's moves only if all of them are along one
    pair of crossed directions, (1,2) and (2,-1) or (2,1) and (1,-2): then the circuit is a closed walk on a tilted square lattice, and the line is a mirror line of that lattice."""
    F = [lambda u, v: (u, -v), lambda u, v: (-u, v), lambda u, v: (v, u), lambda u, v: (-v, -u)]; out = []
    def home(E): a = min(u for e in E for u, v in e); b = min(v for e in E for u, v in e); return sorted(sorted((u-a, v-b) for u, v in e) for e in E)
    def walk(P):
        left = n-len(P)+1
        for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            q = (P[-1][0]+a, P[-1][1]+b)
            if left == 1:
                if q == (0, 0):
                    E = [(P[i-1], P[i]) for i in range(n)]
                    if any(home([[f(*p) for p in e] for e in E]) == home(E) for f in F):
                        for (y1, x1), (y2, x2) in (((1, 2), (2, -1)), ((2, 1), (1, -2))): out.append([(u*y1+w*y2, u*x1+w*x2) for u, w in P])
            elif q not in P and abs(q[0])+abs(q[1]) <= left-1: walk(P+[q])
    walk([(0, 0)]); return out
def clauses(n, turn, shape=None, one_on=None):
    N = n*n; Q = N//turn; step = 4//turn; K = near(n); v = lambda a, c: a*N+c+1; cl = []; top = [Q*N]
    where = lambda t, c: v((t-1) % Q, rot(n, c, -step*((t-1)//Q)))              # "number t stands on c", as a variable for one of the first Q numbers
    def new(): top[0] += 1; return top[0]
    def one(xs):                                                                 # at most one, with helpers
        if len(xs) <= 5: cl.extend([-a, -b] for a, b in itertools.combinations(xs, 2))
        else: t = new(); one(xs[:4]+[t]); one([-t]+xs[4:])
    for a in range(Q): xs = [v(a, c) for c in range(N)]; cl.append(xs); one(xs)
    for c in range(N):
        o = {rot(n, c, step*i) for i in range(turn)}; assert len(o) == turn
        if c == min(o): xs = [v(a, d) for a in range(Q) for d in sorted(o)]; cl.append(xs); one(xs)
    def move(s, t):                                                              # numbers s and t a knight's move apart
        for c in range(N): cl.append([-where(s, c)]+[where(t, d) for d in K[c]]); cl.append([-where(t, c)]+[where(s, d) for d in K[c]])
    for t in range(1, Q+1): move(t, t+1)
    for k in range(1, n): move(k*k, (k+1)**2)
    # turned and mirrored boards once: number 1 in one part of the board
    ok = set()
    for c in range(N):
        y, x = divmod(c, n); img = {rot(n, c, q) for q in range(4)}|({rot(n, x*n+y, q) for q in range(4)} if turn == 2 else set())
        if c == min(img): ok.add(c)
    cl.append([v(0, c) for c in (sorted(ok) if one_on is None else [sorted(ok)[one_on]])])
    for shape in shape.split('+') if shape else ():
        sq = lambda k: ((k-1) % n+1)**2; sel = []; A = [(y, x) for y in range(n) for x in range(n)]
        # a symmetry takes the circuit onto itself either half the circuit on (k to k + n/2) or backwards (k to S - k)
        ways = [lambda k: k+n//2]+[lambda k, S=S: S-k for S in range(1, n+1)]
        if shape == 'turn': maps = [(w, lambda y, x, a=a, b=b: (a-y, b-x)) for w in ways for a in range(1, 2*n-2) for b in range(1, 2*n-2)]
        elif shape == 'side': maps = [(w, f) for w in ways for a in range(1, 2*n-2) for f in (lambda y, x, a=a: (a-y, x), lambda y, x, a=a: (y, a-x))]
        elif shape == 'corner': maps = [(w, f) for w in ways for a in range(-n+2, n-1) for f in (lambda y, x, a=a: (x+a, y-a), lambda y, x, a=a: (n-1-x+a, n-1-y+a))]
        elif shape == 'skew': maps = []
        else: assert shape == 'quarter' and n % 4 == 0; maps = [(lambda k, w=w: k+w*n//4, lambda y, x, a=a, b=b: ((a-b)//2+x, (a+b)//2-y)) for w in (1, 3) for a in range(1, 2*n-2) for b in range(1, 2*n-2) if a % 2 == b % 2]
        if shape == 'skew':
            for P in skew(n):
                for y0 in range(n):
                    for x0 in range(n):
                        if all(0 <= y0+y < n and 0 <= x0+x < n for y, x in P): z = new(); sel.append(z); cl.extend([-z, where(sq(k+1), (y0+y)*n+x0+x)] for k, (y, x) in enumerate(P))
        else:
          for kk, f in maps:
            pairs = [(k, (kk(k)-1) % n+1) for k in range(1, n+1)]; z = new(); sel.append(z)
            for k, l in pairs:
                for y, x in A:
                    b, a = f(y, x); w = where(sq(k), y*n+x); cl.append([-z, -w]+([where(sq(l), b*n+a)] if 0 <= b < n and 0 <= a < n else []))
        cl.append(sel)
    return cl, top[0], v
def check(n, turn, T):
    """T[c] = number on cell c"""
    N = n*n; pos = {t: divmod(c, n) for c, t in enumerate(T)}; assert sorted(pos) == list(range(1, N+1)); jump = lambda s, t: sorted((abs(pos[s][0]-pos[t][0]), abs(pos[s][1]-pos[t][1]))) == [1, 2]
    assert all(jump(t, t % N+1) for t in pos) and all(jump(k*k, (k+1)**2) for k in range(1, n)) and jump(N, 1)
    for t, (y, x) in pos.items():
        u = (t+N//turn-1) % N+1; assert pos[u] == ((n-1-y, n-1-x) if turn == 2 else (x, n-1-y))
def solve(cl, nv, solver, seed=0, sec=0):
    with tempfile.NamedTemporaryFile('w', suffix='.cnf', delete=False) as f: f.write(f'p cnf {nv} {len(cl)}\n'+''.join(' '.join(map(str, c+[0]))+'\n' for c in cl))
    cmd = [solver, '-q', f'--seed={seed}', f.name]+(([f'--time={sec}'] if solver == 'kissat' else ['-t', str(sec)]) if sec else []); r = subprocess.run(cmd, capture_output=True, text=True); os.unlink(f.name)
    if r.returncode == 20: return False
    if r.returncode != 10: return None
    return {int(t) for l in r.stdout.splitlines() if l[:1] == 'v' for t in l.split()[1:] if t[0] != '-'}
def table(n, turn, S, v):
    N = n*n; Q = N//turn; T = [0]*N
    for a in range(Q):
        for c in range(N):
            if v(a, c) in S:
                for i in range(turn): T[rot(n, c, 4//turn*i)] = a+1+i*Q
    return T
if __name__ == '__main__':
    n, turn = int(sys.argv[1]), int(sys.argv[2]); every = 'all' in sys.argv; seed = int(sys.argv[sys.argv.index('seed')+1]) if 'seed' in sys.argv else 0; sec = int(sys.argv[sys.argv.index('seconds')+1]) if 'seconds' in sys.argv else 0; solver = 'kissat' if 'kissat' in sys.argv else 'cadical'
    assert n % 2 == 0 and (turn == 2 or n % 4 == 2); shape = sys.argv[sys.argv.index('shape')+1] if 'shape' in sys.argv else None; one_on = int(sys.argv[sys.argv.index('one')+1]) if 'one' in sys.argv else None; circuits = 'circuits' in sys.argv; cl, nv, v = clauses(n, turn, shape, one_on); found = 0
    from sym import least, circuit
    seen = set()                                                                 # number 1 on a diagonal: the mirrored board passes as well, so the doubles are left out here
    while True:
        S = solve(cl, nv, solver, seed, sec)
        if not S: print(f'{n} by {n}, turn {turn}:', 'no answer in time' if S is None else 'impossible' if not found else f'no more; {found} in all', flush=True); break
        T = table(n, turn, S, v); check(n, turn, T); w = len(str(n*n)); key = circuit(n, T) if circuits else least(n, T); new = key not in seen; seen.add(key); found += new
        if new: print(f'{n} by {n}, turn {turn}: tour {found}'); print('\n'.join(' '.join(f'{t:{w}}' for t in T[y*n:y*n+n]) for y in range(n)), flush=True)
        if not every and not circuits: break
        at = {t: c for c, t in enumerate(T)}; Q = n*n//turn; marks = {(k*k-1) % Q for k in range(1, n+1)} if circuits else range(Q)
        cl.append([-v(a, at[a+1]) for a in marks])
