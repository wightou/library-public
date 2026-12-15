#include <bits/stdc++.h>
using namespace std;

// name: 平方根連分数展開
// prefix: fncontinuedfractionsqrt
// description: 正整数の平方根の連分数展開
// cpp.json from here
// 平方根連分数展開
// 引数：正整数n（long longの範囲）
// 返り値：整数部分a0と周期部分a1,...,aLを並べたvector（平方数の場合は空vector）
//        平方数でない場合、周期の長さは返り値の要素数-1、周期の末尾は必ず2*a0
// 計算量：周期の長さをLとしてO(L)
// ※ long doubleの有効精度が64bit以上で、sqrtlが正しく最近接丸めされる環境を前提とする
vector<long long> continued_fraction_sqrt(long long n) {
  assert(n>0);
  long long a0 = sqrtl(n);
  if (a0*a0==n) return {};
  vector<long long> result(1,a0);
  long long m = 0;
  long long d = 1;
  do {
    m = d*result.back()-m;
    d = (n-m*m)/d;
    result.emplace_back((a0+m)/d);
  } while (d!=1);
  return result;
}
// cpp.json to here

int main () {

  // 動作確認用（AtCoderの使用例は未定）
  //
  //

  long long n;
  cin >> n;

  vector<long long> result = continued_fraction_sqrt(n);

  for (int i=0; i<ssize(result); i++) {
    if (i>0) cout << " ";
    cout << result[i];
  }
  cout << endl;

  return 0;

}
