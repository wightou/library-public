#include <bits/stdc++.h>
using namespace std;

// name: 黄金比分割探索（整数）
// prefix: fngoldensectionsearchint
// description: 単峰関数を整数の閉区間上で最小化する
// cpp.json from here
// 黄金比分割探索（整数）
// 引数：探索範囲の両端l,r（long long、l<=r）、評価関数calcの追加引数args...
// 返り値：閉区間[l,r]内での最小評価値とその位置{評価値,位置}（同値なら位置が小さい方）
//        評価値の型Vはcalcの返り値型からcv修飾・参照を除いた型、位置はlong long（pair<V,long long>）
// 計算量：N=r-l+1としてO(log(N+1)×評価1回の計算量)（評価値のコピー・比較がO(1)の場合）
// 空間計算量：O(1)（評価関数内部を除く）
// ※ 評価関数は最小値に達するまでは狭義単調減少、その後は狭義単調増加すること（最小値の平坦部分は許容）
// ※ calcは第1引数に探索位置を受け取り、args...はそのまま第2引数以降に渡す
// ※ r-lがlong longの範囲に収まること（区間幅のチェックに__int128を利用）
// ※ Vはデフォルト構築・コピー・代入・大小比較が可能な型とする（NaN等は不可）
// ※ 探索範囲外の点は評価しない
long double calc(long long x, long long a, long long b) {
  return b*x+a/sqrtl(x+1);
};
constexpr long double phi_inv = 0.618033988749894848L;
template<auto calc = calc, class... Args>
auto golden_section_search(long long l, long long  r, Args&&... args) {
  using V = remove_cvref_t<decltype(calc(l,args...))>;
  assert(l<=r);
  assert((__int128)r-l<=LLONG_MAX);
  if (l==r) return pair<V,long long>{calc(l,args...),l};
  vector<pair<V,long long>> vec(4);
  vec[0] = {calc(l,args...),l};
  vec[3] = {calc(r,args...),r};
  if (r-l>=10) {
    long long d = (vec[3].second-vec[0].second)*phi_inv+1;
    long long ml = vec[3].second-d;
    vec[1] = {calc(ml,args...),ml};
    long long mr = vec[0].second+d;
    vec[2] = {calc(mr,args...),mr};
    while (vec[3].second-vec[0].second>=10) {
      if (vec[0].second>=vec[1].second||vec[1].second>=vec[2].second||vec[2].second>=vec[3].second) break;
      if (vec[1].first>vec[2].first) {
        vec[0] = vec[1];
        vec[1] = vec[2];
        d = (vec[3].second-vec[0].second)*phi_inv+1;
        mr = max(vec[0].second+d,vec[1].second+1);
        vec[2] = {calc(mr,args...),mr};
      } else {
        vec[3] = vec[2];
        vec[2] = vec[1];
        d = (vec[3].second-vec[0].second)*phi_inv+1;
        ml = min(vec[3].second-d,vec[2].second-1);
        vec[1] = {calc(ml,args...),ml};
      }
    }
  }
  pair<V,long long> result = min(vec[0],vec[3]);
  for (long long i=vec[0].second+1; i<vec[3].second; i++) result = min(result,{calc(i,args...),i});
  return result;
}
// cpp.json to here

int main () {

  // ABC279D Freefall での使用例
  // https://atcoder.jp/contests/abc279/tasks/abc279_d
  // https://atcoder.jp/contests/abc279/submissions/81520843

  long long a, b;
  cin >> a >> b;

  cout << fixed << setprecision(10) << golden_section_search(0,(a/b)+1,a,b).first << '\n';

  return 0;

}
