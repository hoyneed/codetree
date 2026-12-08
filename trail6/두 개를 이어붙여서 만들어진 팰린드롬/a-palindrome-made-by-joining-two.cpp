#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
constexpr int MAX_N = 1'000'005;
constexpr int ALPHA_SIZE = 26;

struct Cand {
  int len = -1;
  int id = -1;
};

array<array<int, ALPHA_SIZE>, MAX_N> nxt{};
array<int, MAX_N> word_id;
array<Cand, MAX_N> best1;
array<Cand, MAX_N> best2;
int node_cnt = 1;  // 0번은 루트 노드

// s[l .. r] 구간이 팰린드롬인지 판별
bool isPalindrome(const string& s, int l, int r) {
  while (l < r) {
    if (s[l] != s[r]) return false;
    ++l;
    --r;
  }
  return true;
}

// 노드에 상위 2개의 유효한 후보(길이, 단어 ID)를 유지
void updateBest(int node, int len, int id) {
  if (len > best1[node].len) {
    if (best1[node].id != id) {
      best2[node] = best1[node];
    }
    best1[node] = {len, id};
  } else if (best1[node].id != id && len > best2[node].len) {
    best2[node] = {len, id};
  }
}

// 단어를 뒤집어서 트라이에 삽입
void insertReversed(const string& w, int id) {
  int cur = 0;
  const int len = static_cast<int>(w.size());

  // depth = 0 (루트)에서 남은 접두사 w[0 .. len-1]가 팰린드롬인지 확인
  if (isPalindrome(w, 0, len - 1)) {
    updateBest(cur, len, id);
  }

  for (int i = len - 1; i >= 0; --i) {
    int idx = w[i] - 'a';
    if (nxt[cur][idx] == 0) {
      nxt[cur][idx] = node_cnt++;
    }
    cur = nxt[cur][idx];

    // w[i .. len-1]까지 매칭된 상태에서 남은 앞부분 w[0 .. i-1]이 팰린드롬이면 기록
    if (i == 0 || isPalindrome(w, 0, i - 1)) {
      updateBest(cur, len, id);
    }
  }
  word_id[cur] = id;
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  cin >> N;

  word_id.fill(-1);

  vector<string> words(N);
  for (int i = 0; i < N; ++i) {
    cin >> words[i];
    insertReversed(words[i], i);
  }

  int max_len = 0;

  for (int i = 0; i < N; ++i) {
    const string& w = words[i];
    const int len = static_cast<int>(w.size());
    int cur = 0;
    bool matched_all = true;

    for (int k = 0; k < len; ++k) {
      int idx = w[k] - 'a';
      if (nxt[cur][idx] == 0) {
        matched_all = false;
        break;
      }
      cur = nxt[cur][idx];

      // Case 1: |w_i| >= |w_j| (w_j가 여기서 끝나고, w_i의 남은 뒷부분이 팰린드롬인 경우)
      if (word_id[cur] != -1 && word_id[cur] != i) {
        if (k == len - 1 || isPalindrome(w, k + 1, len - 1)) {
          int other_len = static_cast<int>(words[word_id[cur]].size());
          max_len = max(max_len, len + other_len);
        }
      }
    }

    // Case 2: |w_i| < |w_j| (w_i 전체가 매칭되었고, 더 긴 w_j의 남은 앞부분이 팰린드롬인 경우)
    if (matched_all) {
      if (best1[cur].id != -1 && best1[cur].id != i) {
        max_len = max(max_len, len + best1[cur].len);
      } else if (best2[cur].id != -1 && best2[cur].id != i) {
        max_len = max(max_len, len + best2[cur].len);
      }
    }
  }

  cout << max_len << '\n';
  return 0;
}