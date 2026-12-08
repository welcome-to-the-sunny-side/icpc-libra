// returns {g, x, y} with a * x + b * y = g = gcd(a, b)
// |x| <= b / g and |y| <= a / g (for a, b > 0), so nothing overflows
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
        * finds x with x = a[i] (mod m[i]) for all i, moduli need NOT be coprime
        * returns {x, l} with l = lcm of all m[i] and 0 <= x < l (every solution is x + k * l)
        * returns {-1, -1} if there is no solution
        * a[i] can be negative or >= m[i]
        * inverse of a mod m (gcd(a, m) = 1) : ext_gcd_chan(a, m)[1], then normalise into [0, m)
    warning:
        * the lcm must fit in a int64_t
*/
array<int64_t, 2> crt_chan(const vector<int64_t> &a, const vector<int64_t> &m)
{
    int64_t x = 0, l = 1;
    for(int i = 0; i < (int)a.size(); i ++)
    {
        auto [g, p, q] = ext_gcd_chan(l, m[i]);
        int64_t d = (((__int128)a[i] - x) % m[i] + m[i]) % m[i];
        if(d % g != 0)
            return {-1, -1};
        int64_t md = m[i] / g;
        int64_t k = (__int128)(d / g) * (((__int128)p % md + md) % md) % md;
        x += k * l;
        l *= md;
    }
    return {x, l};
}
