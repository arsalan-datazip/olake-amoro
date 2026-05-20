#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

// Minimum swaps (any two positions) to sort distinct integers in ascending order.
// Answer = N - (number of cycles in the position permutation).
// Time: O(N log N), Space: O(N). No hash map — index sort only.

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  if (!(std::cin >> n) || n <= 0) {
    return 0;
  }

  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  if (n == 1) {
    std::cout << 0 << '\n';
    return 0;
  }

  // idx[k] = original index of the k-th smallest element
  std::vector<int> idx(n);
  std::iota(idx.begin(), idx.end(), 0);
  std::sort(idx.begin(), idx.end(),
            [&](int i, int j) { return a[i] < a[j]; });

  // perm[i] = sorted index where a[i] must end up
  std::vector<int> perm(n);
  for (int sorted_pos = 0; sorted_pos < n; ++sorted_pos) {
    perm[idx[sorted_pos]] = sorted_pos;
  }

  std::vector<char> visited(n, 0);
  int cycles = 0;

  for (int i = 0; i < n; ++i) {
    if (visited[i]) {
      continue;
    }
    ++cycles;
    for (int j = i; !visited[j]; j = perm[j]) {
      visited[j] = 1;
    }
  }

  std::cout << (n - cycles) << '\n';
  return 0;
}
