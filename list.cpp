#include <iostream>
using namespace std;
int arr[100005];
int main() {
  int n;
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> arr[i];
  }
  int ans = 0;
  for (int i = 2; i <= n; i++) {
    if (arr[i] > arr[i - 1])
      ans += arr[i] - arr[i - 1];
  }
  cout << ans;
}
