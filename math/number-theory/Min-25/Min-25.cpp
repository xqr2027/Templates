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
using mint=mod_int<1000000007>;
namespace Min_25
{
    int sqrt_n;
    template<typename T>
    struct myarray
    {
        int siz;
        int sqrt_n;
        vector<T>v1;
        vector<T>v2;
        myarray():siz(0),sqrt_n(0){}
        myarray(int n)
        {
            siz=n;
            sqrt_n=sqrt(n)+1;
            v1.assign(sqrt_n+1,{});
            v2.assign(sqrt_n+1,{});
        }
        void assign(int n,const T& x)
        {
            siz=n;
            sqrt_n=sqrt(n)+1;
            v1.assign(sqrt_n+1,x);
            v2.assign(sqrt_n+1,x);
        }
        T& operator[](int i)
        {
            if(i<=sqrt_n)return v1[i];
            else return v2[siz/i];
        }
        const T& operator[](int i)const
        {
            if(i<=sqrt_n)return v1[i];
            else return v2[siz/i];
        }
    };
    const mint inv2=500000004;
    const mint inv6=166666668;
    // f(p^e)=p^e(p^e-1)
    vector<int>prime;
    void sieve(int n)
    {
        vector<bool>notp(n+1,0);
        for(int i=2;i<=n;++i)
        {
            if(!notp[i])prime.emplace_back(i);
            for(int p:prime)
            {
                if(i*p>n)break;
                notp[i*p]=1;
                if(i%p==0)break;
            }
        }
        prime.insert(prime.begin(),0);
    }
    inline mint f_pe(mint x){return x*(x-1);}
    inline mint prefix(mint x)
    {
        return x*(x+1)*(x*2+1)*inv6-x*(x+1)*inv2;
    }
    myarray<mint>G;
    vector<mint>pre_f;
    vector<int>V;
    vector<myarray<mint>>vis;
    mint S(int j,int x)
    {
        if(x<=prime[j])return 0;
        if(vis[j][x]!=-1)return vis[j][x];
        mint res=G[x]-pre_f[j];
        for(int i=j+1;i<=(int)prime.size()-1;++i)
        {
            int pi=prime[i];
            if(pi*pi>x)break;
            for(int pw=pi;pw*pi<=x;pw*=pi)
            {
                res+=f_pe(pw)*S(i,x/pw)+f_pe(pw*pi);
            }
        }
        return vis[j][x]=res;
    }
    mint solve(int n)
    {
        for(int l=1,r;l<=n;l=r+1)
        {
            r=n/(n/l);
            V.emplace_back(n/l);
        }
        sqrt_n=sqrt(n)+1;
        sieve(sqrt_n);
        int pi=prime.size()-1;
        pre_f.assign(pi+1,0);
        for(int i=1;i<=pi;++i)pre_f[i]=pre_f[i-1]+f_pe(prime[i]);
        G.assign(n,0);
        for(int v:V)G[v]=prefix(v);
        for(int j=1;j<=pi;++j)
        {
            int p_j=prime[j];
            for(int v:V)
            {
                if(p_j*p_j>v)break;
                G[v]-=f_pe(p_j)*(G[v/p_j]-pre_f[j-1]);
            }
        }
        vis.assign(pi+1,myarray<mint>(n));
        return f_pe(1)+S(0,n);
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    cout<<Min_25::solve(n)<<'\n';
}