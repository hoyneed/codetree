#include <iostream>
#include <array>
#include <algorithm>
#include <climits>
using namespace std;
namespace {
int N;
array<array<int, 10>, 10> graph;
array<bool, 10> visited;

int answer;
void DFS(const int u, const int depth, const int dist) {
    if(depth == N-1) {
        if(graph[u][0]) answer = min(answer,dist + graph[u][0]);
        return;
    }
    for(int i=1;i<N;++i) {
        if(visited[i] || graph[u][i] == 0) continue;
        visited[i] = true;
        DFS(i, depth+1, dist + graph[u][i]);
        visited[i] = false;
    }
}

} // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    for (int i=0;i<N;++i) {
        for (int j=0;j<N;++j) {
            cin >> graph[i][j];
        }
    }
    answer = INT_MAX;
    visited[0] = true;
    DFS(0, 0, 0);
    cout << answer << '\n';
    return 0;
}