/*
    tc: O(n * m * min(n, m))
    info:
        * solves a * x = b over a PRIME mod, a is n x m, pass it augmented : a[i][m] = b[i], entries in [0, mod)
        * returns -1 if there is no solution, otherwise the number of free variables (0 = unique solution)
        * x = one solution (free variables set to 0), there are mod^(free) solutions
        * rank = m - free
        * determinant : product of the pivots, negated once per row swap (and 0 if rank < n)
        * xor systems (mod 2) : keep each row as a bitset<M>, "row j -= f * row i" becomes a[j] ^= a[i], O(n * m * m / 64)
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
    vector<int> where(m, -1);
    for(int col = 0, row = 0; col < m and row < n; col ++)
    {
        int piv = row;
        while(piv < n and a[piv][col] == 0)
            piv ++;
        if(piv == n)
            continue;
        swap(a[piv], a[row]);
        where[col] = row;

        int64_t inv = power(a[row][col], mod - 2);
        for(int j = col; j <= m; j ++)
            a[row][j] = a[row][j] * inv % mod;
        for(int i = 0; i < n; i ++)
            if(i != row and a[i][col] != 0)
            {
                int64_t f = a[i][col];
                for(int j = col; j <= m; j ++)
                    a[i][j] = ((a[i][j] - f * a[row][j]) % mod + mod) % mod;
            }
        row ++;
    }

    x.assign(m, 0);
    int free = 0;
    for(int j = 0; j < m; j ++)
    {
        if(where[j] == -1)
            free ++;
        else
            x[j] = a[where[j]][m];
    }
    for(int i = 0; i < n; i ++)
    {
        int64_t s = 0;
        for(int j = 0; j < m; j ++)
            s = (s + a[i][j] * x[j]) % mod;
        if(s != a[i][m])
            return -1;
    }
    return free;
}
