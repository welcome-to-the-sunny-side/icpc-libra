class connectivity_chan
{
    /*
        tc: O(n + m)
        mc: O(n + m)

        info:
            0-indexed, undirected, multi-edges and disconnected graphs are fine
            bridge -> all bridges (u, v), u is the parent of v in the dfs tree
            ecc[u] -> 2-edge-connected component of u, c -> number of them
                * bridge tree: for every bridge (u, v), join ecc[u] and ecc[v]
            cut[u] -> is u an articulation point
            b -> number of blocks (BCCs)
            bct -> block cut tree (a forest if the graph is disconnected):
                * nodes [0, n) are the original nodes, nodes [n, n + b) are the blocks
                * every block is adjacent to all the nodes in it
                * u is an articulation point <=> bct[u].size() > 1
                * a bridge is a block with exactly 2 nodes (only if there are no multi-edges)
                * an isolated node is in no block
    */
public:
    int n, c, b;
    vector<vector<int>> adj, bct;
    vector<int> tin, low, ecc;
    vector<bool> cut;
    vector<pair<int, int>> bridge;

    connectivity_chan(const vector<vector<int>> &adj) :
        n(adj.size()), c(0), b(0), adj(adj), bct(n), tin(n, -1), low(n), ecc(n), cut(n)
    {
        int timer = 0;
        vector<int> stk, estk;

        auto dfs = [&](int u, int p, auto &&dfs) -> void
        {
            tin[u] = low[u] = timer ++;
            stk.push_back(u), estk.push_back(u);

            bool skipped = false;
            for(auto v : this->adj[u])
            {
                if(v == p and !skipped)
                {
                    skipped = true;
                    continue;
                }
                if(tin[v] != -1)
                {
                    low[u] = min(low[u], tin[v]);
                    continue;
                }

                dfs(v, u, dfs);
                low[u] = min(low[u], low[v]);

                if(low[v] > tin[u])
                    bridge.emplace_back(u, v);
                if(low[v] >= tin[u])
                {
                    bct.push_back({u});
                    bct[u].push_back(n + b);
                    while(true)
                    {
                        int x = stk.back();
                        stk.pop_back();
                        bct[n + b].push_back(x);
                        bct[x].push_back(n + b);
                        if(x == v)
                            break;
                    }
                    ++ b;
                }
            }

            if(low[u] == tin[u])
            {
                while(true)
                {
                    int x = estk.back();
                    estk.pop_back();
                    ecc[x] = c;
                    if(x == u)
                        break;
                }
                ++ c;
            }
        };

        for(int u = 0; u < n; u ++)
            if(tin[u] == -1)
                dfs(u, -1, dfs), stk.clear();

        for(int u = 0; u < n; u ++)
            cut[u] = (bct[u].size() > 1);
    };
};
