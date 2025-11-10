#include <bits/stdc++.h>
#include <chrono>
using namespace std;

bool primality_test(long long n, set<long long> &primes)
{
    for (auto prime : primes)
    {
        if (prime * prime > n)
        {
            primes.insert(prime);
            break;
        }

        if (n % prime == 0)
        {
            return false;
        }
    }

    return true;
}

void seive_of_eratothesnes(long long n, set<long long> &primes)
{
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (long long i = 2; i <= (n / i); i++)
    {
        if (is_prime[i])
        {
            for (long long j = i * i; j <= n; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (long long i = 2; i <= n; i++)
    {
        if (is_prime[i])
        {
            primes.insert(i);
        }
    }
}

void calculate_consecutive_prime_sums(long long n, set<long long> &primes, vector<long long> &result)
{
    long long sum = 0;
    auto it = primes.begin();

    while (it != primes.end())
    {
        sum += *it;
        it++;

        if (sum > n)
        {
            cout << "Last Added number : " << *(--it) << "\n";
            break;
        }

        if (sum < n && (primes.find(sum) != primes.end()))
        {
            result.push_back(sum);
        }

        else if (sum > sqrt(n) && primality_test(sum, primes))
        {
            result.push_back(sum);
        }
    }
}

void solve(long long n, vector<long long> &result)
{
    set<long long> primes;
    long long limit = sqrt(n) * 10;
    seive_of_eratothesnes(limit, primes);
    calculate_consecutive_prime_sums(n, primes, result);
}

void give_output(vector<long long> &result)
{
    if (result.empty())
    {
        cout << "-1\n";
        return;
    }

    sort(result.begin(), result.end());
    result.erase(result.begin());

    cout << "Total Consecutive Prime Sum :- " << result.size() << "\n";
    cout << "\n";
    int count = 0;

    for (auto val : result)
    {
        // if (val >= 9e9 && val <= 1e10)
        // {
        //     cout << val << "\n";
        //     count++;
        // }

        cout << val << "\t";
    }

    cout << count << "\n";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    vector<long long> result;

    auto start = chrono::high_resolution_clock::now();
    solve(n, result);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, std::milli> duration = end - start;
    cout << "Execution Time: " << duration.count() << " ms\n";
    cout << endl;

    give_output(result);

    return 0;
}