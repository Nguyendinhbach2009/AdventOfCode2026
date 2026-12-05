#include<bits/stdc++.h>
using namespace std;

int append(int cur, int A)
{
    int ans = cur;
    if(ans == 0) ans = A;
    else ans = ans*10 + A;
    return ans;
}

int mul(int cur, int A)
{
    int ans = cur;
    ans *= A;
    return ans;
}

int divide(int cur, int A)
{
    int ans = cur;
    ans /= A;
    return ans;
}

int replace(int cur, char A, char B)
{
    string ans = to_string(cur);
    for(int i=0; i<ans.size(); i+=1)
    {
        if(ans[i] == A) ans[i] = B;
    }
    return(stoi(ans));
}

int oct(int cur)
{
    string ans;
    int tmp = cur;
    while(true)
    {
        int re = tmp % 8;
        tmp -= re; tmp /= 8;
        ans += to_string(re);
        if(tmp == 0) break;
    }
    reverse(ans.begin(), ans.end());
    return stoi(ans);
}

int bksp(int cur)
{
    int ans = cur;
    int re = ans % 10; ans = (ans-re)/10;
    return ans;
}

int get_state(string s)
{
    if(s == "0") return 0;
    for(auto x: s)
    {
        if(x == '*') return 2;
        else if(x == '/') return 3;
        else if(x == '>') return 4;
        else if(x == 'o') return 5;
        else if(x == 'b') return 6;
    }
    return 1;
}

vector<string>v;

int sub1()
{
    set<int>a;
    for(int i=0; i<v.size(); i+=1)
    {
        for(int j=0; j<v.size(); j+=1)
        {
            for(int k=0; k<v.size(); k+=1)
            {
                int cur = 0;
                for(auto o: {i, j, k})
                {
                    int state = get_state(v[o]);
                    if(state == 1) cur = append(cur, stoi(v[o].substr(1, v[o].size()-2)));
                    else if(state == 2) cur = mul(cur, stoi(v[o].substr(2, v[o].size()-2)));
                    else if(state == 3) cur = divide(cur, stoi(v[o].substr(2, v[o].size()-2)));
                    else if(state == 4) cur = replace(cur, v[o][1], v[o][4]);
                    else if(state == 5) cur = oct(cur);
                    else if(state == 6) cur = bksp(cur);
                }
                a.insert(cur);            
            }
        }
    }
    int ans = 0;
    for(auto i: a) ans += i;
    return ans;
}

int ans2 = 0;
set<int>a2;
bool vst[10005];
void cal(int cur)
{
    vst[cur] = 1;
    ans2 += cur;
    for(int o=1; o<v.size(); o+=1)
    {
        int state = get_state(v[o]);
        int tmp = 0;
        if(state == 1) tmp = append(cur, stoi(v[o].substr(1, v[o].size()-2)));
        else if(state == 2) tmp = mul(cur, stoi(v[o].substr(2, v[o].size()-2)));
        else if(state == 3) tmp = divide(cur, stoi(v[o].substr(2, v[o].size()-2)));
        else if(state == 4) tmp = replace(cur, v[o][1], v[o][4]);
        else if(state == 5) tmp = oct(cur);
        else if(state == 6) tmp = bksp(cur);
        if(tmp > 9999) continue;
        if(vst[tmp] == 0) cal(tmp);
    }
}

int sub2()
{
    cal(0);
    return ans2;
}

int main()
{
    freopen("day5_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    string s;
    v.push_back("0");
    while(cin>>s) v.push_back(s);
    cout<<oct(8)<<'\n';
    cout<<sub1()<<" "<<sub2();
}