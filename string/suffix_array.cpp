/*
    tc: O(n + alph)
    mc: O(n + alph)

    info:
        sa-is, 0-indexed
        all values of s must be in [0, alph) (compress / subtract 'a' first)
        returns sa: sa[i] = start of the i'th smallest suffix
*/
vector<int> suffix_array_chan(const vector<int> &s, int alph)
{
    int n = s.size();
    if(n <= 1)
        return vector<int>(n, 0);
    if(n == 2)
        return {(s[0] >= s[1]), (s[0] < s[1])};

    vector<int> sa(n);
    vector<bool> is_s(n, false);
    for(int i = n - 2; i >= 0; i --)
        is_s[i] = (s[i] < s[i + 1] or (s[i] == s[i + 1] and is_s[i + 1]));

    vector<int> head(alph + 1), tail(alph + 1), tmp(alph + 1);
    for(int i = 0; i < n; i ++)
        ++ head[s[i] + 1], tail[s[i]] += !is_s[i];
    partial_sum(head.begin(), head.end(), head.begin());
    for(int i = 0; i <= alph; i ++)
        tail[i] += head[i];

    auto induce = [&](const vector<int> &lms) -> void
    {
        fill(sa.begin(), sa.end(), -1);
        tmp = tail;
        for(auto i : lms)
            sa[tmp[s[i]] ++] = i;

        tmp = head;
        sa[tmp[s[n - 1]] ++] = n - 1;
        for(int i = 0; i < n; i ++)
        {
            int j = sa[i];
            if(j > 0 and !is_s[j - 1])
                sa[tmp[s[j - 1]] ++] = j - 1;
        }

        tmp = head;
        for(int i = n - 1; i >= 0; i --)
        {
            int j = sa[i];
            if(j > 0 and is_s[j - 1])
                sa[-- tmp[s[j - 1] + 1]] = j - 1;
        }
    };

    vector<int> lms_idx(n, -1), lms;
    for(int i = 1; i < n; i ++)
        if(is_s[i] and !is_s[i - 1])
            lms_idx[i] = lms.size(), lms.push_back(i);
    induce(lms);

    if(!lms.empty())
    {
        int k = lms.size();
        vector<int> s2(k), sorted_lms;
        for(auto i : sa)
            if(lms_idx[i] != -1)
                sorted_lms.push_back(i);

        // end of the lms substring starting at lms position a
        auto en = [&](int a) -> int
        {
            return (lms_idx[a] + 1 == k ? n : lms[lms_idx[a] + 1]);
        };

        int alph2 = 0;
        for(int i = 1; i < k; i ++)
        {
            int a = sorted_lms[i - 1], b = sorted_lms[i];
            alph2 += !equal(s.begin() + a, s.begin() + en(a), s.begin() + b, s.begin() + en(b));
            s2[lms_idx[b]] = alph2;
        }

        auto sa2 = suffix_array_chan(s2, alph2 + 1);
        for(int i = 0; i < k; i ++)
            sorted_lms[i] = lms[sa2[i]];
        induce(sorted_lms);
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
