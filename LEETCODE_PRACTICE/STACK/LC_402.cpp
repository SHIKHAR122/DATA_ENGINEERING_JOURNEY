// LEETCODE PROBLEM NUMBER 402 - REMOVE K DIGITS 


#include<bits/stdc++.h> 
using namespace std;
class Solution 
{
    public:
           string removeKdigits(string num, int k) {
            stack<char>st;
            int n=num.size();
            string ans="";
            if(n==k)  //if the size of the string is equal to the 'k' given it means that we wont be getting any smaller number so return it 
            {
                return "0";
            }
            for(int i=0;i<n;i++)
            {
                while(!st.empty() && st.top()>num[i] && k>0)  //jbtk stack empty nhi h and jb tk stack ka top element humare current se chota h tbtk we will pop it
                {
                    st.pop();
                    k--;
                }   
                st.push(num[i]);
            }
            while(k>0)  //if there are still 'k' left after processing the whole string 
            {   
                st.pop();
                k--;
            }
            while(!st.empty())  //converting the stack into string result
            {
                ans.push_back(st.top());
                st.pop();
            }
            reverse(ans.begin() , ans.end());//attaining the original string by reversing
            int i=0;
            while(i<n && ans[i]=='0') //handling the trailing zero conditions , where as soon as we get the non zero elements we will stop iterating and then obtain the substring where the zeroes are removed from the resultant 
            {
                i++;
            }
            ans=ans.substr(i); //extract the string from the position where we dont have zeroes in the starting..
            if(ans.empty())  //handling the case where we have an empty string as a result 
            {
                return "0";
            }
            return ans;
        }   
};
int main()
{
    string num;
    cout<<"ENTER THE STRING : ";
    cin>>num;
    int k;
    cout<<"ENTER THE VALUE OF K :";
    cin>>k;
    Solution sol;
    string result=sol.removeKdigits(num , k);
    cout<<result<<endl;
}