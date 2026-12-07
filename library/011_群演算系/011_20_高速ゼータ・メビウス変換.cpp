#include <bits/stdc++.h>
using namespace std;

// name: 高速ゼータ・メビウス変換
// prefix: fnzetamobius
// description: 演算外付けの高速ゼータ・メビウス変換
// cpp.json from here
// 高速ゼータ・メビウス変換
// 以下で、N=ssize(a)、a[S]はbit集合Sに対応する値とする
// void fast_zeta_mobius(vector<T>& a, T(*op)(const T&,const T&), bool superset) : aを破壊的に変換する
// 計算量 : O(N log(N+1))、追加領域O(1)（演算・代入・交換をO(1)とする）
// ※ Nは2の累乗かつ1<=N<=2^30とする
// ※ superset=false（デフォルト）で部分集合方向、trueで上位集合方向の変換を行う
// ※ op(a,b)の第1引数は更新先、第2引数は更新元とする
// ※ opはゼータ変換では結合律・交換律を満たす二項演算とする（単位元は不要、デフォルトは加算）
// ※ 加算によるゼータ変換後は、a-bを返す二項演算を渡し、同じsupersetを指定してメビウス変換すれば元に戻る
// ※ 一般の可換群でも、op(a,b)にaとbの逆元の群演算を渡せば逆変換できる（逆演算がない場合は逆変換不可）
template<class T>
T op(const T& a, const T& b) {
  return a+b;
}
template<class T>
void fast_zeta_mobius(vector<T>& a, T(*op)(const T&,const T&) = op<T>, bool superset = false) {
  int n = 0;
  while ((1<<n)<ssize(a)) n++;
  assert((1<<n)==ssize(a));
  if (superset) reverse(a.begin(),a.end());
  for (int i=0; i<n; i++) {
    for (int j=0; j<(1<<n); j++) {
      if (j&(1<<i)) a[j] = op(a[j],a[j-(1<<i)]);
    }
  }
  if (superset) reverse(a.begin(),a.end());
}
// cpp.json to here

template<class T>
T inv(const T& a, const T& b) {
  return a-b;
}

int main () {

  // ABC289C Coverage  での使用例（こんなことしなくてもbit全探索で解ける）
  // https://atcoder.jp/contests/abc289/tasks/abc289_c
  // https://atcoder.jp/contests/abc289/submissions/81352821

  int n, m;
  cin >> n >> m;

  vector<vector<int>> a(m);
  for (int i=0; i<m; i++) {
    int k;
    cin >> k;
    a.at(i).resize(k);
    for (int j=0; j<k; j++) {
      cin >> a.at(i).at(j);
    }
  }

  vector<int> count(1<<n,0);
  for (int i=0; i<m; i++) {
    int num = 0;
    for (int j : a.at(i)) num += (1<<(j-1));
    count.at(num)++;
  }

  fast_zeta_mobius(count);
  for (int& i : count) i = 1<<i;
  fast_zeta_mobius(count,inv);
  cout << count.back() << endl;

  return 0;

}
