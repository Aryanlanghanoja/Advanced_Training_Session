#include <bits/stdc++.h>
#include <chrono>
using namespace std;

void make_frequency_map(unordered_map<char, int> &ump, string &s, int &maxFreq)
{
    for (int i = 0; i < s.length(); i++)
    {
        ump[s[i]]++;
        maxFreq = max(maxFreq, ump[s[i]]);
    }
}

void print_map(unordered_map<char, int> &ump)
{
    unordered_map<char, int>::iterator it;

    for (it = ump.begin(); it != ump.end(); it++)
    {
        cout << it->first << " : " << it->second << " " << endl;
    }
}

void process_iteration(unordered_map<char, int> &ump, string &ans)
{
    vector<char> toErase;

    for (pair<const char, int> &row : ump)
    {
        ans += row.first;
        row.second--;

        if (row.second == 0)
        {
            toErase.push_back(row.first);
        }
    }

    for (char ch : toErase)
    {
        ump.erase(ch);
    }
}

string process_single_character(unordered_map<char, int> &ump, string &ans)
{
    pair<char, int> p = *(ump.begin());
    int freq = p.second;
    char ch = p.first;

    if (ans[0] != ch)
    {
        ans = ch + ans;
        freq--;
    }

    int n = ans.size();
    for (int i = 1; i < n - 1 && freq > 0; i += 2)
    {
        if (ans[i] == ch)
        {
            i--;
            continue;
        }

        ans = ans.substr(0, i + 1) + ch + ans.substr(i + 1);
        cout << ans << endl;
        freq--;
    }

    if (freq > 0 && ans[ans.length() - 1] != ch)
    {
        ans += ch;
        freq--;
    }

    if (freq > 0)
    {
        return "";
    }

    return ans;
}

string distinct_arrangements(string s)
{
    unordered_map<char, int> ump;
    int n = s.length();
    int maxFreq = INT_MIN;
    make_frequency_map(ump, s, maxFreq);

    if (maxFreq > (n + 1) / 2)
    {
        return "";
    }

    string ans = "";

    while (ump.size() > 1)
    {
        process_iteration(ump, ans);
    }

    if (ump.empty())
    {
        return ans;
    }

    return process_single_character(ump, ans);
}

void Solve()
{
    string s;

    cout << "Enter the String :- ";
    cin >> s;

    auto start = chrono::high_resolution_clock::now();
    string ans = distinct_arrangements(s);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, std::nano> duration = end - start;

    cout << "The Distinct arrangements of the string " << s << " is :- " << ans << endl;
    cout << "Time taken to find Distinct arrangements is :- " << duration.count() << " ns." << endl;

    return;
}

int main()
{
    Solve();
    return 0;
}