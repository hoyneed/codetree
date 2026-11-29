#include <iostream>
#include <algorithm>
#include <vector>
#include <numeric>

using namespace std;
namespace {
int N;
} // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> N;
  vector<int> arr(N);
  iota(arr.rbegin(), arr.rend(), 1);
  do {
    for(const int e : arr) {
      cout << e << ' ';
    }
    cout << '\n';
  } while (ranges::prev_permutation(arr).found);
  return 0;
}