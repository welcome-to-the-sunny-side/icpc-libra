/*
    tc: O(n * m * min(n, m))
    info:
        * solves n equations in m unknowns modulo a PRIME
        * equation i is : a[i][0] * x[0] + ... + a[i][m - 1] * x[m - 1] = a[i][m]
          (each row has m + 1 entries, the last one is the right hand side, all in [0, mod))
        * returns -1 if there is no solution
        * otherwise returns k such that there are exactly mod^k solutions (k = 0 : unique), and x = one of them
        * xor systems (mod 2) : make each row a bitset, the inner j loop becomes a[i] ^= a[r], O(n * m * m / 64)
*/
int gauss_chan(vector<vector<int64_t>> a, vector<int64_t> &x, int64_t mod)
{
    auto power = [&](int64_t b, int64_t e) -> int64_t
    {
        int64_t r = 1;
        for(; e > 0; e >>= 1, b = b * b % mod)
            if(e & 1)
                r = r * b % mod;
        return r;
    };

    int n = a.size(), m = (int)a[0].size() - 1;
    vector<int> piv(m, -1);
    int r = 0;
    for(int c = 0; c < m and r < n; c ++)
    {
        int p = r;
        while(p < n and a[p][c] == 0)
            p ++;
        if(p == n)
            continue;
        swap(a[p], a[r]);

        int64_t inv = power(a[r][c], mod - 2);
        for(int j = c; j <= m; j ++)
            a[r][j] = a[r][j] * inv % mod;

        for(int i = 0; i < n; i ++)
            if(i != r and a[i][c] != 0)
            {
                int64_t f = a[i][c];
                for(int j = c; j <= m; j ++)
                    a[i][j] = ((a[i][j] - f * a[r][j]) % mod + mod) % mod;
            }

        piv[c] = r ++;
    }

    for(int i = r; i < n; i ++)
        if(a[i][m] != 0)
            return -1;

    x.assign(m, 0);
    for(int c = 0; c < m; c ++)
        if(piv[c] != -1)
            x[c] = a[piv[c]][m];
    return m - r;
}
