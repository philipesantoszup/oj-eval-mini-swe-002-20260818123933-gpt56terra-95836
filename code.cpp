#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

namespace sjtu {
class int2048 {
  static const int base = 1000;
  std::vector<int> d;
  int sign;
  void norm();
  static int cmpabs(const int2048 &, const int2048 &);
  static int2048 absadd(const int2048 &, const int2048 &);
  static int2048 abssub(const int2048 &, const int2048 &);
  static int2048 absmul(const int2048 &, const int2048 &);
  static void fft(std::vector<std::complex<double> > &, bool);
  static std::pair<int2048, int2048> absdivmod(const int2048 &, const int2048 &);
public:
  int2048();
  int2048(long long);
  int2048(const std::string &);
  int2048(const int2048 &);
  void read(const std::string &);
  void print();
  int2048 &add(const int2048 &);
  friend int2048 add(int2048, const int2048 &);
  int2048 &minus(const int2048 &);
  friend int2048 minus(int2048, const int2048 &);
  int2048 operator+() const;
  int2048 operator-() const;
  int2048 &operator=(const int2048 &);
  int2048 &operator+=(const int2048 &);
  friend int2048 operator+(int2048, const int2048 &);
  int2048 &operator-=(const int2048 &);
  friend int2048 operator-(int2048, const int2048 &);
  int2048 &operator*=(const int2048 &);
  friend int2048 operator*(int2048, const int2048 &);
  int2048 &operator/=(const int2048 &);
  friend int2048 operator/(int2048, const int2048 &);
  int2048 &operator%=(const int2048 &);
  friend int2048 operator%(int2048, const int2048 &);
  friend std::istream &operator>>(std::istream &, int2048 &);
  friend std::ostream &operator<<(std::ostream &, const int2048 &);
  friend bool operator==(const int2048 &, const int2048 &);
  friend bool operator!=(const int2048 &, const int2048 &);
  friend bool operator<(const int2048 &, const int2048 &);
  friend bool operator>(const int2048 &, const int2048 &);
  friend bool operator<=(const int2048 &, const int2048 &);
  friend bool operator>=(const int2048 &, const int2048 &);
};
}
#endif
namespace sjtu {
void int2048::norm() { while (d.size() > 1 && d.back() == 0) d.pop_back(); if (d.empty()) d.push_back(0); if (d.size() == 1 && !d[0]) sign = 1; }
int2048::int2048() : d(1, 0), sign(1) {}
int2048::int2048(long long x) : sign(1) { unsigned long long v; if (x < 0) { sign = -1; v = -(unsigned long long)x; } else v = x; do { d.push_back(v % base); v /= base; } while (v); norm(); }
int2048::int2048(const std::string &s) { read(s); }
int2048::int2048(const int2048 &x) : d(x.d), sign(x.sign) {}
void int2048::read(const std::string &s) { d.clear(); sign = 1; size_t p = 0; if (p < s.size() && (s[p] == '-' || s[p] == '+')) { if (s[p] == '-') sign = -1; ++p; } while (p < s.size() && s[p] == '0') ++p; for (size_t e = s.size(); e > p;) { size_t b = e >= p + 3 ? e - 3 : p; int v = 0; for (size_t i = b; i < e; ++i) v = v * 10 + s[i] - '0'; d.push_back(v); e = b; } if (d.empty()) d.push_back(0); norm(); }
void int2048::print() { std::cout << *this; }
int int2048::cmpabs(const int2048 &a, const int2048 &b) { if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1; for (size_t i = a.d.size(); i--;) if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1; return 0; }
int2048 int2048::absadd(const int2048 &a, const int2048 &b) { int2048 r; r.d.assign((a.d.size() > b.d.size() ? a.d.size() : b.d.size()) + 1, 0); int c = 0; for (size_t i = 0; i < r.d.size(); ++i) { int v = c + (i < a.d.size() ? a.d[i] : 0) + (i < b.d.size() ? b.d[i] : 0); r.d[i] = v % base; c = v / base; } r.norm(); return r; }
int2048 int2048::abssub(const int2048 &a, const int2048 &b) { int2048 r; r.d.resize(a.d.size()); int c = 0; for (size_t i = 0; i < a.d.size(); ++i) { int v = a.d[i] - c - (i < b.d.size() ? b.d[i] : 0); if (v < 0) v += base, c = 1; else c = 0; r.d[i] = v; } r.norm(); return r; }
void int2048::fft(std::vector<std::complex<double> > &a, bool inv) { size_t n = a.size(); for (size_t i=1,j=0;i<n;++i) { size_t bit=n>>1; for(;j&bit;bit>>=1)j^=bit; j^=bit; if(i<j){std::complex<double> t=a[i];a[i]=a[j];a[j]=t;} } const double pi=3.14159265358979323846; for(size_t len=2;len<=n;len<<=1){ std::complex<double> wlen(std::cos(2*pi/len), (inv?-1:1)*std::sin(2*pi/len)); for(size_t i=0;i<n;i+=len){std::complex<double>w(1); for(size_t j=0;j<len/2;++j){std::complex<double>u=a[i+j],v=a[i+j+len/2]*w;a[i+j]=u+v;a[i+j+len/2]=u-v;w*=wlen;}}} if(inv) for(size_t i=0;i<n;++i)a[i]/=(double)n; }
int2048 int2048::absmul(const int2048 &a, const int2048 &b) { if ((a.d.size()==1&&!a.d[0]) || (b.d.size()==1&&!b.d[0])) return int2048(); if (a.d.size() < 32 || b.d.size() < 32) { int2048 r; r.d.assign(a.d.size()+b.d.size(),0); for(size_t i=0;i<a.d.size();++i){int c=0;for(size_t j=0;j<b.d.size()||c;++j){long long v=r.d[i+j]+c+(j<b.d.size()?(long long)a.d[i]*b.d[j]:0);r.d[i+j]=v%base;c=v/base;}}r.norm();return r; } size_t n=1; while(n<a.d.size()+b.d.size())n<<=1; std::vector<std::complex<double> > x(n); for(size_t i=0;i<a.d.size();++i)x[i].real(a.d[i]);for(size_t i=0;i<b.d.size();++i)x[i].imag(b.d[i]);fft(x,false);std::vector<std::complex<double> > y=x;for(size_t i=0;i<n;++i){size_t j=(n-i)&(n-1);std::complex<double> u=(y[i]+std::conj(y[j]))*.5;std::complex<double> v=(y[i]-std::conj(y[j]))*std::complex<double>(0,-.5);x[i]=u*v;}fft(x,true);int2048 r;r.d.assign(n,0);long long c=0;for(size_t i=0;i<n;++i){long long v=(long long)(x[i].real()+(x[i].real()>=0?.5:-.5))+c;r.d[i]=v%base;c=v/base;}while(c){r.d.push_back(c%base);c/=base;}r.norm();return r; }
std::pair<int2048,int2048> int2048::absdivmod(const int2048 &a, const int2048 &b) { if(cmpabs(a,b)<0)return std::make_pair(int2048(),a); if(b.d.size()==1){int2048 q;a.sign; q.d.resize(a.d.size());int rem=0;for(size_t i=a.d.size();i--;){int v=rem*base+a.d[i];q.d[i]=v/b.d[0];rem=v%b.d[0];}q.norm();int2048 r((long long)rem);return std::make_pair(q,r);} int normer=base/(b.d.back()+1);int2048 aa=a,bb=b;auto mulsmall=[](int2048 &x,int m){int c=0;for(size_t i=0;i<x.d.size();++i){int v=x.d[i]*m+c;x.d[i]=v%int2048::base;c=v/int2048::base;}if(c)x.d.push_back(c);};mulsmall(aa,normer);mulsmall(bb,normer);aa.d.push_back(0);int n=bb.d.size(),m=aa.d.size()-n-1;int2048 q;q.d.assign(m+1,0);for(size_t ii=m+1;ii--;){long long top=(long long)aa.d[ii+n]*base+aa.d[ii+n-1];int guess=top/bb.d[n-1];int rem=top%bb.d[n-1];while(guess>=base || (n>1 && (long long)guess*bb.d[n-2]>(long long)base*rem+aa.d[ii+n-2])){--guess;rem+=bb.d[n-1];if(rem>=base)break;}int borrow=0,carry=0;for(int j=0;j<n;++j){int v=guess*bb.d[j]+carry;carry=v/base;v=v%base;int z=aa.d[ii+j]-v-borrow;if(z<0)z+=base,borrow=1;else borrow=0;aa.d[ii+j]=z;}int z=aa.d[ii+n]-carry-borrow;if(z<0){--guess;int c=0;for(int j=0;j<n;++j){int v=aa.d[ii+j]+bb.d[j]+c;if(v>=base)v-=base,c=1;else c=0;aa.d[ii+j]=v;}aa.d[ii+n]+=c;}else aa.d[ii+n]=z;q.d[ii]=guess;}q.norm();int2048 r;r.d.assign(aa.d.begin(),aa.d.begin()+n);int carry=0;for(size_t i=n;i--;){int cur=carry*base+r.d[i];r.d[i]=cur/normer;carry=cur%normer;}r.norm();return std::make_pair(q,r); }
int2048 &int2048::operator+=(const int2048 &b){if(sign==b.sign){int2048 r=absadd(*this,b);r.sign=sign;*this=r;}else{int c=cmpabs(*this,b);if(c>=0){int2048 r=abssub(*this,b);r.sign=sign;r.norm();*this=r;}else{int2048 r=abssub(b,*this);r.sign=b.sign;r.norm();*this=r;}}return *this;} int2048 &int2048::operator-=(const int2048 &b){return *this+=(-b);} int2048 &int2048::add(const int2048 &b){return *this+=b;} int2048 &int2048::minus(const int2048 &b){return *this-=b;}
int2048 int2048::operator+()const{return *this;}int2048 int2048::operator-()const{int2048 r(*this);if(r.d.size()!=1||r.d[0])r.sign=-r.sign;return r;}int2048 &int2048::operator=(const int2048 &x){d=x.d;sign=x.sign;return *this;}
int2048 &int2048::operator*=(const int2048 &b){int s=sign*b.sign;int2048 r=absmul(*this,b);r.sign=s;r.norm();*this=r;return *this;}
int2048 &int2048::operator/=(const int2048 &b){int s=sign*b.sign;std::pair<int2048,int2048> z=absdivmod(*this,b);if(s<0 && !(z.second.d.size()==1&&!z.second.d[0])){z.first+=int2048(1);z.second=abssub(b,z.second);z.second.sign=b.sign;}z.first.sign=s;z.first.norm();*this=z.first;return *this;}
int2048 &int2048::operator%=(const int2048 &b){int2048 q=*this/b;*this-=q*b;return *this;}
int2048 operator+(int2048 a,const int2048&b){return a+=b;}int2048 operator-(int2048 a,const int2048&b){return a-=b;}int2048 operator*(int2048 a,const int2048&b){return a*=b;}int2048 operator/(int2048 a,const int2048&b){return a/=b;}int2048 operator%(int2048 a,const int2048&b){return a%=b;}int2048 add(int2048 a,const int2048&b){return a+=b;}int2048 minus(int2048 a,const int2048&b){return a-=b;}
std::istream &operator>>(std::istream&i,int2048&x){std::string s;i>>s;x.read(s);return i;}std::ostream &operator<<(std::ostream&o,const int2048&x){if(x.sign<0)o<<'-';o<<x.d.back();for(size_t i=x.d.size()-1;i--;) {o<<char('0'+x.d[i]/100)<<char('0'+(x.d[i]/10)%10)<<char('0'+x.d[i]%10);}return o;}
bool operator==(const int2048&a,const int2048&b){return a.sign==b.sign&&a.d==b.d;}bool operator!=(const int2048&a,const int2048&b){return !(a==b);}bool operator<(const int2048&a,const int2048&b){if(a.sign!=b.sign)return a.sign<b.sign;int c=int2048::cmpabs(a,b);return a.sign>0?c<0:c>0;}bool operator>(const int2048&a,const int2048&b){return b<a;}bool operator<=(const int2048&a,const int2048&b){return !(b<a);}bool operator>=(const int2048&a,const int2048&b){return !(a<b);}
}
