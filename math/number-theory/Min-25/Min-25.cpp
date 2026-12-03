#include<bits/stdc++.h>
using namespace std;
#define int long long
template<uint32_t mod>
struct mod_int
{
    static_assert(mod>0, "mod must be positive");
    uint32_t a;
    mod_int():a(0){}
    mod_int(int64_t a):a((a%mod+mod)%mod){}
    mod_int(uint64_t a,bool):a(a){}
    operator uint32_t()const{return a;}
    mod_int operator-()const{return a?mod_int(mod-a,true):mod_int(0,true);}
    mod_int operator+(const mod_int& b)const
    {
        uint64_t c=a+b.a;
        if(c>=mod)c-=mod;
        return mod_int(c,true);
    }
    mod_int operator-(const mod_int& b)const
    {
        uint64_t c=a+mod-b.a;
        if(c>=mod)c-=mod;
        return mod_int(c,true);
    }
    mod_int operator*(const mod_int& b)const
    {
        return mod_int(1ull*a*b.a%mod,true);
    }
    mod_int& operator+=(const mod_int& b){return *this=*this+b;}
    mod_int& operator-=(const mod_int& b){return *this=*this-b;}
    mod_int& operator*=(const mod_int& b){return *this=*this*b;}
    bool operator==(const mod_int& b)const{return a==b.a;}
    bool operator!=(const mod_int& b)const{return a!=b.a;}
    friend istream& operator>>(istream& in,mod_int& b)
    {
        int64_t a;in>>a;
        b=mod_int(a);
        return in;
    }
    friend ostream& operator<<(ostream& out,const mod_int& b)
    {
        return out<<b.a;
    }
};
namespace Min_25
{
    // f(p^e)=p^e(p^e-1)
    
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}