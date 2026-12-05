#include <bits/stdc++.h>
using namespace std;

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

// name: NTT畳み込み（自作）
// prefix: fnconvolution
// description: 数論変換による畳み込み
// cpp.json from here
// NTT畳み込み（自作）
// vector<long long> convolution(const vector<long long>& a, const vector<long long>& b, int lim) : 畳み込み結果をlim次まで返す
// 計算量 : O(N log N)（Nは切り詰めた入力配列長の和）
// ※ mod=998244353、power_mod()を外部で定義すること
// ※ limは(1<<23)-1以下とする（省略時は(1<<23)-1）、NTTの変換長は2^23以下とする
void bit_rev(vector<long long>& a, int len) {
  assert(0<=len&&len<=30);
  assert(ssize(a)==(1<<len));
  if (len==0) return;
  for (int i=1, pos=0; i<(1<<len); i++) {
    int bit=(1<<(len-1));
    while (pos&bit) {pos ^= bit; bit >>= 1;}
    pos ^= bit;
    if (i<pos) swap(a[i],a[pos]);
  }
}
void butterfly(vector<long long>& a, int len, bool inv = false) {
  assert(mod==998244353);
  assert(0<=len&&len<=23);
  assert(ssize(a)==(1<<len));
  for (int w=1; w<(1<<len); w*=2) {
    long long x;
    if (!inv) x = power_mod(3,(mod-1)/(2*w));
    else x = power_mod(3,-(mod-1)/(2*w));
    for (int i=0; i<(1<<len); i+=2*w) {
      long long xk = 1;
      for (int j=0; j<w; j++) {
        long long ae = a[i+j];
        long long xao = xk*a[i+j+w]%mod;
        a[i+j] = (ae+xao)%mod;
        a[i+j+w] = (ae-xao+mod)%mod;
        xk = xk*x%mod;
      }
    }
  }
}
void ntt(vector<long long>& a, int len, bool inv = false) {
  assert(mod==998244353);
  assert(0<=len&&len<=23);
  assert(ssize(a)==(1<<len));
  bit_rev(a,len);
  butterfly(a,len,inv);
  if (inv) {
    long long x = power_mod(1<<len,-1);
    for (long long& i : a) i = i*x%mod;
  }
}
vector<long long> convolution(const vector<long long>& a_org, const vector<long long>& b_org, int lim = (1<<23)-1) {
  if (a_org.empty()||b_org.empty()||lim<0) return {};
  vector<long long> a(a_org.begin(),a_org.begin()+min((int)ssize(a_org),lim+1));
  vector<long long> b(b_org.begin(),b_org.begin()+min((int)ssize(b_org),lim+1));
  for (long long& i : a) {i %= mod; if (i<0) i += mod;} 
  for (long long& i : b) {i %= mod; if (i<0) i += mod;} 
  int len = 0;
  int max_deg = ssize(a)+ssize(b)-2;
  while ((1<<len)<=max_deg) len++;
  assert(len<=23);
  a.resize(1<<len,0);
  ntt(a,len);
  b.resize(1<<len,0);
  ntt(b,len);
  for (int i=0; i<(1<<len); i++) a[i] = a[i]*b[i]%mod;
  ntt(a,len,true);
  a.resize(min(max_deg,lim)+1);
  return a;
}
// cpp.json to here

int main () {

  // ACL Practice F Convolution での使用例
  // https://atcoder.jp/contests/practice2/tasks/practice2_f
  // https://atcoder.jp/contests/practice2/submissions/81261975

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
