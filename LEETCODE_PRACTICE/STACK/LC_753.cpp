// LEETCODE PROBLEM NUMBER 753 - ASTEROID COLLISION 


#include<bits/stdc++.h>
using namespace std;
class Solution 
{
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        stack<int>st;
        int n=asteroids.size();
        for(int i=0;i<n;i++)
        {
            bool alive=true;
            while(!st.empty() && st.top()>0 && asteroids[i]<0)
            {   
                int sum=asteroids[i]+st.top();
                if(sum<0) //if the sum is -ve then we will keep popping
                {
                    st.pop();
                }
                else if(sum>0)  //if the sum is +ve
                {
                    alive=false;
                    break;
                }
                else  //if the sum is 0 
                {
                    alive=false;
                    st.pop();
                    break;
                }
            }
            if(alive)
            {
                st.push(asteroids[i]);
            }
        }
        int s = st.size();
        vector<int>ans(s);
        int i=s-1;
        while(!st.empty())
        {
            ans[i]=st.top();
            st.pop();
            i--;
        }
        return ans;
    }
};

int main()
{
    Solution sol;
    vector<int>asteroids={10,2,7,-5,-9};
    vector<int>ans=sol.asteroidCollision(asteroids);
    for(int i=0;i<ans.size();i++)
    {   
        cout<<ans[i]<<" ";
    }
}