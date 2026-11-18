ll FastPow(ll a,ll b){
    ll res=1;
    b%=mod;
    while(b>0) {
        if (b&1) {
            res*=a;
            res%=mod;
        }
        a*=a;
        a%=mod;
        b>>=1ll;
    }
    return res;
}
