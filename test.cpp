#include <bits/stdc++.h>
#include <chrono>
using namespace std;

void take_input()
{
}

void solve()
{
}

void give_output()
{
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    take_input();

    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i <= 6e8; i++)
        ;
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, std::milli> duration = end - start;
    cout << "Execution Time: " << duration.count() << " ms\n";
    cout << endl;

    give_output();

    return 0;
}