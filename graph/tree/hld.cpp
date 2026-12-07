class hld_chan
{
    /*
        tc: O(n) build, O(log(n)) per lca / kth_ancestor / dist
        mc: O(n)

        info:
            0-indexed, r = tree root
            range [pos[u], out[u]) represents subtree of u
            root[u] = top node of the heavy path containing u
            ord[i] = node with pos = i
            kth_ancestor(u, k) returns -1 if k > dep[u]
    */
public:
    int n, r;
    vector<int> par, heavy, dep, root, pos, out, ord;

    hld_chan(int n, int r, vector<vector<int>> adj) :
        n(n), r(r), par(n, -1), heavy(n, -1), dep(n), root(n), pos(n), out(n), ord(n)
    {
        assert(r < n);

        auto dfs_sz = [&](int u, auto &&dfs) -> int
        {
            int ss = 1, m = 0;
            for(auto &v : adj[u])
                if(v != par[u])
                {
                    par[v] = u, dep[v] = dep[u] + 1;
                    int s = dfs(v, dfs);
                    ss += s;
                    if(s > m)
                        heavy[u] = v, m = s, swap(adj[u][0], v);
                }
            return ss;
        };
        int timer = 0;
        auto dfs_hld = [&](int u, auto &&dfs) -> void
        {
            ord[timer] = u, pos[u] = timer ++;
            for(auto v : adj[u])
                if(v != par[u])
                    root[v] = (heavy[u] == v ? root[u] : v), dfs(v, dfs);
            out[u] = timer;
        };
        par[r] = -1, dep[r] = 0, root[r] = r;
        dfs_sz(r, dfs_sz), dfs_hld(r, dfs_hld);
    };

    int lca(int u, int v)
    {
        for (; root[u] != root[v]; v = par[root[v]])
            if (dep[root[u]] > dep[root[v]])
                swap(u, v);
        return (dep[u] < dep[v] ? u : v);
    }

    int dist(int u, int v)
    {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }

    int kth_ancestor(int u, int k)
    {
        if(k > dep[u])
            return -1;
        for (; k > dep[u] - dep[root[u]]; u = par[root[u]])
            k -= dep[u] - dep[root[u]] + 1;
        return ord[pos[u] - k];
    }
};
