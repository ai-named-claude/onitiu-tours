// second_fill LIST 0 1 LIMIT   (LIST from second_circuits 10; LIMIT positions for one circuit, 100000000 is plenty).   By the second reader of the page.
// no solver: for each circuit of the list, fill the paths between the marks one after the other on the orbits {c, opposite c}; tours exist? (10 by 10, half turn)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
#include <sstream>
using namespace std; typedef unsigned long long U;
const int n = 10, N = 100, H = 50; int D[N][N]; vector<int> K[N]; U nbO[H]; int orb(int c) { return min(c, N-1-c); }
struct Seg { int a, b, L, oa, ob; }; vector<Seg> S; U reach_[12], unionAfter[12]; U freeM; int unf[H]; U openM; long long nodes, limit_; vector<int> cellOf;
bool dead(int seg, int head) { // seg = index of the segment being filled (head = its present end) ; later ones are untouched
  U cover = unionAfter[seg]; if (freeM & ~cover) return true;
  U avail = freeM | openM; int ho = -1; if (head >= 0) { ho = orb(head); avail |= 1ULL << ho; }
  static thread_local unsigned char cnt[H]; memset(cnt, 0, sizeof cnt);
  for (U f = freeM; f; f &= f-1) { int o = __builtin_ctzll(f); U m = nbO[o] & avail; int p = __builtin_popcountll(m); if (p < 2) return true; if (p == 2) for (; m; m &= m-1) cnt[__builtin_ctzll(m)]++; }
  for (int o = 0; o < H; o++) if (cnt[o]) { int cap = (freeM >> o & 1) ? 2 : unf[o]+(o == ho ? 1 : 0); if (cnt[o] > cap) return true; }
  for (U w = openM; w; w &= w-1) { int o = __builtin_ctzll(w); (void)o; }
  for (int i = seg+1; i < (int)S.size(); i++) if (__builtin_popcountll(reach_[i] & freeM) < S[i].L-1) return true;
  return false; }
bool fill(int i, vector<int>& T, int t);
vector<vector<int>> paths;
bool step(int i, int c, int left) { // at c, left moves to S[i].b
  if (++nodes > limit_) return false;
  const Seg& s = S[i];
  if (left == 1) { bool adj = D[c][s.b] == 1; if (!adj) return false; // close
    U so = openM; unf[s.ob]--; if (!unf[s.ob]) openM &= ~(1ULL << s.ob);
    bool r; if (i+1 == (int)S.size()) r = freeM == 0; else { const Seg& q = S[i+1]; unf[q.oa]--; if (!unf[q.oa]) openM &= ~(1ULL << q.oa); r = !dead(i+1, q.a) && step(i+1, q.a, q.L); unf[q.oa]++; }
    unf[s.ob]++; openM = so; return r; }
  for (int d : K[c]) { int o = orb(d); if (!(freeM >> o & 1) || D[d][s.b] > left-1) continue; freeM &= ~(1ULL << o); paths[i].push_back(d);
    if (!dead(i, d) && step(i, d, left-1)) return true;
    paths[i].pop_back(); freeM |= 1ULL << o; if (nodes > limit_) return false; }
  return false; }
int main(int argc, char** v) { int part = atoi(v[2]), of = atoi(v[3]); limit_ = atoll(v[4]);
  for (int c = 0; c < N; c++) for (int d = 0; d < N; d++) { int a = abs(c/n-d/n), b = abs(c%n-d%n); if (a*b == 2) K[c].push_back(d); }
  for (int c = 0; c < N; c++) { for (int d = 0; d < N; d++) D[c][d] = 99; vector<int> q{c}; D[c][c] = 0; for (size_t i = 0; i < q.size(); i++) for (int e : K[q[i]]) if (D[c][e] == 99) { D[c][e] = D[c][q[i]]+1; q.push_back(e); } }
  for (int o = 0; o < H; o++) { nbO[o] = 0; for (int e : K[o]) if (orb(e) != o) nbO[o] |= 1ULL << orb(e); }
  FILE* f = fopen(v[1], "r"); char buf[600]; int line = 0; long long tot = 0; int yes = 0, no = 0, open_ = 0; long long worst = 0;
  while (fgets(buf, 600, f)) { if (line++ % of != part) continue; istringstream is(buf); string kind; is >> kind; vector<int> C(n); for (int& c : C) is >> c; if (!is || *min_element(C.begin(), C.end()) < 0 || *max_element(C.begin(), C.end()) >= N) { printf("cannot read: %s", buf); return 1; }
    vector<int> cell(H+2, -1); for (int k = 1; k <= n; k++) { int t = k*k, c = C[k-1]; if (t > H) { t -= H; c = N-1-c; } cell[t] = c; } cell[H+1] = N-1-cell[1];
    S.clear(); int last = 1; for (int t = 2; t <= H+1; t++) if (cell[t] >= 0) { S.push_back({cell[last], cell[t], t-last, orb(cell[last]), orb(cell[t])}); last = t; }
    bool ok = true; for (auto& s : S) if (D[s.a][s.b] > s.L || ((D[s.a][s.b]^s.L)&1)) ok = false;
    S.erase(remove_if(S.begin(), S.end(), [](const Seg& s) { return s.L == 1; }), S.end());
    freeM = (1ULL << H)-1; for (int t = 1; t <= H; t++) if (cell[t] >= 0) freeM &= ~(1ULL << orb(cell[t]));
    memset(unf, 0, sizeof unf); openM = 0; for (auto& s : S) { unf[s.oa]++; unf[s.ob]++; openM |= 1ULL << s.oa | 1ULL << s.ob; }
    auto rc = [&](const Seg& s) { U m = 0; for (int c = 0; c < N; c++) if ((freeM >> orb(c) & 1) && D[s.a][c]+D[c][s.b] <= s.L) m |= 1ULL << orb(c); return m; };
    stable_sort(S.begin(), S.end(), [&](const Seg& a, const Seg& b) { return a.L < b.L; });
    for (size_t i = 0; i < S.size(); i++) reach_[i] = rc(S[i]); U u = 0; for (int i = S.size()-1; i >= 0; i--) { u |= reach_[i]; unionAfter[i] = u; }
    paths.assign(S.size(), {}); nodes = 0; bool r = false; if (ok) { const Seg& q = S[0]; unf[q.oa]--; if (!unf[q.oa]) openM &= ~(1ULL << q.oa); r = !dead(0, q.a) && step(0, q.a, q.L); }
    tot += nodes; worst = max(worst, nodes); if (r) { yes++; printf("YES %s", buf); } else if (nodes > limit_) { open_++; printf("OPEN %s", buf); } else no++; }
  printf("part %d: %d with a tour, %d without, %d not decided, %lld positions, at most %lld for one\n", part, yes, no, open_, tot, worst); }
