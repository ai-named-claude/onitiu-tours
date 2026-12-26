"""gallery.py : draws the pictures of the page from the files in tours/ (each is checked first)."""
import glob
from test_tour import tours
from onitiu import check
from sym import circuit, kinds, turned, mirrored
from draw import picture
def cross(p, q, r, s):
    o = lambda a, b, c: (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0]); return o(p, q, r)*o(p, q, s) < 0 and o(r, s, p)*o(r, s, q) < 0
def crossings(P): n = len(P); E = [(P[i], P[(i+1) % n]) for i in range(n)]; return sum(cross(*E[i], *E[j]) for i in range(n) for j in range(i))
def points(n, T, f=None): P = {t: divmod(c, n) for c, t in enumerate(T)}; return [P[k*k] for k in range(1, n+1)]
def sheet(source, out, title, want):
    """one tour for each circuit, turned as in the picture and numbered; writes the file anew and draws the sheet"""
    seen = {}
    for n, turn, T in list(tours(source)):
            check(n, turn, T); C = circuit(n, T)
            if C in seen: continue
            U = tuple(T); L = []
            for _ in range(4): U = turned(n, U); L += [U, mirrored(n, U)]
            L = [(points(n, A), A) for A in L if want in kinds(n, A)]                       # a mirror line stands upright
            seen[C] = min(L, key=lambda p: (sum(y for y, x in p[0]), p))
    L = sorted(seen.values(), key=lambda p: (crossings(p[0]), p[0])); per, w, s = 11, 118, 10.4; H = 132; rows = (len(L)+per-1)//per; o = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {per*w+10} {rows*H+10}" width="{per*w+10}" height="{rows*H+10}"><title>{title}</title><rect width="100%" height="100%" fill="#fff"/>']
    with open(source, 'w') as g:
        for i, (P, A) in enumerate(L): check(10, 2, A); g.write(f'10 by 10, turn 2: tour {i+1}\n'+'\n'.join(' '.join(f'{t:3}' for t in A[y*10:y*10+10]) for y in range(10))+'\n')
    for i, (P, A) in enumerate(L):
        X, Y = 12+(i % per)*w, 12+(i//per)*H; o.append(f'<g transform="translate({X} {Y})"><path d="'+' '.join(f'M0 {j*s:g}h{10*s:g} M{j*s:g} 0v{10*s:g}' for j in range(11))+'" stroke="#e2e2e2" fill="none"/><path d="M'+' L'.join(f'{(x+.5)*s:g} {(y+.5)*s:g}' for y, x in P)+f' Z" fill="#c62828" fill-opacity=".12" fill-rule="evenodd" stroke="#c62828" stroke-width="1.7" stroke-linejoin="round"/><text x="0" y="117" font-family="Arial, Helvetica, sans-serif" font-size="11" fill="#555">{i+1}</text></g>')
    open(out, 'w').write('\n'.join(o+['</svg>'])); print(out, len(L), 'circuits'); return L
if __name__ == '__main__':
    sheet('tours/10-half-turn-circuits.txt', 'pictures/10-half-turn-circuits.svg', 'the circuits of squares with a half turn of their own', 'half turn')
    sheet('tours/10-mirror-circuits.txt', 'pictures/10-mirror-circuits.svg', 'the circuits of squares with a mirror line', 'mirror left-right')
    for f in sorted(glob.glob('tours/[0-9][0-9].txt')+glob.glob('tours/[0-9][0-9]-*[!s].txt')): n, turn, T = next(tours(f)); open('pictures/'+f[6:-4]+'.svg', 'w').write(picture(n, turn, T)); print(f, n, turn, 'crossings of the circuit:', crossings(points(n, T)))
