#include <bits/stdc++.h>
using namespace std;

int find_start_window(const string &s, int m, int l)
{
    unordered_map<char, int> char_count;
    int n = s.size();

    for (int i = 0; i < l; i++)
    {
        char_count[s[i]]++;
    }

    if (char_count.size() >= m)
    {
        cout << "Starting index of the first window: 0" << endl;
        return 0;
    }

    for (int i = l; i < n; i++)
    {
        char_count[s[i]]++;
        char_count[s[i - l]]--;

        if (char_count[s[i - l]] == 0)
        {
            char_count.erase(s[i - l]);
        }

        if (char_count.size() >= m)
        {
            cout << "Starting index of the first window: " << (i - l + 1) << endl;
            return (i - l + 1);
        }
    }

    cout << "No such window exists" << endl;
    return -1;
}

int main()
{
    string s;
    cin >> s;

    int m, l;
    cin >> m >> l;

    int idx = find_start_window(s, m, l);
    return 0;
}