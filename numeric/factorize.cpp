/*
    tc: is_prime O(7 log(n)), factorize O(n^(1/4)) expected
    info:
        * miller rabin (deterministic for all 64 bit n) + pollard rho
        * factorize_chan(n) returns {prime, exponent} pairs, primes increasing ({} for n = 1), same format as sieve_chan
    warning:
        * n < 2^62 for factorize_chan (sums of two residues must not overflow)
*/
uint64_t mul_chan(uint64_t a, uint64_t b, uint64_t m)
{
    return (__uint128_t)a * b % m;
}
uint64_t power_chan(uint64_t a, uint64_t b, uint64_t m)
{
    uint64_t r = 1;
    for(a %= m; b > 0; b >>= 1, a = mul_chan(a, a, m))
        if(b & 1)
            r = mul_chan(r, a, m);
    return r;
}
bool is_prime_chan(uint64_t n)
{
    if(n < 2 or n % 6 % 4 != 1)
        return (n | 1) == 3;
    int s = __builtin_ctzll(n - 1);
    uint64_t d = (n - 1) >> s;
    for(uint64_t a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022})
    {
        uint64_t x = power_chan(a, d, n);
        if(x <= 1 or x == n - 1)
            continue;
        bool comp = true;
        for(int i = 1; i < s and comp; i ++)
        {
            x = mul_chan(x, x, n);
            comp = (x != n - 1);
        }
        if(comp)
            return false;
    }
    return true;
}
// n must be composite, returns a divisor d with 1 < d < n
uint64_t rho_chan(uint64_t n)
{
    if(n % 2 == 0)
        return 2;
    for(uint64_t c = 1; ; c ++)
    {
        auto f = [&](uint64_t x) { return (mul_chan(x, x, n) + c) % n; };
        uint64_t x = 2, y = 2, d = 1;
        while(d == 1)
        {
            uint64_t prd = 1;
            for(int i = 0; i < 64; i ++)
            {
                x = f(x), y = f(f(y));
                uint64_t q = mul_chan(prd, x > y ? x - y : y - x, n);
                if(q == 0)
                    break;
                prd = q;
            }
            d = gcd(prd, n);
            if(x == y and d == 1)
                d = n;
        }
        if(d != n)
            return d;
    }
}
vector<array<uint64_t, 2>> factorize_chan(uint64_t n)
{
    vector<uint64_t> ps;
    auto rec = [&](uint64_t x, auto &&rec) -> void
    {
        if(x == 1)
            return;
        if(is_prime_chan(x))
        {
            ps.push_back(x);
            return;
        }
        uint64_t d = rho_chan(x);
        rec(d, rec), rec(x / d, rec);
    };
    rec(n, rec);
    sort(ps.begin(), ps.end());

    vector<array<uint64_t, 2>> f;
    for(auto p : ps)
    {
        if(f.empty() or f.back()[0] != p)
            f.push_back({p, 0});
        f.back()[1] ++;
    }
    return f;
}
