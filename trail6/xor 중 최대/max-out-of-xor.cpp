#include <algorithm>
#include <array>
#include <iostream>

using namespace std;

namespace {
constexpr int MAX_BITS = 31;
constexpr int MAX_N = 150'000 * MAX_BITS + 5;

array<array<int, 2>, MAX_N> nxt;
int node_cnt = 1;

void insertNum(const int x) {
  int cur = 0;
  for (int b = MAX_BITS - 1; b >= 0; --b) {
    int bit = (x >> b) & 1;
    if (nxt[cur][bit] == 0) {
      nxt[cur][bit] = node_cnt++;
    }
    cur = nxt[cur][bit];
  }
}

int queryMaxXor(const int x) {
  int cur = 0;
  int res = 0;
  for (int b = MAX_BITS - 1; b >= 0; --b) {
    int bit = (x >> b) & 1;
    int target = 1 - bit;  // XOR 결과를 크게 만들기 위해 반대 비트를 우선 탐색

    if (nxt[cur][target] != 0) {
      res |= (1 << b);
      cur = nxt[cur][target];
    } else {
      cur = nxt[cur][bit];
    }
  }
  return res;
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  cin >> N;

  int first_val;
  cin >> first_val;
  insertNum(first_val);

  int max_xor = 0;
  for (int i = 1; i < N; ++i) {
    int x;
    cin >> x;
    max_xor = max(max_xor, queryMaxXor(x));
    insertNum(x);
  }

  cout << max_xor << '\n';
  return 0;
}