// second_circuits N > LIST.   By the second reader of the page.
// independent enumeration: ALL closed circuits of n knight's moves through n different cells, numbered P1..Pn, P1 at the origin.
// symmetric <=> some non-trivial relabelling g of the cycle (rotation or reversal) preserves all mutual distances (covers every isometry of the plane, whatever its axis).
// then all placements on an n by n board which are compatible with the half turn of the board (k*k and k*k+n*n/2 on opposite cells), one per class of 8.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <algorithm>
using namespace std;
int n; int X[32], Y[32]; const int DX[8] = {1,1,-1,-1,2,2,-2,-2}, DY[8] = {2,-2,2,-2,1,-1,1,-1};
long long closed = 0, sym = 0; map<string,long long> kindFig, kindPlaced, kindClass; set<vector<int>> classes; map<vector<int>, string> kindOf;
long long placedAll = 0;
int d2(int i, int j) { int a = X[i]-X[j], b = Y[i]-Y[j]; return a*a+b*b; }
int m8(int v) { return v; }
void leaf() {
  closed++; set<string> types;
  for (int rev = 0; rev < 2; rev++) for (int s = 0; s < n; s++) { if (!rev && !s) continue;
    auto g = [&](int i) { return rev ? ((s-i)%n+n)%n : (i+s)%n; };
    bool ok = true; for (int i = 0; i < n && ok; i++) for (int j = 0; j < i; j++) if (d2(i,j) != d2(g(i),g(j))) { ok = false; break; }
    if (!ok) continue;
    // linear part from two independent differences
    int i = 1, j = 2; while (j < n && (X[i]-X[0])*(Y[j]-Y[0])-(Y[i]-Y[0])*(X[j]-X[0]) == 0) j++;
    if (j == n) { types.insert("COLLINEAR"); continue; }
    auto cr = [&](int a, int b, int c) { return (X[b]-X[a])*(Y[c]-Y[a])-(Y[b]-Y[a])*(X[c]-X[a]); };
    int c0 = cr(0,i,j), c1 = cr(g(0),g(i),g(j)); if (abs(c0) != abs(c1)) { types.insert("BAD"); continue; }
    if (c0 == c1) { // rotation: half turn iff all differences are negated
      bool half = true; for (int k = 1; k < n; k++) if (X[g(k)]-X[g(0)] != -(X[k]-X[0]) || Y[g(k)]-Y[g(0)] != -(Y[k]-Y[0])) half = false;
      types.insert(half ? (rev ? "half-turn(backwards)" : "half-turn(half-on)") : "other-rotation"); }
    else { int vx = 0, vy = 0; for (int k = 1; k < n && !vx && !vy; k++) { vx = X[k]-X[0]+X[g(k)]-X[g(0)]; vy = Y[k]-Y[0]+Y[g(k)]-Y[g(0)]; } // direction of the axis
      types.insert(!vx || !vy ? "mirror-along-board" : abs(vx) == abs(vy) ? "mirror-slanting" : "mirror-skew"); } }
  if (types.empty()) return;
  sym++; string T; for (auto& t : types) T += (T.empty() ? "" : "+") + t; kindFig[T]++;
  int x0 = *min_element(X, X+n), x1 = *max_element(X, X+n), y0 = *min_element(Y, Y+n), y1 = *max_element(Y, Y+n); int N = n*n;
  for (int oy = -y0; oy+y1 < n; oy++) for (int ox = -x0; ox+x1 < n; ox++) {
    placedAll++; map<int,int> cellOf, numOn; bool ok = true;
    for (int k = 1; k <= n && ok; k++) { int c = (Y[k-1]+oy)*n+X[k-1]+ox;
      for (int h = 0; h < 2; h++) { int t = (k*k+h*N/2-1)%N+1, d = h ? N-1-c : c; auto a = cellOf.find(t); if (a != cellOf.end()) { if (a->second != d) ok = false; } else { cellOf[t] = d; auto b = numOn.find(d); if (b != numOn.end()) ok = false; else numOn[d] = t; } } }
    if (!ok) continue;
    kindPlaced[T]++; vector<int> best;
    for (int q = 0; q < 8; q++) { vector<int> v(n); for (int k = 0; k < n; k++) { int y = Y[k]+oy, x = X[k]+ox; if (q&1) y = n-1-y; if (q&2) x = n-1-x; if (q&4) swap(x,y); v[k] = y*n+x; } if (best.empty() || v < best) best = v; }
    if (classes.insert(best).second) { kindClass[T]++; kindOf[best] = T; } } }
void walk(int k) { // P[0..k-1] set
  if (k == n) { int a = abs(X[n-1]), b = abs(Y[n-1]); if (a*b == 2) leaf(); return; }
  int left = n-k; // moves left after placing P[k]
  for (int m = 0; m < 8; m++) { int x = X[k-1]+DX[m], y = Y[k-1]+DY[m]; if (abs(x) > 2*left || abs(y) > 2*left || abs(x)+abs(y) > 3*left) continue; bool hit = false; for (int i = 0; i < k; i++) if (X[i] == x && Y[i] == y) hit = true; if (hit) continue; X[k] = x; Y[k] = y; walk(k+1); } }
int main(int c, char** v) { n = atoi(v[1]); X[0] = Y[0] = 0; walk(1);
  fprintf(stderr, "%d moves: closed numbered circuits %lld, symmetric %lld, placements on the board %lld\n", n, closed, sym, placedAll);
  for (auto& p : kindFig) fprintf(stderr, "  %-50s numbered figures %lld, placed and compatible %lld, up to board symmetry %lld\n", p.first.c_str(), p.second, kindPlaced[p.first], kindClass[p.first]);
  for (auto& p : classes) { printf("%s", kindOf[p].c_str()); for (int x : p) printf(" %d", x); puts(""); } }
