#include <bits/stdc++.h>
using namespace std;

// name: 巨大整数
// prefix: fnbig
// description: 巨大整数の演算
// cpp.json from here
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
    // if (min(ssize(digits),ssize(other.digits))>=100) {
    //   assert(mod==998244353);
    //   assert(min(ssize(digits),ssize(other.digits))*(base-1)*(base-1)<mod);
    //   assert(ssize(digits)+ssize(other.digits)-2<(1<<23));
    //   result.digits = convolution(digits,other.digits);
    //   result.normalize();
    //   return result;
    // }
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
// cpp.json to here

int main () {

  // ABC233E Σ[k=0..10^100]floor(X／10^k) での使用例
  // https://atcoder.jp/contests/abc233/tasks/abc233_e
  // https://atcoder.jp/contests/abc233/submissions/81475119

  string s;
  cin >> s;
  
  Big x(s);

  int digits_sum = accumulate(x.digits.begin(),x.digits.end(),0);

  x = x*10;
  x -= digits_sum;
  x /= 9;

  cout << x << endl;

  return 0;

}
