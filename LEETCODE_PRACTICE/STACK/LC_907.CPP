// LEETCODE PROBLEM NUMBER 907 - SUM OF SUBARRAY MINIMUMS

#include<bits/stdc++.h>
using namespace std;
class Solution
{   
    public:
        vector<int>NSL(vector<int>&arr)//to find the next smallest left
        {
            int n=arr.size();
            stack<int>st;
            vector<int>LeftSmallest(n);
            for(int i=0;i<n;i++)  //traversing from left to right
            {
                while(!st.empty() && arr[st.top()]>arr[i]) //if the current element is smaller than the stack's top it is not following the increasing monotonic property so we will pop the stack's top
                {
                    st.pop();
                }
                if(st.empty()) //if we are in the out of bound condition then we will simply put -1 as the default extreme left value 
                {
                LeftSmallest[i]=-1;
                }
                else
                {
                    LeftSmallest[i]=st.top();
                }
                st.push(i);
            }
            return LeftSmallest;
        }
        vector<int>NSR(vector<int>&arr)  //to find the next smallest right 
        {
            int n=arr.size();
            stack<int>st;
            vector<int>RightSmallest(n);
            for(int i=n-1;i>=0;i--) //traversing from right to left
            {
                while(!st.empty() && arr[st.top()]>=arr[i])
                {
                    st.pop();
                }
                if(st.empty())
                {
                    RightSmallest[i]=n;//extreme right out of bound condition 
                }
                else
                {
                    RightSmallest[i]=st.top();
                }
                st.push(i);
            }
            return RightSmallest;
        }
        int sumSubarrayMins(vector<int>& arr) {
            vector<int>right_arr=NSR(arr);//storing the right smallest element's index 
            vector<int>left_arr=NSL(arr);//storing the left smallest element's index 
            int M=1e9+7; //modulo 10^9+7
            long long sum=0;
            int n=arr.size();
            for(int i=0;i<n;i++)
            {
                long long  left=i-left_arr[i];//storing how many elements can be there in the left which are smaller than the current element
                long long right=right_arr[i]-i;//storing how many elements can be there in the right which are smaller than the current element
                long long  prod=left*right;//calculating all the possible combinations 
                long long total = (1LL * arr[i] * left * right) % M;//storing there some also handling the integer overflow condition 
                sum=(sum+total)%M;
            }
            return sum;
        }
};


int main()
{
    Solution sol;
    vector<int>arr;
    int n;
    cout<<"ENTER THE SIZE OF THE ARRAY ";   
    cin>>n;
    cout<<"ENTER THE ARRAY ELEMENTS : ";    
    for(int i=0;i<n;i++)
    {
        cin>>arr[i];
    }

    int result=sol.sumSubarrayMins(arr);
    cout<<result<<endl;
}