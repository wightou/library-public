#include <bits/stdc++.h>
using namespace std;

// name: 黄金比分割探索（実数）
// prefix: fngoldensectionsearch
// description: 単峰関数を実数の閉区間上で最小化する
// cpp.json from here
// 黄金比分割探索（実数）
// 引数：探索範囲の両端l,r（long double、l<r）、終了幅eps（正のlong double）、評価関数calcの追加引数args...
// 返り値：閉区間[l,r]内での最小評価値とその位置の近似値{評価値,位置}（ともにlong double）
// 最終候補4点のうち評価値が最小の点を返す（同値の場合は位置が小さい方）
// 計算量：W=r-lとしてO((1+log(max(1,W/eps)))×評価1回の計算量)（評価がO(1)以上の場合）
// 空間計算量：O(1)
// ※ 評価関数は最小値に達するまでは狭義単調減少、その後は狭義単調増加すること（最小値の平坦部分は許容）
// ※ calcは第1引数に探索位置を受け取り、args...はそのまま第2引数以降に渡す
// ※ 評価値はlong doubleに変換して比較する（有限値であること）
// ※ l,r,epsおよび探索区間の幅は有限であること
// ※ 丸めによって探索点の更新ができなくなった場合は終了幅に達する前でも終了する
// ※ 評価値の丸め誤差による比較結果の逆転や同値化には注意すること
long double calc(long double x, double p) {
  return x+p*pow(2,-x/1.5);
}
constexpr long double phi_inv = 0.618033988749894848L;
template<auto calc = calc, class... Args>
pair<long double,long double> golden_section_search(long double l, long double r, long double eps, Args&&... args) {
  assert(l<r);
  assert(eps>0);
  vector<pair<long double,long double>> vec(4,{0,0});
  vec[0] = {calc(l,args...),l};
  vec[3] = {calc(r,args...),r};
  long double ml = vec[3].second-(vec[3].second-vec[0].second)*phi_inv;
  vec[1] = {calc(ml,args...),ml};
  long double mr = vec[0].second+(vec[3].second-vec[0].second)*phi_inv;
  vec[2] = {calc(mr,args...),mr};
  while (abs(vec[0].second-vec[3].second)>=eps) {
    if (vec[0].second>=vec[1].second||vec[1].second>=vec[2].second||vec[2].second>=vec[3].second) break;
    if (vec[1].first>vec[2].first) {
      vec[0] = vec[1];
      vec[1] = vec[2];
      mr = vec[0].second+(vec[3].second-vec[0].second)*phi_inv;
      vec[2] = {calc(mr,args...),mr};
    } else {
      vec[3] = vec[2];
      vec[2] = vec[1];
      ml = vec[3].second-(vec[3].second-vec[0].second)*phi_inv;
      vec[1] = {calc(ml,args...),ml};
    }
  }
  return *min_element(vec.begin(),vec.end());
}
// cpp.json to here

int main () {

  // ARC054B ムーアの法則 での使用例
  // https://atcoder.jp/contests/arc054/tasks/arc054_b
  // https://atcoder.jp/contests/arc054/submissions/81520509

  double p;
  cin >> p;

  auto result =  golden_section_search(0.0,p,1e-8,p);
  cout << fixed << setprecision(10) << result.first << '\n';

  return 0;

}
