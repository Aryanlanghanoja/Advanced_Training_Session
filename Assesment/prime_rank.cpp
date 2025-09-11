#include <bits/stdc++.h>
#include <chrono>
using namespace std;

// Function to generate all prime numbers up to n using Sieve of Eratosthenes
// Store them in an unordered_set for O(1) lookup
// Time Complexity: O(n log log n)
// Space Complexity: O(n)
void seive_of_eratosthenes(unordered_set<int> &prime, int n)
{
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i <= (n / i); i++)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j <= n; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (int i = 2; i <= n; i++)
    {
        if (is_prime[i])
        {
            prime.insert(i);
        }
    }
}

// Function to reverse the digits of a number
// Time Complexity: O(log(n))
// Space Complexity: O(1)
int reverse_number(int n)
{
    int rev = 0;

    while (n)
    {
        rev = rev * 10 + (n % 10);
        n /= 10;
    }

    return rev;
}

// Function to find all emirp primes less than n
// An emirp prime is a prime number that results in a different prime when its digits are reversed
// Time Complexity: O(n log log n) for sieve + O(k log(n)) for
//
vector<pair<int, int>> find_emirp_primes(int n)
{
    unordered_set<int> prime;
    seive_of_eratosthenes(prime, n); // Time Complexity = O(n * log log n)

    vector<pair<int, int>> emirp_prime;

    for (int p : prime)
    {
        int rev = reverse_number(p); // Time Complexity = O(log(n))

        if (rev != p && prime.find(rev) != prime.end() && rev <= n && p < rev)
        {
            emirp_prime.push_back({p, rev});
        }
    }

    return emirp_prime;
}

void print_vector(const vector<pair<int, int>> &vec)
{
    for (const auto &p : vec)
    {
        cout << p.first << " " << p.second << endl;
    }
}

void Solve()
{
    int n;

    cout << "Enter the Number :- ";
    cin >> n;

    auto start = chrono::high_resolution_clock::now();
    vector<pair<int, int>> emirp_prime = find_emirp_primes(n);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duration = end - start;
    cout << "Time taken to find Emirp Primes less than " << n << " is :- " << duration.count() << " ms" << endl;

    if (emirp_prime.empty())
    {
        cout << "No Emirp Primes found less than " << n << endl;
    }
    else
    {
        cout << "Emirp Primes less than " << n << " are :- " << emirp_prime.size() << endl;
        // print_vector(emirp_prime);
    }

    return;
}

int main()
{
    Solve();

    return 0;
}