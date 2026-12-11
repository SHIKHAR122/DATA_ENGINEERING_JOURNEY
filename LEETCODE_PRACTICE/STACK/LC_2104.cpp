// LEETCODE PROBLEM NUMBER 2104  -  SUM OF SUBARRAY RANGES


// APPROACH NUMBER 1 - THE BRUTE FORCE APPROACH 
// IN THIS APPROACH WE WILL GENERATE ALL THE SUBARRAYS AND FOR EACH OF THE SUBARRAYS GENERATED WE WILL KEEP UPDATING THE MAXIMUM AND MINIMUM FOUND 
// AND SUMMING THEM UP IN THE FINAL RESULT VARIABLE
// TIME COMPLEXITY IS O(N^2)
#include<bits/stdc++.h>
using  namespace std;
class Solution 
{
    public:
        long long subArrayRanges(vector<int>& nums) {
        long long ans=0;
        for(int i=0;i<nums.size();i++)
        {
            int minimum=nums[i]; //initializing the extremum values as initial start
            int maximum=nums[i];
            for(int j=i;j<nums.size();j++)   
            {
                minimum=min(minimum,nums[j]);//updating the minimum and the maximum values 
                maximum=max(maximum,nums[j]);
                ans+=(long long)maximum-minimum;//finding the difference of minimum and maximum and summing them up
            }
        }
        return ans;
    }
};
int main ()
{
    int n;
    cin>>n;
    vector<int>nums;
    for(int i=0;i<n;i++)
    {
        cin>>nums[i];
    }
    Solution sol;
    long long result=sol.subArrayRanges(nums);
    cout<<result;
}



// APPROACH NUMBER 2- THE OPTIMAL APPROACH USING THE MONOTONIC STACK
// TIME COMPLEXITY - O(n)

//THE MAIN INTUTITON OF THIS LOGIC IS THAT HUM PHLE ALL POSSIBLE MINIMUM SUBARRAY NIKAALENGE THEN ALL POSSIBLE MAXIMUM SUBARRAYS NIKALENGE AND THEN UNKA DIFFERENCE CALCULATE KRLENGE 
// FOR THAT WE WILL BE NEEDING NEXT GREATER LEFT , NEXT GREATER RIGHT ARRAYS ALONG WITH THE NEXT SMALLER LEFT AND THE NEXT SMALLER RIGHT 

class Solution {
public:
    vector<int>FindNSL(vector<int>& nums,int n)//func to find the next smaller left
    {
        vector<int>NSL(n);
        stack<int>st;
        for(int i=0;i<n;i++)
        {
            while(!st.empty() && nums[st.top()]>nums[i])
            {
                st.pop();
            }
            if(st.empty())
            {
                NSL[i]=-1;
            }
            else
            {
                NSL[i]=st.top();
            }
            st.push(i);
        }
        return NSL;
    }
    vector<int>FindNSR(vector<int>& nums,int n)//func to find the next smaller right 
    {
        vector<int>NSR(n);
        stack<int>st;
        for(int i=n-1;i>=0;i--)
        {
            while(!st.empty() && nums[st.top()]>=nums[i])
            {
                st.pop();
            }
            if(st.empty())
            {
                NSR[i]=n;
            }
            else
            {
                NSR[i]=st.top();
            }
            st.push(i);
        }
        return NSR;
    }
    vector<int>FindNGL(vector<int>& nums,int n)//func to find the next greater left
    {
        vector<int>NGL(n);
        stack<int>st;
        for(int i=0;i<n;i++)
        {
            while(!st.empty() && nums[st.top()]<nums[i])
            {
                st.pop();
            }
            if(st.empty())
            {
                NGL[i]=-1;
            }
            else
            {
                NGL[i]=st.top();
            }
            st.push(i);
        }
        return NGL;
    }
    vector<int>FindNGR(vector<int>& nums,int n)//fucn to find the next greater right
    {
        vector<int>NGR(n);
        stack<int>st;
        for(int i=n-1;i>=0;i--)
        {
            while(!st.empty() && nums[st.top()]<=nums[i])
            {   
                st.pop();
            }
            if(st.empty())
            {
                NGR[i]=n;
            }
            else
            {   
                NGR[i]=st.top();
            }
            st.push(i);
        }   
        return NGR;
    }
    long long subArrayRanges(vector<int>& nums) {
        int n=nums.size();
        vector<int>NGL=FindNGL(nums,n);
        vector<int>NGR=FindNGR(nums,n);
        vector<int>NSL=FindNSL(nums,n);
        vector<int>NSR=FindNSR(nums,n);
        long long answer=0;//resultant variable which will store the sum
        long long min_left=0;
        long long min_right=0;
        long long min_subarray_sum=0;//stores the minimum subarray sum
        long long max_left=0;
        long long max_right=0;
        long long max_subarray_sum=0;//stores the maximum subarray sum

        //calculating the minimum subarray sum
        for(int i=0;i<n;i++)
        {
            min_left=i-NSL[i];
            min_right=NSR[i]-i;
            long long prod=nums[i]*min_left*min_right;
            min_subarray_sum+=prod;
        }
        //calculating the maximum subarray sum
        for(int i=0;i<n;i++)
        {
            max_left=i-NGL[i];
            max_right=NGR[i]-i;
            long long p=nums[i]*max_left*max_right;
            max_subarray_sum+=p;
        }
        answer=max_subarray_sum-min_subarray_sum;//difference between the max and min subarray sum 
        return answer;
    }
};
int main()
{
    int n;
    cin>>n;
    vector<int>nums;
    for(int i=0;i<n;i++)
    {
        cin>>nums[i];
    }
    Solution sol;
    long long result=sol.subArrayRanges(nums);
    cout<<result;
}