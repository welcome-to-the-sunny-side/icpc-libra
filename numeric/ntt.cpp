template<const int mod = 998244353, const int g = 3>
class ntt_chan
{
    /*
        tc: O(n log(n))
        info:
            * self contained (no mod int), values are ints in [0, mod)
            * mod must be an ntt prime (2^k divides mod - 1 with 2^k >= result size), g a primitive root
            * 998244353 : g = 3, max size 2^23
            * other pairs : (1004535809, 3), (469762049, 3), (167772161, 3)
            * multiply(a, b)[k] = sum of a[i] * b[k - i]
            * usage : ntt_chan<>::multiply(a, b), or ntt_chan<1004535809, 3>::multiply(a, b)
        warning:
            * inputs to multiply must already be reduced into [0, mod)
    */
public:
    static int power(long long a, long long b)
    {
        long long r = 1;
        for(a %= mod; b > 0; b >>= 1, a = a * a % mod)
            if(b & 1)
                r = r * a % mod;
        return r;
    }

    static void ntt(vector<int> &a, bool invert)
    {
        int n = a.size();

        static vector<int> rev;
        static vector<int> roots{0, 1};

        if((int)rev.size() != n)
        {
            int lg = __builtin_ctz(n);
            rev.assign(n, 0);
            for(int i = 0; i < n; i ++)
                rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
        }

        if((int)roots.size() < n)
        {
            int k = __builtin_ctz(roots.size());
            roots.resize(n);
            while((1 << k) < n)
            {
                int e = power(g, (mod - 1) >> (k + 1));
                for(int i = 1 << (k - 1); i < (1 << k); i ++)
                {
                    roots[2 * i] = roots[i];
                    roots[2 * i + 1] = 1LL * roots[i] * e % mod;
                }
                k ++;
            }
        }

        for(int i = 0; i < n; i ++)
            if(i < rev[i])
                swap(a[i], a[rev[i]]);

        for(int len = 1; len < n; len <<= 1)
            for(int i = 0; i < n; i += 2 * len)
                for(int j = 0; j < len; j ++)
                {
                    int u = a[i + j];
                    int v = 1LL * a[i + j + len] * roots[len + j] % mod;
                    a[i + j] = (u + v >= mod ? u + v - mod : u + v);
                    a[i + j + len] = (u - v < 0 ? u - v + mod : u - v);
                }

        if(invert)
        {
            reverse(a.begin() + 1, a.end());
            int inv_n = power(n, mod - 2);
            for(int &x : a)
                x = 1LL * x * inv_n % mod;
        }
    }

    static vector<int> multiply(vector<int> a, vector<int> b)
    {
        if(a.empty() or b.empty())
            return {};

        int need = a.size() + b.size() - 1;
        int n = 1;
        while(n < need)
            n <<= 1;

        a.resize(n), b.resize(n);
        ntt(a, false), ntt(b, false);
        for(int i = 0; i < n; i ++)
            a[i] = 1LL * a[i] * b[i] % mod;
        ntt(a, true);

        a.resize(need);
        return a;
    }
};

/*
    info:
        * EXACT product (no mod) of non negative polynomials, via two primes + crt
        * correct iff every true coefficient is < 998244353 * 1004535809 ~ 1.0028e18
        * for a product under some other mod (say 1e9 + 7) the true coefficients reach
          n * mod^2 ~ 1e23, so that needs a third prime (469762049) and __int128
*/
vector<long long> exact_multiply_chan(const vector<long long> &a, const vector<long long> &b)
{
    const long long m1 = 998244353, m2 = 1004535809;
    vector<int> a1, a2, b1, b2;
    for(auto x : a)
        a1.push_back(x % m1), a2.push_back(x % m2);
    for(auto x : b)
        b1.push_back(x % m1), b2.push_back(x % m2);
    auto c1 = ntt_chan<998244353, 3>::multiply(a1, b1);
    auto c2 = ntt_chan<1004535809, 3>::multiply(a2, b2);

    long long inv = ntt_chan<1004535809, 3>::power(m1, m2 - 2);
    vector<long long> c(c1.size());
    for(int i = 0; i < (int)c.size(); i ++)
        c[i] = c1[i] + m1 * ((c2[i] - c1[i] + m2) % m2 * inv % m2);
    return c;
}
