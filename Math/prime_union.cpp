#include <bits/stdc++.h>
#include <chrono>
using namespace std;

void seive_of_eratosthenes(int start, int end, set<int> &all_primes)
{
    vector<bool> is_prime(end + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i <= (end / i); ++i)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j <= end; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (int i = start; i <= end; ++i)
    {
        if (is_prime[i])
        {
            all_primes.insert(i);
        }
    }
}

void prefix_sum(vector<int> &all_intervals)
{
    for (int i = 1; i < all_intervals.size(); ++i)
    {
        all_intervals[i] += all_intervals[i - 1];
    }
}

vector<int> merge_intervals(vector<pair<int, int>> &intervals)
{
    int upper = 1e6;

    vector<int> all_intervals(upper + 1, 0);

    for (const auto &interval : intervals)
    {
        all_intervals[interval.first]++;

        if (interval.second + 1 <= upper)
        {
            all_intervals[interval.second + 1]--;
        }
    }

    prefix_sum(all_intervals);
    return all_intervals;
}

void process_merged_queries(vector<int> &all_intervals, set<int> &all_primes)
{
    int start = -1, end = -1;
    int upper = 1e6;

    for (int i = 1; i <= upper; ++i)
    {
        if (all_intervals[i] > 0 && start == -1)
        {
            start = i;
        }
        else if (all_intervals[i] == 0 && start != -1)
        {
            end = i - 1;
            seive_of_eratosthenes(start, end, all_primes);
            start = end = -1;
        }
    }

    if (start != -1)
    {
        seive_of_eratosthenes(start, upper, all_primes);
    }
}

void print_primes(const set<int> &primes)
{
    for (const auto &prime : primes)
    {
        cout << prime << endl;
    }
}

void prime_union(set<int> &all_primes, vector<pair<int, int>> &queries)
{
    vector<int> all_intervals = merge_intervals(queries);
    process_merged_queries(all_intervals, all_primes);
}

vector<pair<int, int>> take_input()
{
    int n;
    cin >> n;
    vector<pair<int, int>> queries(n);

    for (int i = 0; i < n; i++)
    {
        cin >> queries[i].first >> queries[i].second;
    }

    return queries;
}

void Solve()
{
    vector<pair<int, int>> queries = take_input();
    auto start = chrono::high_resolution_clock::now();
    set<int> all_primes;
    prime_union(all_primes, queries);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, std::milli> duration = end - start;
    cout << "Number of unique primes: " << all_primes.size() << "\n";
    cout << "Execution time: " << duration.count() << " ms.\n";
    // print_primes(all_primes);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("big.in", "r", stdin);
    // freopen("output.txt", "w", stdout);
    Solve();

    return 0;
}
