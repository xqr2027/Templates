#ifndef MOD_INT

#define MOD_INT

#include<cstdint>
#include<iostream>
using std::uint32_t;
using std::uint64_t;
using std::int32_t;
template<uint32_t mod>
struct mod_int
{
    static_assert(mod>0, "mod must be positive");
    uint32_t a;
    mod_int():a(0){}
    mod_int(int64_t a):a((a%mod+mod)%mod){}
    mod_int(uint64_t a,bool):a(a){}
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
    friend std::istream& operator>>(std::istream& in,mod_int& b)
    {
        int64_t a;in>>a;
        b=mod_int(a);
        return in;
    }
    friend std::ostream& operator<<(std::ostream& out,const mod_int& b)
    {
        return out<<b.a;
    }
};

#endif /* MOD_INT */