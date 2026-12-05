#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// name: NTT畳み込み（ACL利用）
// prefix: fnconvolutionacl
// description: ACLを利用した切り詰め付き畳み込み
// cpp.json from here
// NTT畳み込み（ACL利用）
// vector<long long> convolution(const vector<long long>& a, const vector<long long>& b, int lim) : 畳み込み結果をlim次まで返す
// 計算量 : O(N log N)（Nは切り詰めた入力配列長の和）
// ※ ACLのconvolutionを使用し、法は998244353固定
// ※ limは(1<<23)-1以下（省略時は(1<<23)-1）、NTTの変換長は2^23以下とする
vector<long long> convolution(const vector<long long>& a_org, const vector<long long>& b_org, int lim = (1<<23)-1) {
  if (a_org.empty()||b_org.empty()||lim<0) return {};
  vector<long long> a(a_org.begin(),a_org.begin()+min((int)ssize(a_org),lim+1));
  vector<long long> b(b_org.begin(),b_org.begin()+min((int)ssize(b_org),lim+1));
  vector<long long> result = atcoder::convolution(a,b);
  if (ssize(result)>lim+1) result.resize(lim+1);
  return result;
}
// cpp.json to here

int main () {

  // ACL Practice F Convolution での使用例
  // https://atcoder.jp/contests/practice2/tasks/practice2_f
  // https://atcoder.jp/contests/practice2/submissions/81261982

  int n, m;
  cin >> n >> m;
  
  vector<long long> a(n);
  for (int i=0; i<n; i++) {
    cin >> a.at(i);
  }
  
  vector<long long> b(m);
  for (int i=0; i<m; i++) {
    cin >> b.at(i);
  }

  vector<long long> result = convolution(a,b);

  for (int i=0; i<ssize(result); i++) {
    cout << result.at(i);
    if (i!=ssize(result)-1) {
      cout << " ";
    }
  }
  cout << endl;

  return 0;

}
