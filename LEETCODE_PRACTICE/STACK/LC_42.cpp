// LEETCODE PROBLEM NUMBER 42 - TRAPPING RAINWATER

#include<bits/stdc++.h>
using namespace std;
class Solution 
{
public:
    vector<int> GetLeftMax(vector<int>& height, int n)
    {
        vector<int> leftgreatest(n);
        leftgreatest[0] = height[0];
        for(int i = 1; i < n; i++)
        {
            leftgreatest[i] = max(leftgreatest[i-1], height[i]);
        }
        return leftgreatest;
    }

    vector<int> GetRightMax(vector<int>& height, int n)
    {
        vector<int> rightgreatest(n);
        rightgreatest[n-1] = height[n-1];
        for(int i = n-2; i >= 0; i--)
        {
            rightgreatest[i] = max(rightgreatest[i+1], height[i]);
        }
        return rightgreatest;
    }

    int trap(vector<int>& height) 
    {
        int n = height.size();
        if(n == 0)
            return 0;
        int sum = 0;
        vector<int> leftgreatest = GetLeftMax(height, n);
        vector<int> rightgreatest = GetRightMax(height, n);
        for(int i = 0; i < n; i++)
        {
            int water = min(leftgreatest[i], rightgreatest[i]) - height[i];
            sum += water;
        }
        return sum;
    }
};

int main()
{
    int n;
    cout << "ENTER THE SIZE OF THE ARRAY: ";
    cin >> n;
    vector<int> height(n);
    cout << "ENTER THE ARRAY ELEMENTS: ";
    for(int i = 0; i < n; i++)
    {
        cin >> height[i];
    }
    Solution sol;
    int res = sol.trap(height);
    cout << "TOTAL TRAPPED WATER: " << res;
    return 0;
}
