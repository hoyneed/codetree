#include <array>
#include <iostream>
#include <string>

using namespace std;

namespace {
constexpr int MAX_N = 100'005;

array<array<int, 10>, MAX_N> nxt;
array<bool, MAX_N> is_end;
array<bool, MAX_N> has_child;
int node_cnt = 1;  // 0번은 루트 노드

// 삽입과 동시에 접두사 관계를 발견하면 true 반환
bool insertAndCheck(const string& s) {
  int cur = 0;
  const int len = (int)s.size();

  for (int i = 0; i < len; ++i) {
    int digit = s[i] - '0';

    if (nxt[cur][digit] == 0) {
      nxt[cur][digit] = node_cnt++;
    }
    has_child[cur] = true;
    cur = nxt[cur][digit];

    // 마지막 글자 이전의 경로에서 끝나는 단어가 있다면 접두사 관계 성립
    if (i < len - 1 && is_end[cur]) {
      return true;
    }
  }

  // 현재 단어가 끝난 위치에서 더 이어지는 자식 노드가 있다면 접두사 관계 성립
  if (has_child[cur]) {
    return true;
  }

  is_end[cur] = true;
  return false;
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  cin >> N;

  string s;
  for (int i = 0; i < N; ++i) {
    cin >> s;
    if (insertAndCheck(s)) {
      cout << 0 << '\n';
      return 0;
    }
  }

  cout << 1 << '\n';
  return 0;
}