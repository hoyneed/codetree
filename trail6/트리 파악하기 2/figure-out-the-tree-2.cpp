#include <array>
#include <iostream>
#include <string>

using namespace std;

namespace {
constexpr int MAX_NODES = 15'005;  // n(1,000) * k(15) + 1
constexpr int ALPHA_SIZE = 26;

array<array<int, ALPHA_SIZE>, MAX_NODES> nxt{};
int node_cnt = 1;  // 0번은 여러 트리를 묶어주는 가상의 루트 노드

void dfs(int cur, int depth) {
  for (int c = 0; c < ALPHA_SIZE; ++c) {
    int next_node = nxt[cur][c];
    if (next_node == 0) continue;

    for (int d = 0; d < depth; ++d) {
      cout << "--";
    }
    cout << static_cast<char>('A' + c) << '\n';

    dfs(next_node, depth + 1);
  }
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  cin >> N;

  for (int i = 0; i < N; ++i) {
    int k;
    cin >> k;

    int cur = 0;
    for (int j = 0; j < k; ++j) {
      char ch;
      cin >> ch;
      int idx = ch - 'A';

      if (nxt[cur][idx] == 0) {
        nxt[cur][idx] = node_cnt++;
      }
      cur = nxt[cur][idx];
    }
  }

  dfs(0, 0);

  return 0;
}