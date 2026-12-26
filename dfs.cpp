// dfs N TURN : counts the same tours as onitiu.py with no solver, by walking the knight move by move: Q = N*N/TURN numbers are set, the rest follow by turning.
// Number t + iQ stands where t goes by i steps of the turn (half turn for TURN 2, a quarter turn one way for TURN 4).   Prints every tour found, all turned and mirrored ones counted singly.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <array>
using namespace std;
int n, turn, N, Q; vector<int> R[4]; vector<vector<int>> K; vector<vector<char>> adj; vector<int> pos; vector<char> used; vector<vector<array<int,3>>> rule; long long found = 0, nodes = 0;   // rule[t]: {s, i, 0}: the cell of t must be a knight's move from the cell of s turned i steps
void put(int t) { nodes++;
  if (t > Q) { found++; vector<int> T(N); for (int s = 1; s <= Q; s++) for (int i = 0; i < turn; i++) T[R[i][pos[s]]] = s + i*Q; printf("tour %lld\n", found); for (int c = 0; c < N; c++) printf("%4d%s", T[c], c % n == n-1 ? "\n" : ""); return; }
  auto test = [&](int c) { if (used[c]) return; pos[t] = c; for (auto& r : rule[t]) if (!adj[c][R[r[1]][pos[r[0]]]]) return; for (int i = 0; i < turn; i++) used[R[i][c]] = 1; put(t+1); for (int i = 0; i < turn; i++) used[R[i][c]] = 0; };
  if (t == 1) for (int c = 0; c < N; c++) test(c); else for (int c : K[pos[t-1]]) test(c); }
int main(int argc, char** argv) { n = atoi(argv[1]); turn = atoi(argv[2]); N = n*n; Q = N/turn;
  for (int i = 0; i < turn; i++) { R[i].resize(N); for (int c = 0; c < N; c++) { int y = c/n, x = c%n; for (int q = 0; q < i*(4/turn); q++) { int a = x, b = n-1-y; y = a; x = b; } R[i][c] = y*n+x; } }
  K.resize(N); adj.assign(N, vector<char>(N, 0)); for (int c = 0; c < N; c++) for (int d = 0; d < N; d++) { int a = abs(c/n-d/n), b = abs(c%n-d%n); if (a*b == 2) { K[c].push_back(d); adj[c][d] = 1; } }
  pos.assign(Q+1, 0); used.assign(N, 0); rule.resize(Q+1);
  auto add = [&](int s, int t) { int a = (s-1)%Q+1, i = (s-1)/Q, b = (t-1)%Q+1, j = (t-1)/Q;                       // cell(s) = R[i](a), cell(t) = R[j](b): b is a move from R[i-j](a)
    if (a == b) { printf("%d and %d are images of each other\n", s, t); for (int c = 0; c < N; c++) (void)c; rule[a].push_back({a, ((i-j)%turn+turn)%turn, 0}); }
    else if (a < b) rule[b].push_back({a, ((i-j)%turn+turn)%turn, 0}); else rule[a].push_back({b, ((j-i)%turn+turn)%turn, 0}); };
  add(Q, Q+1); for (int k = 1; k < n; k++) add(k*k, (k+1)*(k+1)); add(N, 1);
  put(1); printf("%d by %d, turn %d: %lld tours, %lld positions tried\n", n, n, turn, found, nodes); }
