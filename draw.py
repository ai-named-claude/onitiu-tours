"""draw.py FILE OUT.svg : draws the first tour in the file. Left the numbers, the circuit of the square numbers in red and its turned copies in other colours; right the tour."""
import sys
from test_tour import tours
from onitiu import check
COL = {2: ['#c62828', '#1f5fbf'], 4: ['#c62828', '#1f5fbf', '#2e7d32', '#b26a00']}
def picture(n, turn, T):
    check(n, turn, T); N = n*n; s = 24 if N < 1000 else 29; g = 16; W = n*s; pos = {t: c for c, t in enumerate(T)}; mid = lambda c, dx: (dx+(c % n)*s+s/2, g+(c//n)*s+s/2); o = []; f = lambda t: (t-1) % N+1
    line = lambda P, col, w: '<path d="M'+' L'.join(f'{x:g} {y:g}' for x, y in P)+f' Z" fill="none" stroke="{col}" stroke-width="{w}" stroke-linejoin="round"/>'
    o.append(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {2*W+3*g} {W+2*g}" width="{2*W+3*g}" height="{W+2*g}" font-family="Arial, Helvetica, sans-serif" font-size="{10 if N < 1000 else 11}" text-anchor="middle"><rect width="100%" height="100%" fill="#fff"/>')
    sets = [[f(k*k+i*N//turn) for k in range(1, n+1)] for i in range(turn)]
    for dx in (g, W+2*g):
        o.append(f'<path d="'+' '.join(f'M{dx} {g+i*s}h{W} M{dx+i*s} {g}v{W}' for i in range(n+1))+'" stroke="#d8d8d8" stroke-width="1" fill="none"/>')
    for i in reversed(range(turn)): o.append(line([mid(pos[t], g) for t in sets[i]], COL[turn][i], 1.6))
    colour = {}
    for i in reversed(range(turn)):
        for t in sets[i]: colour[t] = COL[turn][i]
    for t, c in pos.items():
        x, y = mid(c, g); w = (6 if N < 1000 else 6.4)*len(str(t))+2
        if t in colour: o.append(f'<rect x="{x-w/2:g}" y="{y-6.5}" width="{w:g}" height="13" fill="#fff"/><text x="{x:g}" y="{y+3.6:g}" fill="{colour[t]}" font-weight="bold">{t}</text>')
        else: o.append(f'<text x="{x:g}" y="{y+3.6:g}" fill="#333">{t}</text>')
    o.append(line([mid(pos[t], W+2*g) for t in range(1, N+1)], '#111', 1.1)); o.append('</svg>'); return '\n'.join(o)
if __name__ == '__main__': open(sys.argv[2], 'w').write(picture(*next(tours(sys.argv[1]))))
