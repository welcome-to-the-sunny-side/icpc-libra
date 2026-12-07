class mcmf_chan
{
    /*
        tc: O(F E log(V)), F = flow sent (+ O(VE) once if neg = true)
        mc: O(V + E)

        info:
            0-indexed, directed edges
            add(u, v, c, w) returns the edge id (c = capacity, w = cost per unit)
            min_cost_flow(s, t, lim) returns {flow, cost}:
                * flow = min(lim, max flow), cost = min cost to send that much
            flow through edge id = e[id ^ 1].c
            negative costs: pass neg = true (negative cycles are NOT allowed)
            max cost: negate the costs
            min cost over ANY amount of flow:
                * break when pot[t] - pot[s] >= 0 (marked below)
    */
public:
    struct edge
    {
        int to;
        long long c, w;
    };
    static constexpr long long inf = 4e18;

    int n;
    bool neg;
    vector<edge> e;
    vector<vector<int>> adj;
    vector<long long> pot, dis;
    vector<int> pre;

    mcmf_chan(int n, bool neg = false) : 
        n(n), neg(neg), adj(n), pot(n), dis(n), pre(n) {};

    int add(int u, int v, long long c, long long w)
    {
        adj[u].push_back(e.size());
        e.push_back({v, c, w});
        adj[v].push_back(e.size());
        e.push_back({u, 0, -w});
        return (int)e.size() - 2;
    }

    void bellman_ford(int s)
    {
        fill(pot.begin(), pot.end(), inf);
        pot[s] = 0;
        bool changed = true;
        for(int r = 0; r < n and changed; r ++)
        {
            changed = false;
            for(int u = 0; u < n; u ++)
                if(pot[u] < inf)
                    for(auto id : adj[u])
                        if(e[id].c > 0 and pot[u] + e[id].w < pot[e[id].to])
                            pot[e[id].to] = pot[u] + e[id].w, changed = true;
        }
        for(auto &x : pot)
            if(x == inf)
                x = 0;
    }

    bool dijkstra(int s, int t)
    {
        fill(dis.begin(), dis.end(), inf);
        dis[s] = 0;
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.push({0, s});
        while(!pq.empty())
        {
            auto [d, u] = pq.top();
            pq.pop();
            if(d != dis[u])
                continue;
            for(auto id : adj[u])
            {
                int v = e[id].to;
                long long nd = d + e[id].w + pot[u] - pot[v];
                if(e[id].c > 0 and nd < dis[v])
                    dis[v] = nd, pre[v] = id, pq.push({nd, v});
            }
        }
        return dis[t] != inf;
    }

    pair<long long, long long> min_cost_flow(int s, int t, long long lim = inf)
    {
        if(neg)
            bellman_ford(s);

        long long flow = 0, cost = 0;
        while(flow < lim and dijkstra(s, t))
        {
            for(int u = 0; u < n; u ++)
                if(dis[u] < inf)
                    pot[u] += dis[u];
                
            // v UNCOMMENT IF YOU WANT ANY-FLOW 
            // if(pot[t] - pot[s] >= 0) break;

            long long f = lim - flow;
            for(int u = t; u != s; u = e[pre[u] ^ 1].to)
                f = min(f, e[pre[u]].c);
            for(int u = t; u != s; u = e[pre[u] ^ 1].to)
                e[pre[u]].c -= f, e[pre[u] ^ 1].c += f;
            flow += f, cost += f * (pot[t] - pot[s]);
        }
        return {flow, cost};
    }
};
