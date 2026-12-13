#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// name: 転倒数（一般）
// prefix: fninversion2
// description: ACLのFenwick木を利用した一般数列の転倒数の計算
// cpp.json from here
// 転倒数（一般、ACL利用）
// 引数：長さNの数列a（値域の制約なし、重複可）
// 返り値：i<jかつa[i]>a[j]を満たす添字の組(i,j)の個数
// 計算量：O(N log N)、空間計算量：O(N)
// 要素の値、添字の順にソートし、添字をFenwick木で管理する
// 座標圧縮は不要
template<class T>
long long inversion(const vector<T>& a) {
  int n = ssize(a);
  long long result = 0;
  vector<pair<T,int>> vec(n);
  for (int i=0; i<n; i++) vec.at(i) = {a.at(i),i};
  sort(vec.begin(),vec.end());
  fenwick_tree<int> f(n);
  for (auto [_,i] : vec) {
    result += f.sum(i+1,n);
    f.add(i,1);
  }
  return result;
}
// cpp.json to here

int main () {

  // Chokudai SpeedRun 001 J 転倒数 での使用例
  // https://atcoder.jp/contests/chokudai_S001/tasks/chokudai_S001_j
  // https://atcoder.jp/contests/chokudai_S001/submissions/81475105

  int n;
  cin >> n;

  vector<int> a(n);
  for (int i=0; i<n; i++) {
    cin >> a.at(i);
  }

  cout << inversion(a) << endl;

  return 0;

}
