#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// name: 転倒数（順列）
// prefix: fninversion
// description: ACLのFenwick木を利用した順列の転倒数の計算
// cpp.json from here
// 転倒数（順列、ACL利用）
// 引数：長さNの整数列a（全要素が0以上N以下）
// 返り値：i<jかつa[i]>a[j]を満たす添字の組(i,j)の個数
// 計算量：O(N log N)、空間計算量：O(N)
// 0-indexed・1-indexedの両方の順列に対応
// 順列でなくても値域の条件を満たせば使用可能（重複可）
template<class T>
long long inversion(const vector<T>& a) {
  int n = ssize(a);
  long long result = 0;
  fenwick_tree<int> f(n+1);
  for (int i : a) {
    result += f.sum(i+1,n+1);
    f.add(i,1);
  }
  return result;
}
// cpp.json to here

int main () {

  // AWC0008E 本棚の整理 での使用例
  // https://atcoder.jp/contests/awc0008/tasks/awc0008_e
  // https://atcoder.jp/contests/awc0008/submissions/81475093

  int n;
  cin >> n;

  vector<int> a(n);
  for (int i=0; i<n; i++) {
    cin >> a.at(i);
  }

  cout << inversion(a) << endl;

  return 0;

}
