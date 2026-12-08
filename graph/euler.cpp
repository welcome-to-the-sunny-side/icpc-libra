/*
    tc: O(n + m)

    info:
        0-indexed, pass edge list with all node indices in [0, n)
        handles self-loops and multi-edges, isolated nodes are ignored
        returns {node list, edge index list} of an euler path
            * edge[k] of the result joins node[k] and node[k + 1]
            * it is a cycle <=> first node == last node
        returns empty lists if no path exists (or m = 0)
    n&s conditions (given all edges must lie in one connected component):
        undirected:
            * cycle: all degrees even
            * path: exactly 2 odd degree nodes (the endpoints)
        directed:
            * cycle: in[u] == out[u] for all u
            * path: out - in == 1 for the start, in - out == 1 for the end,
              in == out for the rest
*/
array<vector<int>, 2> euler_chan(int n, const vector<array<int, 2>> &edge, bool directed)
{
    int m = edge.size();
    vector<int> deg(n);
    vector<vector<array<int, 2>>> adj(n);
    for(int i = 0; i < m; i ++)
    {
        auto [u, v] = edge[i];
        adj[u].push_back({v, i});
        if(directed)
            ++ deg[u], -- deg[v];
        else
            ++ deg[u], ++ deg[v], adj[v].push_back({u, i});
    }

    int st = -1, bad = 0;
    for(int u = 0; u < n; u ++)
    {
        if(st == -1 and !adj[u].empty())
            st = u;
        if(directed ? deg[u] != 0 : deg[u] % 2)
            bad += (directed and abs(deg[u]) > 1 ? 3 : 1);
    }
    for(int u = 0; u < n; u ++)
        if(directed ? deg[u] == 1 : deg[u] % 2)
            st = u;
    if(st == -1 or (bad != 0 and bad != 2))
        return {};

    array<vector<int>, 2> euler;
    vector<bool> seen(m);
    vector<array<int, 2>> stk = {{st, -1}};
    while(!stk.empty())
    {
        auto [u, id] = stk.back();
        while(!adj[u].empty() and seen[adj[u].back()[1]])
            adj[u].pop_back();

        if(adj[u].empty())
        {
            euler[0].push_back(u);
            if(id != -1)
                euler[1].push_back(id);
            stk.pop_back();
        }
        else
        {
            auto [v, i] = adj[u].back();
            adj[u].pop_back();
            seen[i] = true;
            stk.push_back({v, i});
        }
    }

    if((int)euler[1].size() != m)
        return {};
    reverse(euler[0].begin(), euler[0].end());
    reverse(euler[1].begin(), euler[1].end());
    return euler;
}
