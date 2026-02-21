#include <bits/stdc++.h>
using namespace std;

pair<int, int> find_min_window(vector<int> &nums)
{
    unordered_map<int, int> count_map;
    int n = nums.size();

    for (int num : nums)
    {
        count_map[num] = -1;
    }

    int needed = count_map.size();
    int min_length = INT_MAX;
    pair<int, int> result = {-1, -1};
    int startIdx = 0;

    for (int i = 0; i < n; i++)
    {

        if (count_map[nums[i]] == -1)
        {
            needed--;
        }

        else
        {
            startIdx = count_map[nums[i]] + 1;
        }

        if (needed == 0)
        {
            if (i - startIdx + 1 < min_length)
            {
                min_length = i - startIdx + 1;
                result = {startIdx, i};
            }
        }

        count_map[nums[i]] = i;
    }

    return result;
}

int main()
{
    vector<int> nums = {5, 1, 3, 5, 2, 3, 1, 3};
    pair<int, int> min_window = find_min_window(nums);
    cout << "Minimum window containing all unique elements is from index "
         << min_window.first << " to " << min_window.second << endl;
    return 0;
}