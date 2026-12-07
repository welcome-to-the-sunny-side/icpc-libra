class two_sat_chan
{
    /*
        tc: O(n + m)

        info:
            requires condenser_chan
            n variables, 0-indexed
            node 2 * i + 1 is (x_i = true), node 2 * i is (x_i = false)
            add_or(a, va, b, vb): adds clause (x_a == va) or (x_b == vb)
            set(a, va): forces x_a == va
            implication (x_a == va) => (x_b == vb): add_or(a, !va, b, vb)
            solve() returns false if impossible, else fills val
                * x is true <=> scc of x is LATER than scc of !x in the top order
    */
public:
    int n;
    vector<vector<int>> adj;
    vector<bool> val;

    two_sat_chan(int n) : n(n), adj(2 * n), val(n) {};

    void add_or(int a, bool va, int b, bool vb)
    {
        adj[2 * a + !va].push_back(2 * b + vb);
        adj[2 * b + !vb].push_back(2 * a + va);
    }

    void set(int a, bool va)
    {
        add_or(a, va, a, va);
    }

    bool solve()
    {
        condenser_chan g(2 * n, adj);
        g.condense();
        for(int i = 0; i < n; i ++)
        {
            if(g.comp[2 * i] == g.comp[2 * i + 1])
                return false;
            val[i] = (g.comp[2 * i + 1] > g.comp[2 * i]);
        }
        return true;
    }
};
