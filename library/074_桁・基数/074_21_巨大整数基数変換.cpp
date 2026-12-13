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

// 巨大整数（2～36進法対応、負数対応）
// コンストラクタ：文字列、下位桁から並べた桁配列、long long（基数のデフォルトは10）
// 文字列は英字の大文字・小文字の両方に対応し、出力は大文字に統一
// 桁配列はnormalize()で正規化されるが、表す値は非負であり、繰り上がり時にオーバーフローしないこと
// Big同士の演算・比較は基数が一致していること
// Bigとlong longの加減算・比較はBig側の基数に自動で合わせる
// long longとの乗算は絶対値がLLONG_MAX/base以下であること
// long longによる除算・剰余は除数が正かつLLONG_MAX/base以下であること
// 除算は負の無限大方向に丸め、剰余は常に非負（/=の返り値は剰余）
// Big同士の除算・剰余は未対応
// Big同士の乗算はNTT畳み込みを利用することで高速化可能（該当箇所のコメントアウトを解除）
// NTT利用時はmod=998244353とし、畳み込み係数および変換長の上限に注意
// 計算量：桁数をN,Mとして、Big同士の乗算はO(NM)、NTT利用時はO((N+M)log(N+M))
// その他の基本演算はO(N+M)、long longとの演算はO(N)
struct Big {
  bool negative = false;
  vector<long long> digits = {0};
  long long base = 10;

  Big(const string& s = "0", long long b = 10) {
    assert(b>=2&&b<=36);
    base = b;
    if(s.empty()||s=="-") return;
    digits.clear();
    int top = 0;
    if (s[0]=='-') {
      negative = true;
      top = 1;
    }
    if (base<=10) {
      for (int i=ssize(s)-1; i>=top; i--) {
        assert(s[i]>='0'&&s[i]<'0'+base);
        digits.emplace_back(s[i]-'0');
      }
    } else {
      for (int i=ssize(s)-1; i>=top; i--) {
        assert(isdigit(s[i])||(s[i]>='A'&&s[i]<'A'+base-10)||(s[i]>='a'&&s[i]<'a'+base-10));
        if (isdigit(s[i])) digits.emplace_back(s[i]-'0');
        else if (isupper(s[i])) digits.emplace_back(s[i]-'A'+10);
        else if (islower(s[i])) digits.emplace_back(s[i]-'a'+10);
      }
    }
    normalize();
  }
  Big(const vector<long long>& ds, long long b = 10, bool neg = false) {
    assert(b>=2&&b<=36);
    base = b;
    negative = neg;
    if (ds.empty()) digits = {0};
    else digits = ds;
    normalize();
  }
  Big(long long num, long long b = 10) {
    assert(2<=b&&b<=36);
    base = b;
    negative = (num<0);
    digits = {abs(num%base),abs(num/base)};
    normalize();
  }

  string to_string() const {
    string result = "";
    if (negative) result += '-';
    for (int i=ssize(digits)-1; i>=0; i--) {
      if (digits[i]<10) result += '0'+digits[i];
      else result += 'A'+digits[i]-10;
    }
    return result;
  }

  bool is_zero() const {return (digits.back()==0);}
  Big operator-() const {
    Big result = *this;
    if (!result.is_zero()) result.negative = !result.negative;
    return result;
  }
  void to_abs() {
    negative = false;
  }
  int compare_abs(const Big& other) const {
    assert(base==other.base);
    if (digits.size()>other.digits.size()) return 1;
    if (digits.size()<other.digits.size()) return -1;
    for (int i=ssize(digits)-1; i>=0; i--) {
      if (digits[i]>other.digits[i]) return 1;
      if (digits[i]<other.digits[i]) return -1;
    }
    return 0;
  }
  bool operator==(const Big& other) const {
    assert(base==other.base);
    return (negative==other.negative&&compare_abs(other)==0);
  }
  bool operator<(const Big& other) const {
    assert(base==other.base);
    if (negative&&!other.negative) return true;
    if (!negative&&other.negative) return false;
    if (negative&&other.negative) return (compare_abs(other)==1);
    return (compare_abs(other)==-1);
  }
  bool operator>(const Big& other) const {return (other<*this);}
  bool operator<=(const Big& other) const {return !(other<*this);}
  bool operator>=(const Big& other) const {return !(*this<other);}
  bool operator==(long long other) const {return *this==Big(other,base);}
  bool operator<(long long other) const {return *this<Big(other,base);}
  bool operator>(long long other) const {return *this>Big(other,base);}
  bool operator<=(long long other) const {return *this<=Big(other,base);}
  bool operator>=(long long other) const {return *this>=Big(other,base);}

  void normalize() {
    assert(!digits.empty());
    for (int i=0; i<ssize(digits); i++) {
      long long q = digits[i]/base;
      long long r = digits[i]%base;
      if (r<0) {
        r += base;
        q += -1;
      }
      digits[i] = r;
      if (q==0) continue;
      if (i<ssize(digits)-1) {
        if (q>0) assert(digits[i+1]<=LLONG_MAX-q);
        else assert(digits[i+1]>=LLONG_MIN-q);
        digits[i+1] += q;
      } else {
        assert(q>0);
        digits.emplace_back(q);
      }
    }
    while (ssize(digits)>1&&digits.back()==0) digits.pop_back();
    if (is_zero()) negative = false;  
  }

  void add_abs(const Big& other) {
    assert(base==other.base);
    digits.resize(max(digits.size(),other.digits.size()),0);
    for (int i=0; i<ssize(other.digits); i++) digits[i] += other.digits[i];
    normalize();
  }
  void sub_abs(const Big& other) {
    assert(base==other.base);
    assert(compare_abs(other)>=0);
    for (int i=0; i<ssize(other.digits); i++) digits[i] -= other.digits[i];
    normalize();
  }
  void rev_sub_abs(const Big& other) {
    assert(base==other.base);
    assert(compare_abs(other)<=0);
    digits.resize(other.digits.size(),0);
    for (int i=0; i<ssize(other.digits); i++) digits[i] = other.digits[i]-digits[i];
    normalize();
  }
  void operator+=(long long other) {*this += Big(other,base);}
  Big operator+(long long other) const {return *this+Big(other,base);}
  void operator+=(const Big& other) {
    assert(base==other.base);
    if (negative==other.negative) add_abs(other);
    else if (compare_abs(other)>=0) sub_abs(other);
    else {
      rev_sub_abs(other);
      negative = other.negative;
    }
  }
  Big operator+(const Big& other) const {
    Big result = *this;
    result += other;
    return result;
  }
  void operator-=(long long other) {*this -= Big(other,base);}
  Big operator-(long long other) const {return *this-Big(other,base);}
  void operator-=(const Big& other) {
    assert(base==other.base);
    if (negative!=other.negative) add_abs(other);
    else if (compare_abs(other)>=0) sub_abs(other);
    else {
      rev_sub_abs(other);
      negative = !other.negative;
    }
  }
  Big operator-(const Big& other) const {
    Big result = *this;
    result -= other;
    return result;
  }
  void operator*=(long long other) {
    assert(-(LLONG_MAX/base)<=other&&other<=LLONG_MAX/base);
    if (other==0) {
      negative = false;
      digits = {0};
      return;
    }
    if (other<0) {
      negative = !negative;
      other *= -1;
    }
    for (int i=0; i<ssize(digits); i++) digits[i] *= other;
    normalize();
  }
  Big operator*(long long other) const {
    Big result = *this;
    result *= other;
    return result;
  }
  Big operator*(const Big& other) const {
    assert(base==other.base);
    Big result;
    result.base = base;
    result.negative = (negative!=other.negative);
    result.digits.assign(digits.size()+other.digits.size()-1,0);
    if (min(ssize(digits),ssize(other.digits))>=100) {
      assert(mod==998244353);
      assert(min(ssize(digits),ssize(other.digits))*(base-1)*(base-1)<mod);
      assert(ssize(digits)+ssize(other.digits)-2<(1<<23));
      result.digits = convolution(digits,other.digits);
      result.normalize();
      return result;
    }
    for (int i=0; i<ssize(digits); i++) {
      for (int j=0; j<ssize(other.digits); j++) {
        result.digits[i+j] += digits[i] * other.digits[j];
      }
    }
    result.normalize();
    return result;
  }
  void operator*=(const Big& other) {
    *this = *this*other;
  }
  long long operator/=(long long other) {
    assert(0<other&&other<=LLONG_MAX/base);
    long long r = 0;
    for (int i=ssize(digits)-1; i>=0; i--) {
      r *= base;
      r += digits[i];
      digits[i] = r/other;
      r -= digits[i]*other;
    }
    if (negative&&r>0) {
      digits[0]++;
      r = other-r;
    }
    normalize();
    return r;
  }
  Big operator/(long long other) const {
    Big result = *this;
    result /= other;
    return result;
  }
  long long operator%(long long other) const {
    Big result = *this;
    return (result/=other);
  }

};

ostream& operator<<(ostream& os, const Big& x) {
  os << x.to_string();
  return os;
}

// name: 巨大整数基数変換
// prefix: fnbaseconversion
// description: 巨大整数の基数変換
// cpp.json from here
// 巨大整数の基数変換（2～36進法対応、負数対応）
// Big big_base_conversion(const Big& x, long long b) : xと同じ値をb進法で表したBigを返す
// 変換元の各桁を変換先の基数で表し、隣接するブロックを分割統治で結合する
// 計算量：変換元の桁数をNとして、通常の乗算利用時はO(N^2)、NTT利用時はO(N log^2 N)
// 空間計算量：O(N)
// ※ Bigを事前に定義しておくこと
// ※ 高速化する場合はBig同士の乗算でNTT畳み込みを有効にすること
// ※ NTT利用時は中間積も含めて畳み込み係数および変換長の上限に注意
Big big_base_conversion(const Big& x, long long b) {
  if (x.base==b) return x;
  vector<Big> vec(ssize(x.digits));
  for (int i=0; i<ssize(x.digits); i++) vec[i] = Big(x.digits[i],b);
  Big p(x.base,b);
  while (ssize(vec)>1) {
    vector<Big> next((ssize(vec)+1)/2);
    for (int i=0; i<ssize(vec); i++) {
      if (i%2) {
        next.at(i/2) += vec.at(i)*p;
      } else {
        next.at(i/2) = vec.at(i);
      }
    }
    swap(vec,next);
    if (ssize(vec)>1) p *= p;
  }
  vec[0].negative = x.negative;
  return vec[0];
}
// cpp.json to here

int main () {

  // 競プロ典型90問 067 Base 8 to 9 での使用例（巨大整数用でなくても解ける）
  // https://atcoder.jp/contests/typical90/tasks/typical90_bo
  // https://atcoder.jp/contests/typical90/submissions/81475131

  string n;
  int k;
  cin >> n >> k;

  Big num(n,8);
  for (int loop=0; loop<k; loop++) {
    num = big_base_conversion(num,9);
    for (long long& i : num.digits) if (i==8) i = 5;
    num.base = 8;
  }

  cout << num << endl;

  return 0;

}
