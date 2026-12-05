#include<bits/stdc++.h>
using namespace std;

map<char,int>mp;

void sub1(string s)
{
    int ans = 0, cur = 0;
    for(int i=0; i<s.size(); i+=1)
    {
        int tmp = mp[s[i]];
        if(tmp == cur) ans += 6;
        else
        {
            int x = tmp - cur;
            if(x < 0) x += 6;
            ans += x;
            cur = tmp;
        }
    }
    cout<<ans<<'\n';
}

void sub2(string s)
{
    string s1;
    string direction = "roygbv";
    map<int, int>cnt;
    for(auto i: s) cnt[mp[i]]++;
    for(int i=1; i<=cnt[0]; i+=1) s1 += direction[0];
    for(int i=5; i>=1; i-=1)
    {
        for(int j=1; j<=cnt[i]; j+=1) s1+=direction[i];
    }
    sub1(s1);
}

int main()
{
    freopen("day2_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    mp['r'] = 0; mp['o'] = 1; mp['y'] = 2; mp['g'] = 3; mp['b'] = 4, mp['v'] = 5;
    string s;
    cin>>s;
    sub1(s);
    sub2(s);
}