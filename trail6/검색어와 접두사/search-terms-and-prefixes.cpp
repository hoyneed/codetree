#include <array>
#include <iostream>
#include <string>

using namespace std;

namespace {
constexpr int MAX_NODES = 200'005;
constexpr int ALPHA_SIZE = 26;

array<array<int, ALPHA_SIZE>, MAX_NODES> nxt;
array<int, MAX_NODES> pass_cnt;
int node_cnt = 1;  // 0번은 루트 노드

void InsertWord(const string& word) {
  int cur = 0;
  for (char ch : word) {
    int idx = ch - 'a';
    if (nxt[cur][idx] == 0) {
      nxt[cur][idx] = node_cnt++;
    }
    cur = nxt[cur][idx];
    ++pass_cnt[cur];
  }
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N, M;
  cin >> N >> M;

  string word;
  for (int i = 0; i < N; ++i) {
    cin >> word;
    InsertWord(word);
  }

  string s;
  cin >> s;

  int cur = 0;
  bool dead = false;
  for (int i = 0; i < M; ++i) {
    int idx = s[i] - 'a';
    if (dead || nxt[cur][idx] == 0) {
      dead = true;
      cout << 0;
    } else {
      cur = nxt[cur][idx];
      cout << pass_cnt[cur];
    }

    if (i + 1 < M) cout << ' ';
  }
  cout << '\n';

  return 0;
}