class cht_chan
{
    /*
        tc: O(log(n)) amortized per add, O(log(n)) per query
        info:
            * dynamic upper hull : add lines a * x + b in ANY order, query MAX of a * x + b at any x
            * for min : add(-a, -b) and negate the answer
            * exact (integer floor division, no doubles)
            * p = last x (inclusive) at which this line is the best one
        warning:
            * query on an empty hull is undefined
            * a * x + b and differences of b must fit in int64_t
    */
public:
    struct line
    {
        mutable int64_t a, b, p;
        bool operator<(const line &o) const
        {
            return a < o.a;
        }
        bool operator<(int64_t x) const
        {
            return p < x;
        }
    };
    static const int64_t inf = INT64_MAX;
    multiset<line, less<>> hull;

    // floor(a / b)
    int64_t div(int64_t a, int64_t b)
    {
        return a / b - ((a ^ b) < 0 and a % b);
    }
    // sets x->p, returns true if y is never the best once x is there
    bool isect(multiset<line, less<>>::iterator x, multiset<line, less<>>::iterator y)
    {
        if(y == hull.end())
        {
            x->p = inf;
            return false;
        }
        if(x->a == y->a)
            x->p = (x->b > y->b ? inf : -inf);
        else
            x->p = div(y->b - x->b, x->a - y->a);
        return x->p >= y->p;
    }
    void add(int64_t a, int64_t b)
    {
        auto z = hull.insert({a, b, 0}), y = z ++, x = y;
        while(isect(y, z))
            z = hull.erase(z);
        if(x != hull.begin() and isect(-- x, y))
            isect(x, y = hull.erase(y));
        while((y = x) != hull.begin() and (-- x)->p >= y->p)
            isect(x, hull.erase(y));
    }
    int64_t query(int64_t x)
    {
        auto l = *hull.lower_bound(x);
        return l.a * x + l.b;
    }
};
