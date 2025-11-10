#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string longestPrefix(string s)
    {
        int n = s.length();
        vector<int> lps(n);
        lps[0] = 0;
        int len = 0;

        for (int i = 1; i < n; i++)
        {
            while (len > 0 && s[len] != s[i])
            {
                len = lps[len - 1];
            }

            if (s[len] == s[i])
            {
                len++;
            }

            lps[i] = len;
        }

        return s.substr(0, lps[n - 1]);
    }
};

int main()
{
    cout << "Hello, World!" << endl;
    return 0;
}