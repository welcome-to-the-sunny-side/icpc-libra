/*
    tc: O(n log n + alph)
    mc: O(n + alph)

    info:
        prefix doubling, 0-indexed
        all values of s must be in [0, alph) (compress / subtract 'a' first)
        returns sa: sa[i] = start of the i'th smallest suffix
*/
vector<int> suffix_array_chan(const vector<int> &s, int alph)
{
    int n = s.size();
    vector<int> sa(n), rk = s, tmp(n), cnt(max(n, alph));
    iota(sa.begin(), sa.end(), 0);

    // each round sorts by the first k characters, then by the next k
    for(int k = 0; n > 0; k = max(1, 2 * k))
    {
        int p = 0;
        for(int i = n - k; i < n; i ++)
            tmp[p ++] = i;
        for(auto i : sa)
            if(i >= k)
                tmp[p ++] = i - k;

        fill(cnt.begin(), cnt.end(), 0);
        for(auto x : rk)
            cnt[x] ++;
        partial_sum(cnt.begin(), cnt.end(), cnt.begin());
        for(int i = n - 1; i >= 0; i --)
            sa[-- cnt[rk[tmp[i]]]] = tmp[i];

        tmp[sa[0]] = 0;
        for(int i = 1; i < n; i ++)
        {
            int a = sa[i - 1], b = sa[i];
            bool same = (rk[a] == rk[b] and max(a, b) + k < n and rk[a + k] == rk[b + k]);
            tmp[b] = tmp[a] + !same;
        }
        swap(rk, tmp);
        if(rk[sa[n - 1]] == n - 1)
            break;
    }
    return sa;
}

/*
    tc: O(n + alph)

    info:
        returns {suffix array, inverse suffix array, lcp}
        sa_inv[i] = rank of suffix i
        lcp[i] = lcp of suffixes sa[i] and sa[i + 1] (size n - 1)
        lcp of suffixes i, j (i != j) = min of lcp over [min rank, max rank)
*/
array<vector<int>, 3> suffix_everything_chan(const vector<int> &s, int alph)
{
    int n = s.size();
    vector<int> sa = suffix_array_chan(s, alph), sa_inv(n), lcp(max(0, n - 1));
    for(int i = 0; i < n; i ++)
        sa_inv[sa[i]] = i;

    int sz = 0;
    for(int i = 0; i < n; i ++)
    {
        if(sz > 0)
            sz --;
        if(sa_inv[i] == 0)
            continue;
        for(int j = sa[sa_inv[i] - 1]; max(i, j) + sz < n and s[i + sz] == s[j + sz];)
            sz ++;
        lcp[sa_inv[i] - 1] = sz;
    }
    return {sa, sa_inv, lcp};
}
