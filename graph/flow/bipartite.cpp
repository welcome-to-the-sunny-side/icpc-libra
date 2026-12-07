/*
    tc: O(E sqrt(V))
    info:
        requires dinic_chan
        n, m: size of left and right partitions (individually 0-indexed)
        adj: left to right edges ONLY
        returns l: l[u] = matched right node for u (l[u] = -1 => unmatched)
        MVC (size = size of max matching):
            (left u with f.lvl[u] == -1) + (right v with f.lvl[n + v] != -1)
        MIS is complement of MVC
*/
vector<int> bipartite_chan(int n, int m, const vector<vector<int>> &adj)
{
    int s = n + m, t = n + m + 1;
    dinic_chan f(n + m + 2);
    for(int u = 0; u < n; u ++)
        f.add(s, u, 1);
    for(int v = 0; v < m; v ++)
        f.add(n + v, t, 1);

    vector<vector<int>> id(n);
    for(int u = 0; u < n; u ++)
        for(auto v : adj[u])
            id[u].push_back(f.add(u, n + v, 1));
    f.max_flow(s, t);

    vector<int> l(n, -1);
    for(int u = 0; u < n; u ++)
        for(int i = 0; i < (int)adj[u].size(); i ++)
            if(f.e[id[u][i]].c == 0)
                l[u] = adj[u][i];
    return l;
}
