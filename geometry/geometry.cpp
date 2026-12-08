/*
    info:
        * INTEGER geometry only, everything is exact
        * cross_chan(a, b, c) > 0 : c is to the left of the directed line a -> b (a, b, c make a left turn), = 0 : collinear
        * convex_hull_chan : hull in counter clockwise order, starting at the lowest of the leftmost points, no collinear points
          (change <= 0 to < 0 to keep collinear points, then duplicates must be removed first, which it already does)
        * area2_chan : TWICE the signed area (positive iff counter clockwise)
        * intersect_chan : do the closed segments ab and cd share at least one point
        * in_polygon_chan : 0 = outside, 1 = on the boundary, 2 = strictly inside, any simple polygon, either orientation, O(n)
        * polar_less_chan : comparator for sorting directions by angle in [0, 2 * pi), neither point may be (0, 0)
        * lattice points on segment ab (inclusive) : gcd(|dx|, |dy|) + 1
        * pick : area = inside + boundary / 2 - 1 (lattice polygon)
    warning:
        * |coordinates| <= 1e9, or the cross products overflow
*/
struct point_chan
{
    int64_t x = 0, y = 0;
    point_chan operator+(const point_chan &o) const
    {
        return {x + o.x, y + o.y};
    }
    point_chan operator-(const point_chan &o) const
    {
        return {x - o.x, y - o.y};
    }
    int64_t cross(const point_chan &o) const
    {
        return x * o.y - y * o.x;
    }
    int64_t dot(const point_chan &o) const
    {
        return x * o.x + y * o.y;
    }
    bool operator<(const point_chan &o) const
    {
        return x != o.x ? x < o.x : y < o.y;
    }
    bool operator==(const point_chan &o) const
    {
        return x == o.x and y == o.y;
    }
};
int64_t cross_chan(const point_chan &a, const point_chan &b, const point_chan &c)
{
    return (b - a).cross(c - a);
}
vector<point_chan> convex_hull_chan(vector<point_chan> p)
{
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size(), k = 0;
    if(n <= 2)
        return p;
    vector<point_chan> h(2 * n);
    for(int i = 0; i < n; i ++)
    {
        while(k >= 2 and cross_chan(h[k - 2], h[k - 1], p[i]) <= 0)
            k --;
        h[k ++] = p[i];
    }
    for(int i = n - 2, t = k + 1; i >= 0; i --)
    {
        while(k >= t and cross_chan(h[k - 2], h[k - 1], p[i]) <= 0)
            k --;
        h[k ++] = p[i];
    }
    h.resize(k - 1);
    return h;
}
int64_t area2_chan(const vector<point_chan> &p)
{
    int64_t s = 0;
    for(int i = 0; i < (int)p.size(); i ++)
        s += p[i].cross(p[(i + 1) % p.size()]);
    return s;
}
bool on_segment_chan(const point_chan &a, const point_chan &b, const point_chan &p)
{
    return cross_chan(a, b, p) == 0 and (a - p).dot(b - p) <= 0;
}
bool intersect_chan(const point_chan &a, const point_chan &b, const point_chan &c, const point_chan &d)
{
    auto sgn = [](int64_t v) { return (v > 0) - (v < 0); };
    int d1 = sgn(cross_chan(a, b, c)), d2 = sgn(cross_chan(a, b, d));
    int d3 = sgn(cross_chan(c, d, a)), d4 = sgn(cross_chan(c, d, b));
    if(d1 * d2 < 0 and d3 * d4 < 0)
        return true;
    return on_segment_chan(a, b, c) or on_segment_chan(a, b, d) or on_segment_chan(c, d, a) or on_segment_chan(c, d, b);
}
int in_polygon_chan(const vector<point_chan> &p, const point_chan &q)
{
    bool in = false;
    for(int i = 0; i < (int)p.size(); i ++)
    {
        point_chan a = p[i], b = p[(i + 1) % p.size()];
        if(on_segment_chan(a, b, q))
            return 1;
        if(a.y > b.y)
            swap(a, b);
        if(a.y <= q.y and q.y < b.y and cross_chan(a, b, q) > 0)
            in ^= 1;
    }
    return in ? 2 : 0;
}
bool polar_less_chan(const point_chan &a, const point_chan &b)
{
    bool ha = a.y < 0 or (a.y == 0 and a.x < 0), hb = b.y < 0 or (b.y == 0 and b.x < 0);
    if(ha != hb)
        return ha < hb;
    return a.cross(b) > 0;
}
