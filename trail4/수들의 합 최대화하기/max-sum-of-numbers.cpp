#include <iostream>
#include <array>
#include <algorithm>
using namespace std;
namespace {
int N;
array<array<int,9>,9> grid;
array<bool,9> visited;

int answer;
void DFS(const int row, const int sum) {
  if(row == N) {
    answer = max(answer, sum);
    return;
  }
  for (int col = 0;col < N;++col) {
    if(visited[col]) continue;
    visited[col] = true;
    DFS(row+1,sum + grid[row][col]);
    visited[col] = false;
  }
}
} // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> N;
  for (int i=0;i<N;++i) {
    for (int j=0;j<N;++j) {
      cin >> grid[i][j];
    }
  }
  answer = 0;
  DFS(0,0);
  cout << answer << '\n';
  return 0;
}