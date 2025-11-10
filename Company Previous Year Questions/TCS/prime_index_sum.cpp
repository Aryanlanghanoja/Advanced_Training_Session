#include <bits/stdc++.h>
using namespace std;

bool is_prime(int n)
{
    if (n < 2)
    {
        return false;
    }

    if (n < 4)
    {
        return true;
    }

    if (n % 2 == 0 || n % 3 == 0)
    {
        return false;
    }

    for (int i = 5; i <= (n / i); i += 6)
    {
        if (n % i == 0 || n % (i + 2) == 0)
        {
            return false;
        }
    }
}

int main()
{
    int x, y;
    cin >> x >> y;

    int count = 0, sum = 0;

    for (int i = 1; i <= 1e6; i++)
    {
        if (is_prime(i))
        {
            count++;
            if (count == x || count == y)
            {
                sum += i;
            }
        }
    }

    cout << sum - 1 << "\n";

    return 0;
}