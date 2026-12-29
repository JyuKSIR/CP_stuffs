#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 1e5 + 5;
int n, dp[N][4], a[N][3];

// State:
// x = the current day.
// l = the activity chosen on the previous day.
// l = 3 means no activity was chosen before.
//
// f(x, l) = the highest total score we can get from day x
// to the last day, knowing the previous activity was l.
int f(int x, int l) {
  // Base case: on the last day, choose the best allowed activity.
  if (x == n - 1) {
    int mx = 0;
    for (int i = 0; i < 3; i++) {
      if (i != l) {
        mx = max(mx, a[x][i]);
      }
    }
    return mx;
  }
  // Memoization: check whether we already solved this state.
  // res refers to dp[x][l], so changing res also changes dp[x][l].
  auto &res = dp[x][l];
  if (~res) return res; // Same as: if (res != -1) return res;
  int mx = 0;
  for (int i = 0; i < 3; i++) {
    if (i != l) {
      // Transition: choose activity i today.
      // Get today's score + the best score from the next day.
      // For the next day, the previous activity becomes i.
      mx = max(mx, a[x][i] + f(x + 1, i));
    }
  }
  // Memoization: save this state's answer for later use.
  res = mx;
  return res;
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);

  memset(dp, -1, sizeof(dp));
  cin >> n;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < 3; j++) {
      cin >> a[i][j];
    }
  }
  // Start on day 0 with no previous activity.
  cout << f(0, 3);
}
