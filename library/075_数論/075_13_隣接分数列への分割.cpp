#include <bits/stdc++.h>
using namespace std;

// 拡張ユークリッド互除法
// 引数：非負整数a,b、および係数を格納する参照x,y
// 返り値：gcd(a,b)。ax+by=gcd(a,b)となるx,yを設定
// 計算量：O(log(min(a,b)+1))
// ※ x,yには異なる変数を渡すこと
template<class T>
long long extend_gcd(long long a, long long b, T& x, T& y) {
  if (b==0) {
    x = 1;
    y = 0;
    return a;
  } else {
    long long d = extend_gcd(b,a%b,y,x);
    y -= a/b*x;
    return d;
  }
}

// name: 隣接分数列への分割
// prefix: fnfractionadjacent
// description: 2つの既約分数の間を最小個数の既約分数で埋め、連続する2分数をすべて隣接分数にする
// cpp.json from here
// 隣接分数列への分割
// 引数：2つの既約分数l,r（pair<long long,long long>、分子は非負、分母は正）
// ただし{1,0}は正の無限大として指定可能
// 入力分数は異なる値であること（順序不問）
// 返り値：両端を含む昇順の既約分数列（連続する2分数p/q,r/sについてq*r-p*s=1）
// 正の無限大を指定した場合、末尾は{1,0}
// 挿入する分数の個数は最小、各分子・分母はそれぞれ入力の最大値以下
// 計算量：返り値の要素数をKとしてO(log(max(l.second,r.second)+1)+K)
// 補助空間計算量：O(log(max(l.second,r.second)+1))（extend_gcdの再帰スタック、返り値を除く）
// ※ extend_gcdが必要、GCC等の拡張整数型__int128を利用
vector<pair<long long,long long>> fraction_adjacent(pair<long long,long long> l, pair<long long,long long> r) {
  assert(l.first>=0&&(l.second>0||(l.first==1&&l.second==0)));
  assert(r.first>=0&&(r.second>0||(r.first==1&&r.second==0)));
  assert(gcd(l.first,l.second)==1&&gcd(r.first,r.second)==1);
  __int128 d = (__int128)l.second*r.first-(__int128)l.first*r.second;
  assert(d!=0);
  if (d<0) {swap(l,r); d *= -1;}
  vector<pair<long long,long long>> result(1,l);
  __int128 p, q;
  extend_gcd(l.first,l.second,q,p);
  q %= l.second;
  if (q<0) q += l.second;
  p = ((__int128)l.first*q-1)/l.second;
  __int128 e = q*r.first-p*r.second;
  while (d>0) {
    __int128 k = (e+d-1)/d;
    __int128 np = k*result.back().first-p;
    __int128 nq = k*result.back().second-q;
    p = result.back().first;
    q = result.back().second;
    result.emplace_back(np,nq);
    __int128 next = k*d-e;
    e = d;
    d = next;
  }
  return result;
}
// cpp.json to here

int main () {

  // 動作確認用（AtCoderの使用例は未定）
  //
  //

  long long a, b, c, d;
  cin >> a >> b >> c >> d;
  auto result = fraction_adjacent({a,b},{c,d});
  for (auto [p,q]:result) cout << p << ' ' << q << '\n';

  return 0;

}
