class dinic_chan
{
    /*
        tc: O(V^2 E)
            O(E sqrt(V)) when all edges have cap 1
        mc: O(V + E)

        info:
            0-indexed, directed edges
            add(u, v, c) returns the edge id
            undirected edge: add(u, v, c, c)
            After calling max_flow(s, t):
                * flow through edge id = e[id ^ 1].c (directed edges only)
                * lvl[u] != -1 <=> u is on the s side of a min cut
    */
public:
    struct edge
    {
        int to;
        long long c;
    };

    int n;
    vector<edge> e;
    vector<vector<int>> adj;
    vector<int> lvl, ptr;

    dinic_chan(int n) : n(n), adj(n), lvl(n), ptr(n) {};

    int add(int u, int v, long long c, long long rc = 0)
    {
        adj[u].push_back(e.size());
        e.push_back({v, c});
        adj[v].push_back(e.size());
        e.push_back({u, rc});
        return (int)e.size() - 2;
    }

    bool bfs(int s, int t)
    {
        fill(lvl.begin(), lvl.end(), -1);
        vector<int> q = {s};
        lvl[s] = 0;
        for(int i = 0; i < (int)q.size(); i ++)
        {
            int u = q[i];
            for(auto id : adj[u])
                if(e[id].c > 0 and lvl[e[id].to] == -1)
                    lvl[e[id].to] = lvl[u] + 1, q.push_back(e[id].to);
        }
        return lvl[t] != -1;
    }

    long long dfs(int u, int t, long long f)
    {
        if(u == t or f == 0)
            return f;
        long long pushed = 0;
        for(int &i = ptr[u]; i < (int)adj[u].size(); i ++)
        {
            int id = adj[u][i], v = e[id].to;
            if(e[id].c <= 0 or lvl[v] != lvl[u] + 1)
                continue;
            long long d = dfs(v, t, min(f - pushed, e[id].c));
            e[id].c -= d, e[id ^ 1].c += d, pushed += d;
            if(pushed == f)
                break;
        }
        return pushed;
    }

    long long max_flow(int s, int t)
    {
        long long flow = 0;
        while(bfs(s, t))
        {
            fill(ptr.begin(), ptr.end(), 0);
            flow += dfs(s, t, LLONG_MAX);
        }
        return flow;
    }
};
