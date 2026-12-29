#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 1e5 + 7;
int n, a[N], dp[N];

int f(int x) { // xth pos e ashte koto khoroch hoise
  if (x == n - 1) {
    return 0; // base case
  }
  auto &ans = dp[x]; // memoization
  if (~ans) return ans;
  //cout << x << '\n';
  ans = INT_MAX;
  if (x + 1 <= n - 1) {
    ans = min(ans, abs(a[x] - a[x + 1]) + f(x + 1)); // transition
  }
  if (x + 2 <= n - 1) {
    ans = min(ans, abs(a[x] - a[x + 2]) + f(x + 2)); // transition
  }
  return ans;
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);
  
  memset(dp, -1, sizeof(dp));
  cin >> n;
  for (int i = 0; i < n; i++) cin >> a[i];
  cout << f(0);
}
