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

signed main()
{
    ios_base::sync_with_stdio(false), cin.tie(NULL);
    int t = 1;
    cin >> t;
    while(t --)
    {

    }
}
