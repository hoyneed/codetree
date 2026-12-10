#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <string>

using namespace std;

namespace {
constexpr int MAX_N = 2'400'005;
constexpr int ALPHA_SIZE = 26;
constexpr int DY[8]{-1, -1, -1, 0, 0, 1, 1, 1};
constexpr int DX[8]{-1, 0, 1, -1, 1, -1, 0, 1};

array<array<int, ALPHA_SIZE>, MAX_N> nxt;
array<int, MAX_N> rem_words;
array<bool, MAX_N> is_end;
array<int, 10> path;
int node_cnt = 1;  // 0번은 루트 노드

array<string, 4> board;
int max_target_len = 0;
int best_len = 0;

void insertWord(const string& w) {
  int cur = 0;
  int depth = 0;
  for (const char ch : w) {
    const int idx = ch - 'a';
    if (nxt[cur][idx] == 0) {
      nxt[cur][idx] = node_cnt++;
    }
    cur = nxt[cur][idx];
    path[depth++] = cur;
  }

  // 중복 단어가 입력될 경우 카운트 왜곡 방지
  if (!is_end[cur]) {
    is_end[cur] = true;
    for (int i = 0; i < depth; ++i) {
      ++rem_words[path[i]];
    }
    max_target_len = max(max_target_len, depth);
  }
}

void dfs(int r, int c, int cur, int depth, uint16_t visited) {
  if (best_len == max_target_len) return;

  path[depth] = cur;

  if (is_end[cur]) {
    is_end[cur] = false;
    best_len = max(best_len, depth);
    // 찾은 단어의 경로상 노드들에서 남은 미발견 단어 수 차감
    for (int i = 1; i <= depth; ++i) {
      --rem_words[path[i]];
    }
    if (best_len == max_target_len) return;
  }

  if (rem_words[cur] == 0) return;

  for (int d = 0; d < 8; ++d) {
    const int nr = r + DY[d];
    const int nc = c + DX[d];
    if (nr < 0 || nr >= 4 || nc < 0 || nc >= 4) continue;

    uint16_t bit = (uint16_t)(1U << (nr * 4 + nc));
    if (visited & bit) continue;

    int next_node = nxt[cur][board[nr][nc] - 'a'];
    if (next_node == 0 || rem_words[next_node] == 0) continue;

    dfs(nr, nc, next_node, depth + 1, (uint16_t)(visited | bit));
    if (best_len == max_target_len) return;
  }
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  if (!(cin >> n)) return 0;

  string w;
  for (int i = 0; i < n; ++i) {
    cin >> w;
    insertWord(w);
  }

  for (int i = 0; i < 4; ++i) {
    cin >> board[i];
  }

  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      if (best_len == max_target_len) break;

      int start_node = nxt[0][board[r][c] - 'a'];
      if (start_node != 0 && rem_words[start_node] > 0) {
        uint16_t mask = (uint16_t)(1U << (r * 4 + c));
        dfs(r, c, start_node, 1, mask);
      }
    }
  }

  cout << best_len << '\n';
  return 0;
}