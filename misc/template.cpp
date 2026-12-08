// g++ -std=c++17 -O2 -Wall -Wextra -Wshadow a.cpp -o a
// debug : add -g -D_GLIBCXX_DEBUG -fsanitize=address,undefined -Dnatural_selection
#include <bits/stdc++.h>
using namespace std;

#ifdef natural_selection
#define debug(x) cerr << #x << " = " << (x) << endl
#else
#define debug(...)
#define endl "\n"
#endif

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
// uniform integer in [l, r]
int64_t rnd(int64_t l, int64_t r)
{
    return uniform_int_distribution<int64_t>(l, r)(rng);
}

// shuffle(a.begin(), a.end(), rng) for random perm

signed main()
{
    ios_base::sync_with_stdio(false), cin.tie(NULL);
    int t = 1;
    cin >> t;
    while(t --)
    {

    }
}
