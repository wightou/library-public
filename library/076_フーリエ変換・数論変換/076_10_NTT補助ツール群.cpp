#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

constexpr int mod = 998244353;

// 繰り返し二乗法（剰余付き累乗）
// long long power_mod(long long a, long long p) : aのp乗をmodで割った余りを返す
// 計算量 : p>=0でO(log(p+1))、p<0でO(log mod)
// ※ modは2以上2^31.5未満の値を外部で定数または変数として定義すること
// ※ p<0はmodが素数かつaがmodと互いに素な場合のみ使用可能
long long power_mod(long long a, long long p) {
  a %= mod;
  if (a<0) a += mod;
  if (p<0) {
    assert(gcd(a,mod)==1);
    p = (p%(mod-1))+mod-1;
  }
  long long result = 1;
  long long b = a;
  while (p>0) {
    if (p&1LL) result = result*b%mod;
    b = b*b%mod;
    p >>= 1;
  }
  return result;
}

// // 逆元列挙
// // vector<long long> inverse_data : 添字iにiの逆元を格納する配列（0番目は便宜上0）
// // void make_inverse(int n) : nまでの逆元を前計算する、O(n+1)（計算済みの部分は再計算しない）
// // long long inverse(int n) : nの逆元を返す、計算済みならO(1)、未計算なら配列を拡張する
// // 計算量 : 最大引数をN、関数の呼び出し回数をQとすると、全体でO(N+Q)、使用領域O(N+1)
// // ※ modはint型で表現可能な素数として外部で定数または変数として定義し、使用途中で変更しないこと
// // ※ 0<=n<modとする（inverse(0)は便宜上0を返す）
// vector<long long> inverse_data = {0,1};
// void make_inverse(int n) {
//   assert(n>=0);
//   assert(n<mod);
//   int m = ssize(inverse_data);
//   if (m>n) return;
//   inverse_data.resize(n+1,1);
//   for (int i=m; i<=n; i++) {
//     inverse_data[i] = -inverse_data[mod%i]*(mod/i)%mod;
//     if (inverse_data[i]<0) inverse_data[i] += mod;
//   }
// }
// long long inverse(int n) {
//   assert(n>=0);
//   assert(n<mod);
//   if (ssize(inverse_data)<=n) make_inverse(min(2LL*n,(long long)mod-1));
//   return inverse_data[n];
// }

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

// name: NTT補助ツール群
// prefix: fnnttsupport
// description: 形式的冪級数の補助ツール群
// cpp.json from here
// NTT補助ツール群（形式的冪級数、積分と指数と対数と累乗は、コメントアウト解除時に要逆元列挙）
// 以下で、a[i]はx^iの係数、N=ssize(a)、L=lim+1とする
// vector<long long> ntt_inv(const vector<long long>& a, int lim) : aの乗法的逆元をlim次まで返す、O(L log(L+1))
// vector<long long> ntt_div(const vector<long long>& a, const vector<long long>& b, int lim) : a/bをlim次まで返す、O(L log(L+1))
// vector<long long> ntt_diff(const vector<long long>& a) : aの微分を返す、O(N)
// vector<long long> ntt_integral(const vector<long long>& a) : aの積分（積分定数0）を返す、O(N)（逆元の前計算を含む）
// vector<long long> ntt_log(const vector<long long>& a, int lim) : aの自然対数をlim次まで返す、O(N+L log(L+1))
// vector<long long> ntt_exp(const vector<long long>& a, int lim) : aの指数関数をlim次まで返す、O(L log(L+1))
// vector<long long> ntt_pow(const vector<long long>& a, long long p, int lim) : aのp乗をlim次まで返す、O(N+L log(L+1))（定数項の累乗に別途O(log(p+1))、p<0ではO(log mod)）
// ※ mod=998244353、power_mod()、convolution()を外部で定義すること（畳み込みは自作版・ACL利用版のどちらでもよい）
// ※ 積分と指数と対数と累乗使用時は、inverse()を外部で定義すること
// ※ 配列長はint型の範囲内、各係数はlong longの範囲で任意、返り値の各係数は0以上mod未満とする
// ※ limを指定する関数では0<=lim<2^22とし、返り値の長さはlim+1とする（不足する係数は0）
// ※ ntt_invではa、ntt_divではbが空でなく、定数項がmodの倍数でないこと
// ※ ntt_diffの返り値の長さはmax(0,N-1)、ntt_integralの返り値の長さはN+1（aが空の場合は空配列）
// ※ ntt_integralではN<modとする
// ※ ntt_logではaが空でなく、定数項がmodで1に合同であること
// ※ ntt_expではaが空、または定数項がmodの倍数であること
// ※ ntt_powではp<0の場合にaが空でなく、定数項がmodの倍数でないこと（p=0では0^0も1とする）
vector<long long> ntt_inv(const vector<long long>& a, int lim) {
  assert(mod==998244353);
  assert(lim>=0);
  assert(!a.empty());
  assert(a[0]%mod!=0);
  vector<long long> inv = {mod-power_mod(a[0],-1)};
  for (int n=1; n<=lim; n*=2) {
    vector<long long> tmp = convolution(a,inv,min(2*n-1,lim));
    tmp[0] = (tmp[0]+2)%mod;
    inv = convolution(tmp,inv,min(2*n-1,lim));
  }
  inv.resize(lim+1,0);
  for (long long& i : inv) if (i>0) i = mod-i;
  return inv;
}
vector<long long> ntt_div(const vector<long long>& a, const vector<long long>& b, int lim) {
  vector<long long> div = convolution(a,ntt_inv(b,lim),lim);
  div.resize(lim+1,0);
  return div;
}
vector<long long> ntt_diff(const vector<long long>& a) {
  if (a.empty()) return {};
  vector<long long> diff(ssize(a)-1);
  iota(diff.begin(),diff.end(),1);
  for (int i=1; i<ssize(a); i++) {diff[i-1] *= a[i]%mod; diff[i-1]%= mod; if (diff[i-1]<0) diff[i-1] += mod;}
  return diff;
}
// vector<long long> ntt_integral(const vector<long long>& a) {
//   assert(ssize(a)<mod);
//   if (a.empty()) return {};
//   vector<long long> integral(ssize(a)+1,0);
//   for (int i=0; i<ssize(a); i++) {integral[i+1] = a[i]%mod*inverse(i+1)%mod; if (integral[i+1]<0) integral[i+1] += mod;}
//   return integral;
// }
// vector<long long> ntt_log(const vector<long long>& a, int lim) {
//   assert(mod==998244353);
//   assert(!a.empty());
//   assert(a[0]%mod==1||a[0]%mod==1-mod);
//   assert(lim>=0);
//   if (lim==0) return {0};
//   vector<long long> log = ntt_integral(convolution(ntt_inv(a,lim-1),ntt_diff(a),lim-1));
//   log.resize(lim+1,0);
//   return log;
// }
// vector<long long> ntt_exp(const vector<long long>& a, int lim) {
//   assert(mod==998244353);
//   assert(lim>=0);
//   assert(a.empty()||a[0]%mod==0);
//   vector<long long> exp = {1};
//   for (int n=1; n<=lim; n*=2) {
//     vector<long long> tmp(a.begin(),a.begin()+min((int)ssize(a),min(2*n-1,lim)+1));
//     for (long long& i : tmp) i %= mod;
//     tmp.resize(min(2*n-1,lim)+1,0);
//     vector<long long> log = ntt_log(exp,min(2*n-1,lim));
//     for (int i=0; i<ssize(log); i++) tmp[i] -= log[i];
//     tmp[0]++;
//     exp = convolution(tmp,exp,min(2*n-1,lim));
//   }
//   exp.resize(lim+1,0);
//   return exp;
// }
// vector<long long> ntt_pow(const vector<long long>& a, long long p, int lim) {
//   assert(mod==998244353);
//   assert(lim>=0);
//   if (p==0) {vector<long long> pow(lim+1,0); pow[0] = 1; return pow;}
//   if (p<0) assert(!a.empty()&&a[0]%mod!=0);
//   int k = 0;
//   while (k<ssize(a)&&a[k]%mod==0) k++;
//   if (k==ssize(a)||(k>0&&p>lim/k)) return vector<long long>(lim+1,0);
//   vector<long long> b(a.begin()+k,a.end());
//   long long inv = power_mod(a[k],-1);
//   for (long long& i : b) i = (i%mod*inv)%mod;
//   long long q = p%mod;
//   vector<long long> log = ntt_log(b,lim-k*p);
//   for (long long& i : log) i = i*q%mod;
//   vector<long long> pow = ntt_exp(log,lim-k*p);
//   pow.resize(lim+1,0);
//   long long r = power_mod(a[k],p);
//   for (int i=lim-k*p; i>=0; i--) {pow[i] = pow[i]*r%mod; swap(pow[i],pow[i+k*p]);}
//   return pow;
// }
// cpp.json to here

int main () {

  // ABC179D Leaping Tak での使用例（こんなことしなくてもDPで解ける）
  // https://atcoder.jp/contests/abc179/tasks/abc179_d
  // https://atcoder.jp/contests/abc179/submissions/81261991

  int n, k;
  cin >> n >> k;

  vector<int> l(k), r(k);
  for (int i=0; i<k; i++) {
    cin >> l.at(i) >> r.at(i);
  }

  vector<long long> a(n+1,0);
  a.at(0) = 1;

  for (int j=0; j<k; j++) {
    for (int i=l.at(j); i<=r.at(j); i++) {
      a.at(i) = -1;
    }
  }

  vector<long long> b = ntt_inv(a,n);

  cout << b.at(n-1) << endl;

  return 0;

}
