#include <bits/stdc++.h>
using namespace std;

// name: ランレングス圧縮
// prefix: fnrle
// description: 連続する同一要素を値と個数の組に圧縮する
// cpp.json from here
// ランレングス圧縮
// 引数：数列a（string、vector等）
// 返り値：連続する同一要素を{値,個数}で表したvector（空入力の場合は空vector）
// 計算量：O(N)
// 空間計算量：O(N)（返り値を含む）
template<class T>
vector<pair<typename T::value_type,int>> run_length_encoding(const T& a) {
  vector<pair<typename T::value_type,int>> result;
  for (const auto& x : a) {
    if (result.empty()||result.back().first!=x) result.emplace_back(x,1);
    else result.back().second++;
  }
  return result;
}
// cpp.json to here

int main () {

  // ABC019B 高橋くんと文字列圧縮 での使用例
  // https://atcoder.jp/contests/abc019/tasks/abc019_2
  // https://atcoder.jp/contests/abc019/submissions/81519761

  string s;
  cin >> s;

  vector<pair<char,int>> vec = run_length_encoding(s);
  for (auto [c,i] : vec) cout << c << i;
  cout << '\n';

  return 0;

}
