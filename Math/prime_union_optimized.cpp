#include <bits/stdc++.h>
#include <chrono>
using namespace std;

void find_primes_in_range(int start, int end, vector<int> &all_primes, vector<int> &prime_nums)
{
    for (int i = 0; i < prime_nums.size(); i++)
    {
        if (prime_nums[i] < start)
        {
            continue;
        }

        else if (prime_nums[i] > end)
        {
            break;
        }

        else
        {
            all_primes.push_back(prime_nums[i]);
        }
    }
}

void seive_of_eratosthenes(int limit, vector<int> &prime_nums)
{
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i <= (limit / i); ++i)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j <= limit; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (int i = 2; i <= limit; ++i)
    {
        if (is_prime[i])
        {
            prime_nums.push_back(i);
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

void process_merged_queries(vector<int> &all_intervals, vector<int> &all_primes)
{
    int start = -1, end = -1;
    int upper = 1e6;
    vector<int> prime_nums;
    seive_of_eratosthenes(upper, prime_nums);

    for (int i = 0; i <= upper; i++)
    {
        if (all_intervals[i] > 0 && start == -1)
        {
            start = i;
        }
        else if (all_intervals[i] == 0 && start != -1)
        {
            end = i - 1;
            find_primes_in_range(start, end, all_primes, prime_nums);
            start = end = -1;
        }
    }

    if (start != -1)
    {
        find_primes_in_range(start, upper, all_primes, prime_nums);
    }
}

void print_primes(const set<int> &primes)
{
    for (const auto &prime : primes)
    {
        cout << prime << endl;
    }
}

void prime_union(vector<int> &all_primes, vector<pair<int, int>> &queries)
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
    vector<int> all_primes;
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
    freopen("output.txt", "a", stdout);
    Solve();

    return 0;
}
