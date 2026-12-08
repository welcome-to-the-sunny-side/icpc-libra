// returns {g, x, y}, a * x + b * y = g = gcd(a, b)
array<int64_t, 3> ext_gcd_chan(int64_t a, int64_t b)
{
    if(b == 0)
        return {a, 1, 0};
    auto [g, x, y] = ext_gcd_chan(b, a % b);
    return {g, y, x - (a / b) * y};
}

/*
    tc: O(n log(max))
    info:
        * x = a[i] (mod m[i]) for all i
        * moduli need NOT be coprime
        * returns {x, lcm} with 0 <= x < lcm
        * returns {-1, -1} if no solution
        * a[i] may be negative or >= m[i]
        * inverse of a mod m (coprime) :
          ext_gcd_chan(a, m)[1], fix sign
    warning:
        * the lcm must fit in int64_t
*/
array<int64_t, 2> crt_chan(const vector<int64_t> &a, const vector<int64_t> &m)
{
    int64_t x = 0, l = 1;
    for(int i = 0; i < (int)a.size(); i ++)
    {
        auto [g, p, q] = ext_gcd_chan(l, m[i]);
        int64_t d = ((a[i] - x) % m[i] + m[i]) % m[i];
        if(d % g != 0)
            return {-1, -1};
        int64_t md = m[i] / g;
        int64_t k = (__int128)(d / g) * ((p % md + md) % md) % md;
        x += k * l;
        l *= md;
    }
    return {x, l};
}
