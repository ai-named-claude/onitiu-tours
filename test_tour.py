"""test_tour.py FILE...: every tour in the files is checked by the rules in onitiu.py (check)."""
import sys, re
from onitiu import check
def tours(f):
    L = open(f).read().splitlines(); i = 0
    while i < len(L):
        m = re.match(r'(\d+) by \1, turn (\d): tour', L[i]); i += 1
        if m: n, turn = int(m[1]), int(m[2]); T = [int(t) for l in L[i:i+n] for t in l.split()]; i += n; yield n, turn, T
if __name__ == '__main__':
    k = 0
    for f in sys.argv[1:]:
        for n, turn, T in tours(f): check(n, turn, T); k += 1; print(f, n, turn, 'right')
    print(k, 'tours, all right'); assert k
