// returns {g, x, y} with a * x + b * y = g = gcd(a, b)
// |x| <= b / g and |y| <= a / g (for a, b > 0), so nothing overflows
array<long long, 3> ext_gcd_chan(long long a, long long b)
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
        * the lcm must fit in a long long
*/
array<long long, 2> crt_chan(const vector<long long> &a, const vector<long long> &m)
{
    long long x = 0, l = 1;
    for(int i = 0; i < (int)a.size(); i ++)
    {
        auto [g, p, q] = ext_gcd_chan(l, m[i]);
        long long d = ((a[i] - x) % m[i] + m[i]) % m[i];
        if(d % g != 0)
            return {-1, -1};
        long long md = m[i] / g;
        long long k = (__int128)(d / g) * ((p % md + md) % md) % md;
        x += k * l;
        l *= md;
    }
    return {x, l};
}
