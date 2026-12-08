// LEETCODE PROBLEM NUMBER 85 - MAXIMAL RECTANGLE 


#include<bits/stdc++.h>
using namespace std;
class Solution 
{
    public:
    vector<int>NSL(vector<int>&height)  //helper function to find the Next smaller left of the given height array 
    {
        int n=height.size();
        stack<int>st;
        vector<int>ans(n);
        for(int i=0;i<height.size();i++)
        {
             while(!st.empty() && height[st.top()]>=height[i])  //till the stack is empty and the element at the index of the stack's top is greater than or equal to the current height we will pop it 
             {
                st.pop();
             }
             if(st.empty())  //if the stack is empty which means we reached the 'out of bound idx condn.' so we will simply append -1
             {  
                ans[i]=-1;
             }  
             else
             {
                ans[i]=st.top();  //else that means the element at the stack's top is the left smallest element in the height array 
             }
             st.push(i);
        }
        return ans;
    }


    vector<int>NSR(vector<int>&height)  //helper function to find the Next smaller right of the given height array 
    {
        int n=height.size();
        vector<int>ans(n);
        stack<int>st;
        for(int i=n-1;i>=0;i--)  // we will traverse from right to left 
        {   
            while(!st.empty() && height[st.top()]>=height[i])
            {
                st.pop();
            }   
            if(st.empty())  //on reaching the out of bound condition we will simply append the height.size() to stacks's top
            {
                ans[i]=n;
            }
            else
            {
                ans[i]=st.top();
            }
            st.push(i);
        }
        return ans;
    }


    int findArea(vector<int>&height)
    {
        int n=height.size();
        //width= NSR[i]-NSL[i]-1
        //height= height[i]
        vector<int>Left=NSL(height);
        vector<int>Right=NSR(height);
        vector<int>width(n);
        for(int i=0;i<n;i++)
        {
            width[i]=Right[i]-Left[i]-1;
        }
        int maxarea=INT_MIN;
        for(int i=0;i<n;i++)
        {
            int area=height[i]*width[i];  //calculating the current area
            maxarea=max(maxarea,area);  //updating the maximum area found so far 
        }
        return maxarea;
    }


    int maximalRectangle(vector<vector<char>>& matrix) {
        if(matrix.empty() || matrix[0].empty())   //if the matrix is empty then return 0 
        {
            return 0;
        }
        int m= matrix.size();
        int n=matrix[0].size();
        vector<int>height(n);// in this vector we will keep the record of the height of each histogram elements 
        
        for(int i=0;i<n;i++)  //add the first row of the matrix to the 1D array
        {   
            height[i]=(matrix[0][i]=='1')?1:0;
        }
        int maxarea=findArea(height);  //we will store the maximum area of the whole matrix in this variable
        //add the other rows of the matrix to the 1D array 
        for(int row=1;row<m;row++)
        {
            for(int col=0;col<n;col++)
            {
                if(matrix[row][col]=='0')   //if the matrix element is 0 then we'll simply place a 0 in the height[col]
                {
                    height[col]=0;
                }
                else 
                {
                    height[col]+=1; //else we will add consecutive 1s to the height array 
                }
            }
            maxarea=max(maxarea,findArea(height));
        }
            return maxarea; 
    }
};
int main()
{
    vector<vector<char>> matrix = {{'1', '0', '1', '0', '0'}, {'1', '0', '1', '1', '1'}, {'1', '1', '1', '1', '1'}, {'1', '0', '0', '1', '0'}};
    Solution sol;
    int result=sol.maximalRectangle(matrix);
    cout<<result<<" ";
}