#include <bits/stdc++.h>
using namespace std;

// name: 区間内最小分母分数
// prefix: fnfractionsimplest
// description: 2つの分数の間にある分母が最小の既約分数を求める（正の無限大にも対応）
// cpp.json from here
// 区間内最小分母分数（Stern-Brocot木）
// 引数：2つの分数l,r（pair<long long,long long>、分子は非負、分母は正）
// ただし{1,0}は正の無限大として指定可能
// 入力分数は異なる値であること（順序不問、約分不要）
// 返り値：lとrの間（開区間）にある分母が最小の有限の既約分数{分子,分母}
// ※ 返り値の分子・分母はともにlong longの範囲に収まること
// 計算量：O(log(max(l.second,r.second)+1))
// 空間計算量：O(1)
// ※ GCC等の拡張整数型__int128を利用
pair<long long,long long> fraction_simplest(pair<long long,long long> l, pair<long long,long long> r) {
  assert(l.first>=0&&(l.second>0||(l.first==1&&l.second==0)));
  assert(r.first>=0&&(r.second>0||(r.first==1&&r.second==0)));
  __int128 diff = (__int128)l.second*r.first-(__int128)l.first*r.second;
  assert(diff!=0);
  if (diff<0) swap(l,r);
  __int128 e = 0, f = 1, g = 1, h = 0;
  while (true) {
    __int128 p = e+g;
    __int128 q = f+h;
    if (l.first*q>=p*l.second) {
      __int128 x = (e*l.second-f*l.first)/(-g*l.second+h*l.first);
      e += g*x;
      f += h*x;
      continue;
    }
    if (r.second*p>=r.first*q) {
      __int128 x = (h*r.first-g*r.second)/(-f*r.first+e*r.second);
      g += e*x;
      h += f*x;
      continue;
    }
    assert(p<=LLONG_MAX&&q<=LLONG_MAX);
    return {(long long)p,(long long)q};
  }
}
// cpp.json to here

int main () {

  // ABC408G A/B < p/q < C/D での使用例
  // https://atcoder.jp/contests/abc408/tasks/abc408_g
  // https://atcoder.jp/contests/abc408/submissions/81506586

  int query;
  cin >> query;

  for (int loop=0; loop<query; loop++) {
    long long a, b, c, d;
    cin >> a >> b >> c >> d;
    cout << fraction_simplest({a,b},{c,d}).second << endl;
  }

  return 0;

}
