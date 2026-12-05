#include<bits/stdc++.h>
using namespace std;
#define siz(x) (int)(x.size())

void sub1(vector<string> a)
{
    int ans = 0;
    for(int i=0; i<siz(a); i+=1)
    {
        for(int j=0; j<siz(a[i]); j+=1)
        {
            if(a[i][j] != '#') continue;
            for(int k=1; k<=min(siz(a)-i-1, siz(a[i])-j-1); k+=1)
            {
                if(a[i][j+k] == '#' && a[i+k][j] == '#' && a[i+k][j+k] == '#') ans++;
            }
        }
    }
    cout<<ans<<'\n';
}

void sub2(vector<string> a)
{
    int ans = 0;
    for(int i=0; i<siz(a); i+=1)
    {
        for(int j=0; j<siz(a[i]); j+=1)
        {
            for(int k=1; k<=min(siz(a)-i-1, siz(a[i])-j-1); k+=1)
            {
                for(int r=0; r<=k-1; r+=1)
                {
                    if(j+r >= siz(a[i]) || i+r >= siz(a) || i+k-r < 0 || j+k-r < 0) break;
                    if(a[i][j+r] != '#') continue;
                    if(a[i+r][j+k] == '#' && a[i+k-r][j] == '#' && a[i+k][j+k-r] == '#') ans++;
                    // if(a[i+r][j+k] == '#' && a[i+k-r][j] == '#' && a[i+k][j+k-r] == '#') cout<<i<<" "<<j<<" "<<k<<" "<<r<<'\n';
                }
            }
        }
    }
    cout<<ans<<'\n';
}

int main()
{
    freopen("day3_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    vector<string>a;
    string s;
    while(cin>>s) a.push_back(s);
    sub1(a); sub2(a);
}