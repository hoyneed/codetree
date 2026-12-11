#include <algorithm>
#include <array>
#include <iostream>
#include <climits>

using namespace std;

namespace {
using LL = long long;
constexpr int MAX_N = 3'005;
constexpr LL INF = LLONG_MAX / 4;

int N;
struct Point {
  LL x, y;
  auto operator<=>(const Point& other) const {
    return x <=> other.x;
  }
};

array<Point, MAX_N> pts;
array<LL, MAX_N> dp;

LL distSq(int a, int b) {
  LL dx = pts[a].x - pts[b].x;
  LL dy = pts[a].y - pts[b].y;
  return dx * dx + dy * dy;
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> N;

  for (int i = 0; i < N; ++i) {
    cin >> pts[i].x >> pts[i].y;
  }

  sort(pts.begin(), pts.begin() + N);

  // 초기 상태: 0번과 1번 점을 잇는 경로 (i = 0, j = 1)
  dp[0] = distSq(0, 1);

  for (int j = 1; j < N - 1; ++j) {
    LL best_for_j = INF;
    LL step_cost = distSq(j, j + 1);

    for (int i = 0; i < j; ++i) {
      // 1. i번 끝점에서 j + 1번 점으로 이동하여 새 끝점 쌍 (j, j + 1) 형성
      best_for_j = min(best_for_j, dp[i] + distSq(i, j + 1));
      // 2. j번 끝점에서 j + 1번 점으로 이동하여 새 끝점 쌍 (i, j + 1) 유지
      dp[i] += step_cost;
    }
    dp[j] = best_for_j;
  }

  // 마지막 점(N - 1)에서 두 경로를 합쳐 사이클 완성
  LL ans = INF;
  for (int i = 0; i < N - 1; ++i) {
    ans = min(ans, dp[i] + distSq(i, N - 1));
  }

  cout << ans << '\n';
  return 0;
}