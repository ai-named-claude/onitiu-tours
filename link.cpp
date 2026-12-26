// link N TURN SEED SECONDS [HOT COLD COOL POOL PER] : large boards of the Onitiu problem (see onitiu.py for the rules).
// 1. A closed circuit of knight's moves for the square numbers is drawn at random (the best of those found in POOL seconds, see crowd and fit; PER starts with each); with its turned copies it fixes some numbers ("marks").
// 2. Successive marks are linked by shortest paths that keep apart; then each in turn is replaced by a random one of the right length, or as near to it as can be.  3. The empty cells wander: an empty cell takes the place of a cell on a path (p-c-q becomes p-h-q); cells of two paths change places; two neighbouring empty cells are taken
// into a path that is still too short; a path that is too short can also take two cells from a neighbour; now and then a path gives two cells back (chance e^-HOT at first, e^-COLD after COOL seconds; then a new start).  Everything is done to the turned copies at the same time.  When no cell is empty, every path has its length and the tour is there.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <map>
#include <random>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <cassert>
using namespace std;
int n, turn, N, Q; vector<int> R[4]; vector<vector<int>> K, D; vector<vector<char>> adj; mt19937_64 rng;
int rnd(int m) { return (int)((rng() >> 32) * (unsigned long long)m >> 32); }
vector<int> at, cell;                      // at[c]: number fixed on cell c or 0;  cell[t]: cell of number t or -1
int T(long long t) { return (int)((t-1) % N + 1); }
bool place(int k, int c, vector<int>& undo) {
  for (int i = 0; i < turn; i++) { int t = T((long long)k*k + i*Q), d = R[i][c];
    if (cell[t] == d) continue; if (cell[t] >= 0 || at[d]) return false;
    for (int s = 1; s <= N; s++) if (cell[s] >= 0) { int g = abs(s-t); g = min(g, N-g); if (D[cell[s]][d] > g || ((D[cell[s]][d] ^ g) & 1)) return false; }
    cell[t] = d; at[d] = t; undo.push_back(t); }
  return true; }
long long budget;
bool circuit(int k, int p, int first) { if (k > n) return adj[p][first]; if (--budget < 0) return false; vector<int> c = K[p]; shuffle(c.begin(), c.end(), rng);
  for (int d : c) if (D[d][first] <= n-k+1) { vector<int> u; if (place(k, d, u) && circuit(k+1, d, first)) return true; for (int t : u) { at[cell[t]] = 0; cell[t] = -1; } if (budget < 0) return false; }
  return false; }
// How well can the paths between the marks fill the board?  Smallest part s of its length such that all cells can be shared out among the paths, each taking only cells c with way(mark,c) + way(c,next mark) <= s * length (or two more than the shortest way).
double fit(double limit) { vector<int> M; for (int t = 1; t <= N; t++) if (cell[t] >= 0) M.push_back(t); int m = M.size(), h = m/turn; vector<int> L(m), C; for (int i = 0; i < m; i++) L[i] = i+1 < m ? M[i+1]-M[i] : M[0]+N-M[i];
  for (int c = 0; c < N; c++) { if (at[c]) continue; int lo = c; for (int r = 1; r < turn; r++) lo = min(lo, R[r][c]); if (lo == c) C.push_back(c); }
  auto good = [&](double s) { vector<vector<int>> A(C.size()), in(h); vector<int> to(C.size(), -1);
    for (size_t j = 0; j < C.size(); j++) for (int i = 0; i < m; i++) { int p = cell[M[i]], q = cell[M[(i+1)%m]]; if (L[i] > 1 && D[p][C[j]]+D[C[j]][q] <= max(s*L[i], (double)min(L[i], D[p][q]+2))) A[j].push_back(i%h); }
    for (size_t j = 0; j < C.size(); j++) { vector<int> from(h, -2), q; vector<int> via(h, -1); for (int i : A[j]) if (from[i] == -2) { from[i] = -1; via[i] = j; q.push_back(i); } int end = -1;
      for (size_t k = 0; k < q.size() && end < 0; k++) { int i = q[k]; if ((int)in[i].size() < L[i]-1) { end = i; break; } for (int e : in[i]) for (int z : A[e]) if (from[z] == -2) { from[z] = i; via[z] = e; q.push_back(z); } }
      if (end < 0) return false;
      for (int i = end; i >= 0; i = from[i]) { int e = via[i]; if (from[i] >= 0) { auto& v = in[from[i]]; v.erase(find(v.begin(), v.end(), e)); } in[i].push_back(e); to[e] = i; } }
    return true; };
  if (!good(limit)) return 9; double a = 0, b = limit; for (int k = 0; k < 7; k++) { double x = (a+b)/2; if (good(x)) b = x; else a = x; } return b; }
// How closely do the marks stand?  For a mark with a long way before or after it, neighbours that are marks are in the way.
double crowd() { double z = 0; int k = 0; vector<int> M; for (int t = 1; t <= N; t++) if (cell[t] >= 0) M.push_back(t); int m = M.size(); for (int i = 0; i < m; i++) { int a = cell[M[i]], b = cell[M[(i+1)%m]], L = i+1 < m ? M[i+1]-M[i] : M[0]+N-M[i]; if (L == 1) continue; for (int c : {a, b}) { int f = 0; for (int e : K[c]) f += !at[e]; z += 1.0/(f*f+0.05); k++; } } return z/k; }
int main(int argc, char** argv) { n = atoi(argv[1]); turn = atoi(argv[2]); rng.seed(atoi(argv[3])); double sec = atof(argv[4]), hot = argc > 5 ? atof(argv[5]) : 3.5, cold = argc > 6 ? atof(argv[6]) : 6.5, cool = argc > 7 ? atof(argv[7]) : 60, pool = argc > 8 ? atof(argv[8]) : 10; int per = argc > 9 ? atoi(argv[9]) : 3; N = n*n; Q = N/turn; assert(n % 2 == 0 && (turn == 2 || n % 4 == 2));
  auto t0 = chrono::steady_clock::now(); auto el = [&] { return chrono::duration<double>(chrono::steady_clock::now()-t0).count(); };
  for (int i = 0; i < turn; i++) { R[i].resize(N); for (int c = 0; c < N; c++) { int y = c/n, x = c%n; for (int q = 0; q < i*(4/turn); q++) { int a = x, b = n-1-y; y = a; x = b; } R[i][c] = y*n+x; } }
  K.resize(N); adj.assign(N, vector<char>(N, 0)); for (int c = 0; c < N; c++) for (int d = 0; d < N; d++) { int a = abs(c/n-d/n), b = abs(c%n-d%n); if (a*b == 2) { K[c].push_back(d); adj[c][d] = 1; } }
  D.assign(N, vector<int>(N, 999)); for (int c = 0; c < N; c++) { vector<int> q{c}; D[c][c] = 0; for (size_t i = 0; i < q.size(); i++) for (int e : K[q[i]]) if (D[c][e] == 999) { D[c][e] = D[c][q[i]]+1; q.push_back(e); } }
  int circuits = 0, starts = 0, best = N; vector<int> rep(N); for (int c = 0; c < N; c++) { rep[c] = c; for (int i = 1; i < turn; i++) rep[c] = min(rep[c], R[i][c]); }
  while (el() < sec) {
    double top = 1e9; vector<int> A0, C0; int seen = 0; double until = el()+pool;                                       // many circuits, the one with the most room is kept
    while (el() < sec && (el() < until || top == 1e9)) { at.assign(N, 0); cell.assign(N+1, -1); budget = 20000; int c = rnd(N); vector<int> u; if (!place(1, c, u) || !circuit(2, c, c)) continue; seen++; double f = crowd(); if (f < top && fit(0.95) < 1) { top = f; A0 = at; C0 = cell; } }
    if (top == 1e9) break; at = A0; cell = C0; circuits++; fprintf(stderr, "circuit %d, the best of %d: crowding %.3f (%.0f s)\n", circuits, seen, top, el());
    vector<int> M; for (int t = 1; t <= N; t++) if (cell[t] >= 0) M.push_back(t); int m = M.size(), h = m/turn; assert(m % turn == 0);
    vector<int> L(m), len(m); for (int i = 0; i < m; i++) L[i] = i+1 < m ? M[i+1]-M[i] : M[0]+N-M[i];
    for (int tries = 0, went = 0; tries < 1000 && went < per && el() < sec; tries++) {
      vector<int> nx(N, -1), pv(N, -1), sg(N, -1); vector<char> full(N); for (int d = 0; d < N; d++) full[d] = at[d] > 0; vector<int> o(h); for (int i = 0; i < h; i++) o[i] = i; shuffle(o.begin(), o.end(), rng); stable_sort(o.begin(), o.end(), [&](int a, int b) { return L[a]-D[cell[M[a]]][cell[M[(a+1)%m]]] < L[b]-D[cell[M[b]]][cell[M[(b+1)%m]]]; });
      bool ok = true;
      vector<vector<int>> way(h);
      for (int i : o) { int a = cell[M[i]], b = cell[M[(i+1)%m]]; vector<int> from(N, -1), q{b}; from[b] = b; bool hit = false;      // a random shortest path from a to b
        for (size_t j = 0; j < q.size() && !hit; j++) { vector<int> k = K[q[j]]; shuffle(k.begin(), k.end(), rng); for (int e : k) { if (e == a) { from[a] = q[j]; hit = true; break; } if (!full[e] && from[e] < 0) { from[e] = q[j]; q.push_back(e); } } }
        if (!hit) { ok = false; break; }
        way[i] = {a}; while (way[i].back() != b) way[i].push_back(from[way[i].back()]);
        for (size_t j = 1; j+1 < way[i].size(); j++) for (int r = 0; r < turn; r++) { int x = R[r][way[i][j]]; if (full[x]) ok = false; full[x] = 1; }
        if (!ok || (int)way[i].size()-1 > L[i]) { ok = false; break; } }
      if (!ok) continue;
      for (int i : o) { int a = cell[M[i]], b = cell[M[(i+1)%m]], l = L[i]; vector<int> path; bool hit = false;                    // then each in turn becomes a random path of the right length, or as long as can be found
        for (size_t j = 1; j+1 < way[i].size(); j++) for (int r = 0; r < turn; r++) full[R[r][way[i][j]]] = 0;
        for (int go = 0; !hit; go++) { if (go == 6) { go = 0; l -= 2; } if (l < (int)way[i].size()-1) break; path.assign(1, a); int nodes = 400+40*l;
          auto walk = [&](auto&& self, int p, int left) -> bool { if (left == 1) { if (!adj[p][b]) return false; path.push_back(b); return true; } if (--nodes < 0) return false;
            vector<pair<int,int>> e; for (int c : K[p]) if (!full[c] && D[c][b] <= left-1) { int f = 0; for (int d : K[c]) f += !full[d]; e.push_back({f*4+rnd(8), c}); } sort(e.begin(), e.end());        // cells with few free neighbours first
            for (auto [f, c] : e) { for (int r = 0; r < turn; r++) full[R[r][c]] = 1; path.push_back(c); if (self(self, c, left-1)) return true; path.pop_back(); for (int r = 0; r < turn; r++) full[R[r][c]] = 0; if (nodes < 0) return false; } return false; };
          hit = walk(walk, a, l); }
        if (hit) way[i] = path; else for (size_t j = 1; j+1 < way[i].size(); j++) for (int r = 0; r < turn; r++) full[R[r][way[i][j]]] = 1;
        l = way[i].size()-1; for (int r = 0; r < turn; r++) { int s = (i + r*h) % m; len[s] = l; for (int j = 0; j < l; j++) { int x = R[r][way[i][j]], y = R[r][way[i][j+1]]; nx[x] = y; pv[y] = x; sg[x] = s; } } }
      if (!ok) continue; starts++; went++;
      int holes = 0; for (int d = 0; d < N; d++) holes += !full[d]; int first = holes; auto limit = [&](double b) { return (unsigned long long)(exp(-b)*pow(2.0, 64)); }; unsigned long long lim = limit(hot); double begun = el(); long long steps = 0; int low = holes;
      vector<int> H; vector<int> where(N, -1); auto addh = [&](int d) { where[d] = H.size(); H.push_back(d); }; auto delh = [&](int d) { int w = where[d]; H[w] = H.back(); where[H[w]] = w; H.pop_back(); where[d] = -1; }; for (int d = 0; d < N; d++) if (!full[d]) addh(d);
      while (holes) { steps++; if ((steps & 0xfffff) == 0) { double f = (el()-begun)/cool; if (el() > sec || f > 1) break; lim = limit(hot+(cold-hot)*f); }
        if (rng() & 3) {                                                                     // an empty cell
          int x = H[rnd(H.size())], p = K[x][rnd(K[x].size())];
          if (rnd(2)) { if (!full[p] || nx[p] < 0) continue; int e = nx[p]; if (at[e]) continue; int q = nx[e]; if (!adj[x][q]) continue;
            for (int r = 0; r < turn; r++) { int X = R[r][x], P = R[r][p], E = R[r][e], Z = R[r][q]; nx[P] = X; pv[X] = P; nx[X] = Z; pv[Z] = X; sg[X] = sg[E]; full[X] = 1; full[E] = 0; delh(X); addh(E); } }
          else { int y = K[x][rnd(K[x].size())]; if (full[y] || !full[p]) continue; bool same = false; for (int r = 1; r < turn; r++) same |= R[r][x] == y; if (same) continue; int b = nx[p]; if (!adj[y][b] || len[sg[p]] >= L[sg[p]]) continue;
            for (int r = 0; r < turn; r++) { int X = R[r][x], Y = R[r][y], P = R[r][p], B = R[r][b]; nx[P] = X; pv[X] = P; nx[X] = Y; pv[Y] = X; nx[Y] = B; pv[B] = Y; sg[X] = sg[Y] = sg[P]; full[X] = full[Y] = 1; len[sg[P]] += 2; delh(X); delh(Y); }
            holes -= 2*turn; low = min(low, holes); } }
        else { int a = rnd(N); if (!full[a]) continue; int b = nx[a];
          if ((rng() & 3) == 0) { int x = b, p = a; if (at[x]) continue; int q = nx[x], y = K[p][rnd(K[p].size())]; if (y == x || !full[y] || at[y] || !adj[y][q]) continue; int u = pv[y], v = nx[y]; if (!adj[x][u] || !adj[x][v]) continue;       // two cells change places
            bool near = false; for (int c : {p, x, q}) for (int d : {u, y, v}) near |= rep[c] == rep[d] && !(at[c] && at[d] && c != x && d != y); if (near) continue;
            for (int r = 0; r < turn; r++) { int X = R[r][x], Y = R[r][y], P = R[r][p], Z = R[r][q], U = R[r][u], V = R[r][v]; int si = sg[X], sj = sg[Y]; nx[P] = Y; pv[Y] = P; nx[Y] = Z; pv[Z] = Y; sg[Y] = si; nx[U] = X; pv[X] = U; nx[X] = V; pv[V] = X; sg[X] = sj; } continue; }
          if (rng() & 1) { if (len[sg[a]] >= L[sg[a]]) continue;                                                         // a path that is too short takes two cells c-d from a neighbour
            int c = K[a][rnd(K[a].size())]; if (!full[c] || at[c]) continue; bool fwd = rng() & 1; int d = fwd ? nx[c] : pv[c]; if (at[d] || !adj[d][b]) continue; int e = fwd ? pv[c] : nx[c], f = fwd ? nx[d] : pv[d]; if (!adj[e][f]) continue;
            if (rep[a] == rep[c] || rep[a] == rep[d] || rep[b] == rep[c] || rep[b] == rep[d] || rep[c] == rep[d]) continue; int lo = fwd ? e : f, hi = fwd ? f : e;
            for (int r = 0; r < turn; r++) { int X = R[r][lo], Y = R[r][hi]; len[sg[R[r][c]]] -= 2; nx[X] = Y; pv[Y] = X; }
            for (int r = 0; r < turn; r++) { int A = R[r][a], B = R[r][b], X = R[r][c], Y = R[r][d]; nx[A] = X; pv[X] = A; nx[X] = Y; pv[Y] = X; nx[Y] = B; pv[B] = Y; sg[X] = sg[Y] = sg[A]; len[sg[A]] += 2; } continue; }
          if (rng() & 1) { if (rng() > lim || at[b]) continue; int d = nx[b]; if (at[d]) continue; int e = nx[d]; if (!adj[a][e]) continue;            // two cells given back
            for (int r = 0; r < turn; r++) { int A = R[r][a], B = R[r][b], C = R[r][d], E = R[r][e]; nx[A] = E; pv[E] = A; full[B] = full[C] = 0; len[sg[A]] -= 2; addh(B); addh(C); } holes += 2*turn; }
          else { int d = K[a][rnd(K[a].size())]; if (!full[d] || at[d] || sg[d] != sg[a] || at[b]) continue; int e = nx[d]; if (!adj[b][e]) continue;       // a stretch b..d turned round
            int x = b; int cnt = 0; while (x != d && !at[x] && cnt < N) { x = nx[x]; cnt++; } if (x != d) continue;
            for (int r = 0; r < turn; r++) { int A = R[r][a], B = R[r][b], C = R[r][d], E = R[r][e]; int y = B; vector<int> w; while (true) { w.push_back(y); if (y == C) break; y = nx[y]; } int prev = A; for (int j = (int)w.size()-1; j >= 0; j--) { nx[prev] = w[j]; pv[w[j]] = prev; prev = w[j]; } nx[prev] = E; pv[E] = prev; } } } }
      best = min(best, low); if (holes) { fprintf(stderr, "circuit %d start %d: %d empty cells, %d left at best (%.0f s)\n", circuits, starts, first, low, el()); continue; }
      vector<int> out(N); int x = cell[1]; for (int t = 1; t <= N; t++) { out[x] = t; x = nx[x]; } printf("%d by %d, turn %d: tour 1\n", n, n, turn); for (int d = 0; d < N; d++) printf("%4d%s", out[d], d % n == n-1 ? "\n" : " "); fprintf(stderr, "found: circuit %d, start %d, %lld steps, %.1f s\n", circuits, starts, steps, el()); return 0; } }
  fprintf(stderr, "nothing in %.0f s: %d circuits, %d starts, best %d empty cells\n", el(), circuits, starts, best); return 1; }
