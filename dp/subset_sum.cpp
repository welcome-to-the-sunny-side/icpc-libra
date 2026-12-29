/*
    tc: O(n + S), S = sum of a
    mc: O(n + S)
    info:
        * dp[x] = smallest i such that some subset of the first i elements of a sums to x
        * dp[x] = INF if no subset sums to x, dp has size S + 1
        * a subset with sum x (dp[x] != INF), as indices into a:
            while(x) { int i = dp[x] - 1; res.push_back(i); x -= a[i]; }
    warning:
        * needs a[i] >= 0, and S must fit in an int
*/
vector<int> subset_sum_chan(const vector<int> &a)
{
    const int INF = 1e9;
    int n = a.size(), s = accumulate(a.begin(), a.end(), 0);
    vector<int> dp(s + 1, INF), old = {0}, nw;
    dp[0] = 0;
    int sum = 0, b = 0;
    for(int i = 1; i <= n; i ++)
    {
        int c = a[i - 1];
        if(c == 0)
            continue;
        nw.clear();
        for(auto p : old)
            for(int x : {p + b, sum + c - p})
                for(; x >= c and x <= s and dp[x] == INF and dp[x - c] < i; x += b)
                    dp[x] = i, nw.push_back(x);
        swap(old, nw);
        sum += c, b = c;
    }
    return dp;
}
