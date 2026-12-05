#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

namespace {
struct Node {
  map<string, int> nxt;
};

vector<Node> trie;

void dfs(int cur, int depth) {
  for (const auto& [name, next_node] : trie[cur].nxt) {
    for (int d = 0; d < depth; ++d) {
      cout << "--";
    }
    cout << name << '\n';
    dfs(next_node, depth + 1);
  }
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  if (!(cin >> N)) return 0;

  trie.reserve(N * 15 + 1);
  trie.emplace_back();  // 0번: 여러 트리를 묶어주는 가상의 루트 노드

  for (int i = 0; i < N; ++i) {
    int k;
    cin >> k;

    int cur = 0;
    for (int j = 0; j < k; ++j) {
      string name;
      cin >> name;

      auto [it, inserted] = trie[cur].nxt.try_emplace(name, static_cast<int>(trie.size()));
      if (inserted) {
        trie.emplace_back();
      }
      cur = it->second;
    }
  }

  dfs(0, 0);

  return 0;
}