#include<bits/stdc++.h>
using namespace std;
int main()
{
    freopen("day1_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    long long n;
    map<long long, long long>mp;
    vector<long long>v;
    while(cin>>n)
    {
        v.push_back(n);
        mp[n]++;
    }
    vector<int>freq;
    for(auto [k, v]: mp) freq.push_back(v);
    sort(freq.begin(), freq.end());
    long long ans = 1;
    for(auto [k, v]: mp)
    {
        if(v == freq[freq.size()-1] || v == freq[freq.size()-2] || v == freq[freq.size()-3])
        {
            ans *= k;
        }
    }
    long long ans2 = 1;
    for(auto [k, v]: mp)
    {
        if(v == freq[0] || v == freq[1] || v == freq[2])
        {
            ans2 *= k;
        }
    }
    cout<<ans<<" "<<ans2;
}