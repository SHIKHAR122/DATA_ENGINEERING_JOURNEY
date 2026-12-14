// GFG PROBLEM - CELEBBRITY PROBLEM 

// Consider a party being organized by some people. A celebrity is a person who is known to all but does not know anyone at the party. 
// A square matrix mat[][] is used to represent people at the party such that if an element of row i and column j is set to 1 it means ith person knows jth person.
// You need to return index of the celebrity in the party.
// If the celebrity does not exist, return -1.


#include<bits/stdc++.h>
using namespace std;
class Solution 
{
    public:
           int celebrity(vector<vector<int>>& matrix)
           {
                int n=matrix.size();
                int top=0;
                int down=n-1;
                while(top<down)
                {
                    if(matrix[top][down]==1)  //if the top person knows the down person , then top is not a celebrity
                    {
                        top++;  // so move the top person downwards
                    }
                    else{
                        down--;  //the down person knows the top person then he is not a celebrity either 
                    }
                }
                int candidate=top;  //considering the top person as a celebrity 
                for(int i=0;i<n;i++) //checking the columns 
                {
                    if(i==candidate)  //if the diagonal elements come , it means we're checking the same person , so the same person will obviously knows himself so we will continue 
                    {
                        continue;
                    }
                    if(matrix[candidate][i]==1 || matrix[i][candidate]==0)  //if the potential candidate knows the person 'i' then he aint a celeb or if the person 'i' does not know the potential celebrity then also hes not a celebrity as a celebrity should know none but should be known by all 
                    {
                        return -1;  //so we return -1 if any of the above conditions are true

                    }
                }
                return candidate;
           }
};
int main()
{
    int n;
    cout<<"ENTER THE SIZE OF THE MATRIX : ";
    cin>>n;
    vector<vector<int>> matrix;
    for(int i=0;i<n;i++)
    {
        for(int i=0;i<n;i++)
        {
            cin>>matrix[i][i];
        }
    }
    Solution sol;
    int result=sol.celebrity(matrix);
    cout<<result;
}