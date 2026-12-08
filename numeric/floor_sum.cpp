// sum of floor((a * i + b) / m) over i in [0, n)
// needs n >= 0, m >= 1, a >= 0, b >= 0, and a * n + b must fit in int64_t
// O(log(m))
int64_t floor_sum_chan(int64_t n, int64_t m, int64_t a, int64_t b)
{
    int64_t ans = 0;
    while(true)
    {
        if(a >= m)
            ans += (n % 2 ? (n - 1) / 2 * n : n / 2 * (n - 1)) * (a / m), a %= m;
        if(b >= m)
            ans += n * (b / m), b %= m;
        int64_t y = a * n + b;
        if(y < m)
            break;
        n = y / m, b = y % m;
        swap(m, a);
    }
    return ans;
}
