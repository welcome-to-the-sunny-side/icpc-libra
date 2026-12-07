template <typename I, typename T, template<typename, typename> typename S, const bool on_edge>
class heavy_light_chan : public hld_chan
{
    /*
        info:
            requires hld_chan
        vars:
            I: Info struct of segment tree
            T: Lazy Tag struct of segment tree
            S: segment tree class (S must support S<I, T>)
            on_edge = true => values on edges. Internally, value of edge is stored at lower node.
        warning:
            handle segtree initialization correctly
            monoid operations must be commutative here
    */
public:
    S<I, T> tree;

    heavy_light_chan(int n, int r, vector<vector<int>> adj) :
        hld_chan(n, r, adj), tree(n + 1) {};

    template <typename O>
    void process_path(int u, int v, O op)
    {
        for (; root[u] != root[v]; v = par[root[v]])
        {
            if (dep[root[u]] > dep[root[v]])
                swap(u, v);
            op(pos[root[v]], pos[v]);
        }
        if (dep[u] > dep[v])
            swap(u, v);
        
        if(!on_edge)
            op(pos[u], pos[v]);
        else if(u != v)
            op(pos[u] + 1, pos[v]);
    }
    
    void set(int v, const I &info)
    {
        tree.set(pos[v], info);
    }
    void modify_path(int u, int v, const T &tag)
    {
        process_path(u, v, [this, &tag](int l, int r)  {tree.modify(l, r, tag);});
    }
    void modify_subtree(int u, const T &tag)
    {
        if(!on_edge)
            tree.modify(pos[u], out[u] - 1, tag);
        else if(pos[u] < out[u] - 1)
            tree.modify(pos[u] + 1, out[u] - 1, tag);
    }

    I get(int v)
    {
        return tree.get(pos[v]);
    }
    I query_path(int u, int v)
    {
        I res = I();
        process_path(u, v, [this, &res](int l, int r)    {res = res.unite(tree.query(l, r));});
        return res;
    }
    I query_subtree(int u)
    {
        if(on_edge)
            return (pos[u] < out[u] - 1 ? tree.query(pos[u] + 1, out[u] - 1) : I());   
        return tree.query(pos[u], out[u] - 1);
    }
};
