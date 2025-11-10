#include <bits/stdc++.h>
using namespace std;

void print_array(vector<int> &arr)
{
    for (int i = 0; i < arr.size(); i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

void waveFormArray(vector<int> &arr, int n)
{

    for (int i = 0; i < n; i++)
    {
        if (i > 0 && arr[i - 1] > arr[i])
        {
            swap(arr[i - 1], arr[i]);
        }

        if (i < (n - 1) && arr[i + 1] < arr[i])
        {
            swap(arr[i + 1], arr[i]);
        }
    }

    return;
}

int main()
{
    int n;
    cin >> n;

    vector<int> arr(n, 0);

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    cout << "\nArray Before Sorting :- \n"
         << endl;

    print_array(arr);

    waveFormArray(arr, n);

    cout << "\nArray After Sorting :- \n"
         << endl;

    print_array(arr);

    return 0;
}