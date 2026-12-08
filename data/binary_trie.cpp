class binary_trie_chan
{
    /*
        tc: O(B) per operation
        mc: O(B * number of add calls)
        info:
            * multiset of values in [0, 2^B), stored as a trie from the highest bit down
            * node 0 is null (cnt[0] = 0 always), node 1 is the root, cnt[1] = size
            * cnt[v] = number of stored values passing through v
            * erasing only decrements counts, so always test cnt[child], never child != 0
            * min of (x ^ y) = kth(x, 0), max of (x ^ y) = kth(x, cnt[1] - 1)
            * x = 0 gives the plain order statistics (count of y < k, kth smallest y)
        warning:
            * add(x, -1) assumes x is present
            * kth assumes k < cnt[1]
    */
public:
    int B;
    vector<array<int, 2>> nxt;
    vector<int> cnt;

    binary_trie_chan(int B = 64) : B(B), nxt(2, {0, 0}), cnt(2, 0) {};

    // d = +1 to insert x, d = -1 to erase one copy of x
    void add(uint64_t x, int d)
    {
        int v = 1;
        cnt[v] += d;
        for(int i = B - 1; i >= 0; i --)
        {
            int f = (x >> i) & 1;
            if(nxt[v][f] == 0)
            {
                nxt[v][f] = nxt.size();
                nxt.push_back({0, 0});
                cnt.push_back(0);
            }
            v = nxt[v][f];
            cnt[v] += d;
        }
    }

    // number of stored y with (x ^ y) < k
    int count_less(uint64_t x, uint64_t k)
    {
        if(B < 64 and (k >> B))
            return cnt[1];
        int v = 1, r = 0;
        for(int i = B - 1; i >= 0; i --)
        {
            int fx = (x >> i) & 1, fk = (k >> i) & 1;
            if(fk)
                r += cnt[nxt[v][fx]];
            v = nxt[v][fx ^ fk];
        }
        return r;
    }

    // k-th smallest (0-indexed) value of (x ^ y) over stored y
    uint64_t kth(uint64_t x, int k)
    {
        int v = 1;
        uint64_t r = 0;
        for(int i = B - 1; i >= 0; i --)
        {
            int f = (x >> i) & 1;
            if(k >= cnt[nxt[v][f]])
            {
                k -= cnt[nxt[v][f]];
                f ^= 1;
                r |= uint64_t(1) << i;
            }
            v = nxt[v][f];
        }
        return r;
    }
};
