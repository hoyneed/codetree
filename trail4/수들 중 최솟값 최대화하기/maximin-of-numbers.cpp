#include <iostream>
#include <array>
#include <algorithm>
using namespace std;
namespace {
int N;
array<array<int,10>,10> grid;
array<bool, 10> visited;
int answer;

void DFS(const int row, const int min_num) {
    if(min_num < answer) return;
    if (row == N) {
        answer = max(answer, min_num);
        return;
    }
    for (int col=0;col<N;++col) {
        if (visited[col] || grid[row][col] < answer) continue;
        visited[col] = true;
        DFS(row+1, min(min_num, grid[row][col]));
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
    DFS(0,10001);
    cout << answer << '\n';
    return 0;
}