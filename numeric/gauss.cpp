/*
    tc: O(n * m * min(n, m))
    info:
        * solves n equations in m unknowns modulo a PRIME
        * equation i is : a[i][0] * x[0] + ... + a[i][m - 1] * x[m - 1] = a[i][m]
          (so each row has m + 1 entries, the last one is the right hand side, all in [0, mod))
        * returns -1 if there is no solution
        * otherwise returns the rank r, and x = one solution
        * the number of solutions is mod^(m - r), so the solution is unique iff r == m
        * determinant of a square matrix : product of the pivots before scaling, negated once per row swap, 0 if r < n
        * xor systems (mod 2) : make each row a bitset, "subtract row" becomes a[i] ^= a[r], O(n * m * m / 64)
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
    // piv[c] = the row used to eliminate column c, -1 if there is none (then x[c] is a free variable)
    vector<int> piv(m, -1);
    int r = 0;
    for(int c = 0; c < m and r < n; c ++)
    {
        // find a row at or below r that is non zero in column c, and bring it to row r
        int p = r;
        while(p < n and a[p][c] == 0)
            p ++;
        if(p == n)
            continue;
        swap(a[p], a[r]);

        // scale row r so that a[r][c] = 1
        int64_t inv = power(a[r][c], mod - 2);
        for(int j = c; j <= m; j ++)
            a[r][j] = a[r][j] * inv % mod;

        // subtract multiples of row r from every other row, so that column c is 0 everywhere else
        for(int i = 0; i < n; i ++)
            if(i != r and a[i][c] != 0)
            {
                int64_t f = a[i][c];
                for(int j = c; j <= m; j ++)
                    a[i][j] = ((a[i][j] - f * a[r][j]) % mod + mod) % mod;
            }

        piv[c] = r ++;
    }

    // rows [r, n) now have only zeros on the left, so they say 0 = a[i][m]
    for(int i = r; i < n; i ++)
        if(a[i][m] != 0)
            return -1;

    // row piv[c] now says x[c] + (some free variables) = a[piv[c]][m], take every free variable as 0
    x.assign(m, 0);
    for(int c = 0; c < m; c ++)
        if(piv[c] != -1)
            x[c] = a[piv[c]][m];
    return r;
}
