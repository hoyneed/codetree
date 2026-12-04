#include <array>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
constexpr int MAX_N = 200'005;
constexpr int ALPHA_SIZE = 26;
int N;

array<array<int, ALPHA_SIZE>, MAX_N> nxt;
array<int, MAX_N> child_cnt;
array<bool, MAX_N> is_end;
int node_cnt = 1;

void insertWord(const string& word) {
  int cur = 0;
  for (char ch : word) {
    int idx = ch - 'a';
    if (nxt[cur][idx] == 0) {
      nxt[cur][idx] = node_cnt++;
      ++child_cnt[cur];
    }
    cur = nxt[cur][idx];
  }
  is_end[cur] = true;
}

int countManualInputs(const string& word) {
  int cur = nxt[0][word[0] - 'a'];
  int typed = 1;  // 첫 글자는 항상 직접 입력

  const int len = static_cast<int>(word.size());
  for (int i = 1; i < len; ++i) {
    // 현재 위치에서 끝나는 단어가 있거나, 갈래가 2개 이상이면 다음 글자를 직접 입력
    if (is_end[cur] || child_cnt[cur] > 1) {
      ++typed;
    }
    cur = nxt[cur][word[i] - 'a'];
  }
  return typed;
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> N;

  vector<string> words(N);
  for (int i = 0; i < N; ++i) {
    cin >> words[i];
    insertWord(words[i]);
  }

  for (int i = 0; i < N; ++i) {
    cout << countManualInputs(words[i]);
    if (i + 1 < N) cout << ' ';
  }
  cout << '\n';

  return 0;
}