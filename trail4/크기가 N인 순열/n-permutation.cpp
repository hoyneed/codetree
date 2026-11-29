#include <iostream>
#include <numeric>
#include <algorithm>
#include <vector>

using namespace std;
namespace {
int N;
} // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> N;
  vector<int> arr(N);
  iota(arr.begin(), arr.end(), 1);
  do {
    for(const int e : arr) {
      cout << e << ' ';
    }
    cout << '\n';
  } while (next_permutation(arr.begin(),arr.end()));

  return 0;
}