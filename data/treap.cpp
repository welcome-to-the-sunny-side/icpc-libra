template <typename info, typename tag>
class treap_chan
{
    /*
        tc: O(log(n)) expected per operation
        info:
            * implicit treap : a sequence indexed by position (0 indexed, ranges are inclusive [l, r])
            * info / tag are the same classes as for segtree_chan, info() must be the identity
            * tags are applied as apply_to(x, 0, len - 1) : only the LENGTH of the range is right, not its position
            * node 0 is null, nodes live in t, root is the main sequence
            * split / merge are public : cut a range out into its own treap id and merge it back anywhere
            * ragg = aggregate read right to left, needed only for reverse with a non commutative unite
              (delete ragg everywhere if unite is commutative or reverse is not used)
    */
public:
    struct node
    {
        int l = 0, r = 0, sz = 0;
        uint32_t pri = 0;
        bool rev = false;
        info val, agg, ragg;
        tag lz;
    };
    vector<node> t;
    int root = 0;
    mt19937 rng;

    treap_chan() : t(1), rng(chrono::steady_clock::now().time_since_epoch().count()) {};
    treap_chan(const vector<info> &a) : treap_chan()
    {
        for(auto &x : a)
            root = merge(root, make(x));
    }

    int make(const info &x)
    {
        t.emplace_back();
        t.back().sz = 1, t.back().pri = rng();
        t.back().val = t.back().agg = t.back().ragg = x;
        return (int)t.size() - 1;
    }
    void pull(int v)
    {
        int l = t[v].l, r = t[v].r;
        t[v].sz = t[l].sz + 1 + t[r].sz;
        t[v].agg = t[l].agg.unite(t[v].val).unite(t[r].agg);
        t[v].ragg = t[r].ragg.unite(t[v].val).unite(t[l].ragg);
    }
    void apply(int v, const tag &x)
    {
        if(v == 0)
            return;
        x.apply_to(t[v].val, 0, 0);
        x.apply_to(t[v].agg, 0, t[v].sz - 1);
        x.apply_to(t[v].ragg, 0, t[v].sz - 1);
        x.apply_to(t[v].lz);
    }
    void flip(int v)
    {
        if(v == 0)
            return;
        swap(t[v].l, t[v].r);
        swap(t[v].agg, t[v].ragg);
        t[v].rev ^= 1;
    }
    void push(int v)
    {
        if(t[v].rev)
        {
            flip(t[v].l), flip(t[v].r);
            t[v].rev = false;
        }
        if(!t[v].lz.empty())
        {
            apply(t[v].l, t[v].lz), apply(t[v].r, t[v].lz);
            t[v].lz = tag();
        }
    }

    // a = first k elements of v, b = the rest
    void split(int v, int k, int &a, int &b)
    {
        if(v == 0)
        {
            a = b = 0;
            return;
        }
        push(v);
        if(t[t[v].l].sz >= k)
        {
            split(t[v].l, k, a, t[v].l);
            b = v;
        }
        else
        {
            split(t[v].r, k - t[t[v].l].sz - 1, t[v].r, b);
            a = v;
        }
        pull(v);
    }
    // everything in a comes before everything in b
    int merge(int a, int b)
    {
        if(a == 0 or b == 0)
            return a + b;
        if(t[a].pri > t[b].pri)
        {
            push(a);
            t[a].r = merge(t[a].r, b);
            pull(a);
            return a;
        }
        push(b);
        t[b].l = merge(a, t[b].l);
        pull(b);
        return b;
    }

    // cuts [l, r] out of root, calls op(id of that treap), puts it back
    template<typename O>
    void process(int l, int r, O op)
    {
        int a, b, c;
        split(root, r + 1, b, c);
        split(b, l, a, b);
        op(b);
        root = merge(merge(a, b), c);
    }

    int size()
    {
        return t[root].sz;
    }
    // x becomes the element at position p (old elements at >= p shift right)
    void insert(int p, const info &x)
    {
        int a, b;
        split(root, p, a, b);
        root = merge(merge(a, make(x)), b);
    }
    void erase(int l, int r)
    {
        int a, b, c;
        split(root, r + 1, b, c);
        split(b, l, a, b);
        root = merge(a, c);
    }
    void modify(int l, int r, const tag &x)
    {
        process(l, r, [&](int v) { apply(v, x); });
    }
    void reverse(int l, int r)
    {
        process(l, r, [&](int v) { flip(v); });
    }
    info query(int l, int r)
    {
        info res;
        process(l, r, [&](int v) { res = t[v].agg; });
        return res;
    }
};
