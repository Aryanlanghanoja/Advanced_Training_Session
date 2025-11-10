#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    vector<int> maxSlidingWindow(vector<int> &nums, int k)
    {
        if (k == 1)
        {
            return nums;
        }

        int n = nums.size();
        vector<int> maxWindow(n - k + 1);
        cout << "Number of windows: " << (n - k + 1) << endl;
        int idx = 0;
        int prevMax = max_element(nums.begin(), nums.begin() + k) - nums.begin();
        cout << "Initial max index: " << prevMax << endl;
        maxWindow[idx++] = nums[prevMax];

        for (int i = 1; i <= (n - k); i++)
        {
            if (prevMax >= i && prevMax <= (i + k - 1))
            {
                if (nums[prevMax] < nums[i + k - 1])
                {
                    prevMax = i + k - 1;
                }
            }

            else
            {
                prevMax = max_element(nums.begin() + i, nums.begin() + (i + k)) - nums.begin();
            }

            cout << "Window starting at index " << i << " has max index: " << prevMax << endl;
            maxWindow[idx++] = nums[prevMax];
        }

        return maxWindow;
    }
};

int main()
{
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;

    Solution sol;
    vector<int> result = sol.maxSlidingWindow(nums, k);

    for (int val : result)
    {
        cout << val << " ";
    }
    cout << endl;
    return 0;
}