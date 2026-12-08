template<typename T>
class xor_basis_chan
{
    /*
        tc: O(d) per operation
        info:
            * T unsigned, d = number of bits
            * REDUCED : basis[i] is 0 or has msb i,
              and bit i is on in no other basis vector
            * sz = basis size, span has 2^sz values
            * insert(x) : true iff x was not in the span
            * x in span iff
              find_by_order(order_of_element(x)) == x
            * min of (x ^ span) : for i from high to low,
              if bit i of x is on, x ^= basis[i]
    */
public:
    int d, sz;
    vector<T> basis;

    xor_basis_chan() : xor_basis_chan(0) {};
    xor_basis_chan(int d) : d(d), sz(0), basis(d) {};

    bool insert(T x)
    {
        for(int i = d - 1; i >= 0; i --)
            if(((x >> i) & 1) and basis[i])
                x ^= basis[i];
        if(x == 0)
            return false;
        int p = d - 1;
        while(!((x >> p) & 1))
            p --;
        for(int i = p + 1; i < d; i ++)
            if((basis[i] >> p) & 1)
                basis[i] ^= x;
        basis[p] = x, ++ sz;
        return true;
    }

    // number of span elements < x (any x)
    T order_of_element(T x)
    {
        T cnt = 0, val = 0;
        int below = sz;
        for(int i = d - 1; i >= 0; i --)
        {
            bool xon = (x >> i) & 1, valon = (val >> i) & 1;
            if(basis[i])
            {
                below --;
                if(xon)
                    cnt += T(1) << below, val ^= basis[i];
            }
            else if(xon != valon)
            {
                if(xon)
                    cnt += T(1) << below;
                break;
            }
        }
        return cnt;
    }

    // idx-th smallest span element (0 indexed)
    T find_by_order(T idx)
    {
        T val = 0;
        for(int i = 0, k = 0; i < d; i ++)
            if(basis[i])
            {
                if((idx >> k) & 1)
                    val ^= basis[i];
                k ++;
            }
        return val;
    }

    // maximum span element
    T max()
    {
        T val = 0;
        for(int i = 0; i < d; i ++)
            val ^= basis[i];
        return val;
    }
};
