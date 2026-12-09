#include <array>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
constexpr int MAX_NODES = 1'000'005;
constexpr int ALPHA_SIZE = 26;
constexpr int MOD = 1'000'000'007;

array<array<int, ALPHA_SIZE>, MAX_NODES> nxt;
array<bool, MAX_NODES> is_end;
int node_cnt = 1;  // 0번은 루트 노드

void insertPattern(const string& pat) {
  int cur = 0;
  for (char ch : pat) {
    int idx = ch - 'a';
    if (nxt[cur][idx] == 0) {
      nxt[cur][idx] = node_cnt++;
    }
    cur = nxt[cur][idx];
  }
  is_end[cur] = true;  // 중복 패턴은 하나로 취급
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string T;
  int M;
  cin >> T >> M;

  const int n = static_cast<int>(T.size());

  string pat;
  for (int i = 0; i < M; ++i) {
    cin >> pat;
    if (static_cast<int>(pat.size()) <= n) {
      insertPattern(pat);
    }
  }

  vector<int> dp(n + 1, 0);
  dp[0] = 1;

  for (int i = 0; i < n; ++i) {
    if (dp[i] == 0) continue;

    int cur = 0;
    for (int j = i; j < n; ++j) {
      int idx = T[j] - 'a';
      if (nxt[cur][idx] == 0) break;  // 더 이상 일치하는 접두사가 없으면 중단

      cur = nxt[cur][idx];
      if (is_end[cur]) {
        dp[j + 1] += dp[i];
        if (dp[j + 1] >= MOD) dp[j + 1] -= MOD;
      }
    }
  }

  cout << dp[n] << '\n';
  return 0;
}