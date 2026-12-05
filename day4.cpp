#include<bits/stdc++.h>
using namespace std;

int cal(string s)
{
    int ans1 = 0;
    for(int i=1; i<=s.size(); i+=1)
    {
        string a;
        for(int j=0; j<s.size(); j+=1) a += '0';
        int cur = 0;
        bool valid = 1;
        for(int j=0; j<s.size(); j+=1)
        {
            ans1 = j;
            if(s[j] == '?')
            {
                cur++;
                cur %= i;
            }
            else
            {
                if(a[cur] == '0') a[cur] = s[j];
                else
                {
                    if(a[cur] != s[j])
                    {
                        valid = 0; break;
                    }
                }
                cur++;
                cur %= i;
            }
        }
        if(valid == 1)
        {
            ans1 = i; break;
        }
    }
    return ans1;
}

int main()
{
    freopen("day4_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    int ans = 0;
    string s, merged;
    while(cin>>s)
    {
        ans += cal(s);
        merged += s;
    }
    cout<<ans<<" "<<cal(merged);
}