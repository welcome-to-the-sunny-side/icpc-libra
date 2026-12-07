template<typename T, typename Q, typename D>
class offline_deletion_chan
{
    /*
        tc: O(q log(q)) insert/rollback calls on ds
        info:
            * outline only: segment tree over time, adapt to the problem
            * time points are 1 INDEXED: [1, n]
            * T = element type, Q = answer type, D = ds with insert(T), query(), rollback()
            * rollback() must undo the most recent insert()
            * put(L, R, x) : x is alive during times [L, R]
            * after compute(), ans[t] = ds.query() with exactly the elements alive at time t
    */
public:
    int n;
    vector<Q> ans;
    vector<vector<T>> store;
    D ds;

    offline_deletion_chan(int n) : 
    n(n), ans(4 * n + 5), store(4 * n + 5) {};

    //put(L, R, life) puts element "life" into segment [L, R]
    void put(int L, int R, T life)
    {
        auto rec = [&](int v, int l, int r, auto &&rec) -> void
        {
            if(l > r or r < L or R < l)
                return;

            if(L <= l and r <= R)
            {
                store[v].push_back(life);
                return;
            }
            
            int mid = (l + r)/2;
            rec(v * 2, l, mid, rec);
            rec(v * 2 + 1, mid + 1, r, rec);
        };
        rec(1, 1, n, rec);
    }

    void compute()
    {
        auto dfs = [&](int v, int l, int r, auto &&dfs) -> void
        {
            if(l > r)
                return;

            for(auto point : store[v])
                ds.insert(point);

            if(l == r)
                ans[l] = ds.query();
            else
            {
                int mid = (l + r)/2;
                dfs(v * 2, l, mid, dfs);
                dfs(v * 2 + 1, mid + 1, r, dfs);
            }
            
            for(auto point : store[v])
                ds.rollback();
        };
        dfs(1, 1, n, dfs);
    }
};
