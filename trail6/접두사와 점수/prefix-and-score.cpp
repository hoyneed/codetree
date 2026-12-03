#include <algorithm>
#include <array>
#include <iostream>
#include <string>

using namespace std;

namespace {
constexpr int MAX_N = 200'005;
constexpr int ALPHA_SIZE = 26;

array<array<int, ALPHA_SIZE>, MAX_N> nxt{};
array<int, MAX_N> pass_cnt{};
int node_cnt = 1;  // 0번은 루트 노드
long long max_score = 0;

void insertAndUpdate(const string& word) {
  int cur = 0;
  int depth = 0;

  for (char ch : word) {
    int idx = ch - 'a';
    if (nxt[cur][idx] == 0) {
      nxt[cur][idx] = node_cnt++;
    }
    cur = nxt[cur][idx];
    ++depth;
    ++pass_cnt[cur];

    max_score = max(max_score, 1LL * depth * pass_cnt[cur]);
  }
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  cin >> N;

  string word;
  for (int i = 0; i < N; ++i) {
    cin >> word;
    insertAndUpdate(word);
  }

  cout << max_score << '\n';
  return 0;
}