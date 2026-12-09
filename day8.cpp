#include<bits/stdc++.h>
#define int long long
using namespace std;

string ans, seed;
int get_step(int n)
{
    int s = seed.size();
    int tmp = (n-s)*2;
    if(tmp <= 0) return 0;
    int ans = sqrt(n);
    while(ans*(ans+1) < tmp)
    {
        ans++;
    }
    return ans;
}

int get_start(int step)
{
    // step >= 1
    int tmp = seed.size(); tmp = tmp + step*(step+1)/2;
    tmp -= (step-1);
    return tmp;
}

int get_end(int step)
{
    // step >= 1
    int tmp = seed.size(); tmp = tmp + step*(step+1)/2;
    return tmp;
}

string get_ans(int start, int length)
{
    if(start + length - 1 <= (long long)(ans.size())-1) return ans.substr(start, length);
    string tmp_ans;
    int remain = length, cur = start;
    while(true)
    {
        int tmp_step = get_step(cur);
        if(tmp_step > 0)
        {
            int tmp_reachable = min(remain, get_end(tmp_step)-cur+1);
            string tmp_ans1 = get_ans(tmp_step + get_end(tmp_step) - (cur + tmp_reachable -1), tmp_reachable);
            cur += tmp_reachable;
            remain -= tmp_reachable;
            reverse(tmp_ans1.begin(), tmp_ans1.end());
            tmp_ans += tmp_ans1;
        }
        else
        {
            int tmp_reachable = min(remain, (long long)(seed.size()));
            string tmp_ans1 = seed.substr(1, tmp_reachable);
            cur += tmp_reachable;
            remain -= tmp_reachable;
            tmp_ans += tmp_ans1;
        }
        if(remain == 0) break;
    }
    return tmp_ans;
}

int32_t main()
{
    freopen("day8_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    int start, length;
    string s;
    while(getline(cin, s))
    {
        stringstream ss(s);
        string tmp0; ss>>tmp0;
        if(tmp0 == "Seed:") ss>>seed;
        else
        {
            string tmp1; ss>>tmp1;
            if(tmp1 == "start:")
            {
                string tmp2; ss>>tmp2;
                start = stoi(tmp2);
            } 
            else
            {
                string tmp2; ss>>tmp2;
                length = stoi(tmp2);
            }
        }
    }
    ans = " " + seed;
    int cur_id = 1;
    while(true)
    {
        string tmp = ans.substr(cur_id, cur_id);
        reverse(tmp.begin(), tmp.end());
        ans += tmp;
        cur_id++;
        // cout<<ans<<'\n';
        if((long long)(ans.size())-1 >= start + length - 1) break;
    }
    cout<<ans.substr(start, length)<<'\n';
    cout<<get_ans(start+100000000000000, length)<<'\n';
}