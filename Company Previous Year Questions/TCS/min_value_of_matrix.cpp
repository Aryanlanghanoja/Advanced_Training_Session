#include <bits/stdc++.h>
using namespace std;

int main()
{
    int m, n;
    cin >> m >> n;
    vector<vector<int>> matrix(m, vector<int>(n));
    int min_val = INT_MAX;

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> matrix[i][j];
            min_val = min(min_val, matrix[i][j]);
        }
    }

    if (m <= 0 || n <= 0)
    {
        cout << "Invalid matrix size\n";
        return 0;
    }
    return 0;
}