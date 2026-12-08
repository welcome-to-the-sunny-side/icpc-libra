class sieve_chan
{
    /*
        tc: O(n) to build, O(log(x)) per factorize
        info:
            * linear sieve over [0, n]
            * lp[x] = smallest prime factor of x (lp[0] = lp[1] = 0)
            * pr = sorted list of primes <= n
            * phi[x] = euler totient, mu[x] = mobius
            * x is prime iff x >= 2 and lp[x] == x
            * factorize(x) returns {prime, exponent} pairs, primes increasing
    */
public:
    int n;
    vector<int> lp, pr, phi, mu;

    sieve_chan(int n) : n(n), lp(n + 1), phi(n + 1), mu(n + 1)
    {
        if(n >= 1)
            phi[1] = mu[1] = 1;
        for(int i = 2; i <= n; i ++)
        {
            if(lp[i] == 0)
            {
                lp[i] = i, phi[i] = i - 1, mu[i] = -1;
                pr.push_back(i);
            }
            for(int p : pr)
            {
                if(p > lp[i] or int64_t(1) * i * p > n)
                    break;
                lp[i * p] = p;
                if(p == lp[i])
                    phi[i * p] = phi[i] * p, mu[i * p] = 0;
                else
                    phi[i * p] = phi[i] * (p - 1), mu[i * p] = -mu[i];
            }
        }
    }

    vector<array<int, 2>> factorize(int x)
    {
        vector<array<int, 2>> f;
        while(x > 1)
        {
            int p = lp[x], c = 0;
            while(x % p == 0)
                x /= p, c ++;
            f.push_back({p, c});
        }
        return f;
    }
};
