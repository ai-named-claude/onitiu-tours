"""lists.py PAGE.txt : checks the number lists on the page 'Figured Tours, Part 3' of George Jelliss."""
import re, sys
from math import isqrt
S = open(sys.argv[1]).read()
def crossings(n, turn):
    """numbers k*k (k up to n) that are also a square turned: k*k = j*j + i*N/turn (mod N), i = 1 .. turn-1; as cells of the board"""
    N = n*n; f = lambda t: (t-1) % N+1; sq = [k*k for k in range(1, n+1)]; seq = [{f(s+i*N//turn) for s in sq} for i in range(turn)]
    return sorted({t for i in range(turn) for j in range(i) for t in seq[i] & seq[j]})
if __name__ == '__main__':
    seen = 0
    print('-- differences of squares that are half the board')
    for m in re.finditer(r'^(\d+): (\d+)/2 = 2×(\d+) = (\d+) = (.*?)\((\d+) \S+\)', S, re.M):
        n, a, b, h = map(int, m.groups()[:4]); pairs = [tuple(map(int, p)) for p in re.findall(r'(\d+) ?- ?(\d+)', m[5])]; seen += 1
        true = [(x*x, x*x-h) for x in range(1, n+1) if x*x > h and isqrt(x*x-h)**2 == x*x-h]
        assert len(crossings(n, 2)) == 2*len(true)
        if a != n*n or 2*b != h or 2*h != a or pairs != true or int(m[6]) != 2*len(true): print(f'side {n}: page {pairs} ({m[6]}), right {true} ({2*len(true)})')
    print(seen, 'lines read'); assert seen == len(range(4, 101, 4))
    print('-- summary, half turn'); 
    for k in (2, 4, 6, 8, 10, 12): print(k, [n for n in range(8, 101, 2) if len(crossings(n, 2)) == k])
    print('-- quarter turn'); 
    for k in range(4, 41, 4): print(k, [n for n in range(10, 101, 4) if len(crossings(n, 4)) == k])
    for n in (10, 14, 18, 22, 26, 30, 34, 38, 42, 46, 50): print(n, crossings(n, 4))
    print('-- the rows of numbers')
    parts = re.split(r'(?=Board of side \d+\.)', S)
    for p in parts:
        m = re.match(r'Board of side (\d+)\.', p)
        if not m: continue
        n = int(m[1]); N = n*n; f = lambda t: (t-1) % N+1; sq = [k*k for k in range(1, n+1)]; p = p.split('Larger Boards')[0]; nums = []
        for l in p.splitlines():
            g = re.sub(r'(squares|rotated \d+)\s*$', '', l).split()
            if g and all(t.isdigit() for t in g) and len(g) > 5: nums += map(int, g)
        if not nums: continue
        rows = lambda step: [t for i in range(4) for t in (f(s+i*step) for s in sq)][:len(nums)]
        bad = min(([(a, b) for a, b in zip(nums, rows(step)) if a != b] for step in (N//2, N//4)), key=len); print(n, len(nums), 'numbers,', 'all right' if not bad else f'page, right: {bad[:12]}', '' if len(nums) % n == 0 else 'NOT A MULTIPLE')
