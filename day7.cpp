#include<bits/stdc++.h>
using namespace std;

pair<int,int>seperate_cord(string s)
{
    int comma = -1;
    for(int i=0; i<s.size(); i+=1) 
    {
        if(s[i] == ',') comma = i;
    }
    return {stoi(s.substr(0, comma)), stoi(s.substr(comma+1, s.size()-comma-1))};
}


map<string, vector<pair<string, string>>>from;
map<string, vector<pair<string, string>>>between;
map<string, vector<pair<string, string>>>rev_between;
map<string, pair<int,int>>cord;
map<string, bool>vst;
pair<int,int> get_cord(string cur)
{
    // cout<<cur<<" "<<'\n';
    vst[cur] = 1;
    // cout<<cur<<'\n';
    if(cord.count(cur)) return cord[cur];
    for(auto k: from[cur])
    {
        // cout<<k.first<<" "<<k.second<<'\n';
        if(vst[k.second]) continue;
        pair<int,int>ans;
        pair<int,int>val_x = get_cord(k.second);
        pair<int,int>val_diff = seperate_cord(k.first);
        if(val_x != make_pair(1e9, 1e9))
        {
            ans.first = val_x.first + val_diff.first;
            ans.second = val_x.second + val_diff.second;
            cord[cur] = ans;
            // cout<<cur<<" "<<cord[cur].first<<" "<<cord[cur].second<<'\n';
            return ans;
        }
    }
    for(auto k: between[cur])
    {
        // cout<<k.first<<" "<<k.second<<'\n';
        if(vst[k.first] || vst[k.second]) continue;
        pair<int,int>ans;
        pair<int,int>val_x = get_cord(k.first);
        pair<int,int>val_y = get_cord(k.second);
        if(val_x != make_pair(1e9, 1e9) && val_y != make_pair(1e9, 1e9))
        {
            ans.first = (val_x.first + val_y.first)/2;
            ans.second = (val_x.second + val_y.second)/2;
            cord[cur] = ans;
            // cout<<cur<<" "<<cord[cur].first<<" "<<cord[cur].second<<'\n';
            return ans;
        }
    }
    for(auto k: rev_between[cur])
    {
        // cout<<k.first<<" "<<k.second<<'\n';
        if(vst[k.first] || vst[k.second]) continue;
        pair<int,int>ans;
        pair<int,int>val_x = get_cord(k.first);
        pair<int,int>val_y = get_cord(k.second);
        if(val_x != make_pair(1e9, 1e9) && val_y != make_pair(1e9, 1e9))
        {
            ans.first = val_x.first*2 - val_y.first;
            ans.second = val_x.second*2 - val_y.second;
            cord[cur] = ans;
            // cout<<cur<<" "<<cord[cur].first<<" "<<cord[cur].second<<'\n';
            return ans;
        }
    }
    // cout<<cur<<" "<<1e9<<" "<<1e9<<'\n';
    return make_pair(1e9, 1e9);
}

int main()
{
    freopen("day7_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    string s;
    while(getline(cin, s))
    {
        stringstream ss(s);
        string node; ss>>node;
        string tmp_is; ss>>tmp_is;
        string type; ss>>type;
        if(type == "at")
        {
            string tmp_cord; ss>>tmp_cord;
            cord[node] = seperate_cord(tmp_cord);
            // cout<<"cord: "<<cord[node].first<<" "<<cord[node].second<<'\n';
        }
        else if(type == "between")
        {
            string tmp_a; ss>>tmp_a;
            string tmp_and; ss>>tmp_and;
            string tmp_b; ss>>tmp_b;
            between[node].push_back({tmp_a, tmp_b});
            rev_between[tmp_a].push_back({node, tmp_b});
            rev_between[tmp_b].push_back({node, tmp_a});
            // cout<<tmp_a<<" "<<tmp_b<<'\n';
        }
        else
        {
            string tmp_cord = type;
            string tmp_from; ss>>tmp_from;
            string tmp_x; ss>>tmp_x;
            from[node].push_back({tmp_cord, tmp_x});
            for(int i=0; i<tmp_cord.size(); i+=1)
            {
                if(tmp_cord[i] == '-') tmp_cord[i] = '+';
                else if(tmp_cord[i] == '+') tmp_cord[i] = '-';
            }
            from[tmp_x].push_back({tmp_cord, node});
            // cout<<tmp_cord<<" "<<tmp_x<<'\n';
        }
    }
    // for(auto [i,j]: cord)
    // {
    //     cout<<i<<" "<<j.first<<" "<<j.second<<'\n';
    // }
    // pair<int,int>ans = get_cord("SHOVEL");
    // cout<<ans.first<<","<<ans.second<<'\n';
    vst.clear();
    pair<int,int>ans1 = get_cord("X");
    cout<<ans1.first<<","<<ans1.second<<'\n';
}