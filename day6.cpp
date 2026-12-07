#include<bits/stdc++.h>
using namespace std;
vector<int>adj[100005];
int rnk[100005];
vector<int>a;

void bfs(int max_a, int ini)
{
    vector<bool>vst(max_a+5, 0);
    queue<int>q; q.push(ini);
    vst[ini] = 1; rnk[ini] = 1;
    while(!q.empty())
    {
        int cur = q.front();
        // cout<<cur<<'\n';
        q.pop();
        for(int i: adj[cur])
        {
            if(!vst[i])
            {
                rnk[i] = rnk[cur] + 1;
                // cout<<i<<" "<<rnk[i]<<'\n';
                q.push(i); vst[i] = 1;
            }
        }
    }
}

int sub1(vector<int>a, int n, int max_a)
{
    vector<int>edges;
    for(int i=1; i<=n; i+=1)
    {
        if(adj[a[i]].size() == 2) edges.push_back(a[i]);
    }
    set<int>ans;
    bfs(max_a, edges[0]);
    for(int i=1; i<=n; i+=1)
    {
        if(rnk[a[i]] == sqrt(n)) ans.insert(a[i]);
    }
    for(int j=1; j<=3; j+=1)
    {
        bfs(max_a, edges[j]);
        set<int>ans1;
        for(int i=1; i<=n; i+=1)
        {
            if(rnk[a[i]] == sqrt(n)) ans1.insert(a[i]);
        }
        vector<int>eras;
        for(auto i: ans)
        {
            if(ans1.find(i) == ans1.end()) eras.push_back(i);
        }
        for(auto i: eras) ans.erase(i);
    }
    return *ans.begin();
}

pair<int,int>cord[100005], fake_cord[100005], target[15];
void fill__cord_edges(int max_a, int ini, bool swp, vector<bool>vst)
{
    queue<int>q;
    if(swp) swap(adj[ini][0], adj[ini][1]);
    cord[adj[ini][0]] = {0, 1}; cord[adj[ini][1]] = {1, 0};
    vst[ini] = 1;
    q.push(adj[ini][0]); vst[adj[ini][0]] = 1;
    while(!q.empty())
    {
        int cur = q.front(); q.pop();
        // cout<<cur<<'\n';
        if(adj[cur].size() == 2) break;
        for(auto i: adj[cur])
        {
            if(!vst[i] && adj[i].size() <= 3)
            {
                q.push(i); vst[i] = 1;
                cord[i].first = 0;
                cord[i].second = cord[cur].second + 1;
                // cout<<cord[i].first<<" "<<cord[i].second<<'\n';
            } 
        }
    }
    q.push(adj[ini][1]); vst[adj[ini][1]] = 1;
    while(!q.empty())
    {
        int cur = q.front(); q.pop();
        // cout<<cur<<'\n';
        if(adj[cur].size() == 2) break;
        for(auto i: adj[cur])
        {
            if(!vst[i] && adj[i].size() <= 3)
            {
                q.push(i); vst[i] = 1;
                cord[i].second = 0;
                cord[i].first = cord[cur].first + 1;
                // cout<<cord[i].first<<" "<<cord[i].second<<'\n';
            } 
        }
    }
}

void fill_cord(int max_a, int ini, bool swp)
{
    vector<bool>vst(max_a+5, 0); queue<int>q; 
    q.push(ini); vst[ini] = 1;
    cord[ini] = {0, 0}; fill__cord_edges(max_a, ini, swp, vst);
    while(!q.empty())
    {
        int tmp_x = 0; bool descend = 0;
        int cur = q.front(); q.pop();
        // cout<<cur<<'\n';
        if(cord[cur] == make_pair(-1, -1))
        {
            // cout<<cur<<'\n';
            for(auto i: adj[cur])
            {
                if(cord[i] != make_pair(-1, -1))
                {
                    // cout<<cur<<" "<<i<<'\n';
                    // cout<<cur<<" "<<i<<" "<<cord[i].first<<" "<<cord[i].second<<'\n';
                    cord[cur].first = max(cord[cur].first, cord[i].first);
                    cord[cur].second = max(cord[cur].second, cord[i].second);
                }
            }
            // cout<<"cur: "<<cur<<" "<<cord[cur].first<<" "<<cord[cur].second<<'\n';
        }
        for(int i: adj[cur])
        {
            if(!vst[i])
            {
                vst[i] = 1; q.push(i);
            }
        }
    }
}

string sub2(vector<int>a, int n, int max_a, int target_id)
{
    target[1] = {47,30}; target[2] = {29,59}; target[3] = {56,35};
    vector<int>edges;
    for(int i=1; i<=n; i+=1)
    {
        if(adj[a[i]].size() == 2) edges.push_back(a[i]);
    }
    for(int o=0; o<4; o+=1)
    {
        for(int swp=0; swp<=1; swp+=1)
        {
            for(int i=1; i<=max_a; i+=1) cord[i] = fake_cord[i] = {-1, -1};
            fill_cord(max_a, edges[o], swp);
            // for(int i=1; i<=9; i+=1) cout<<i<<" "<<cord[i].first<<" "<<cord[i].second<<'\n';
            fake_cord[1] = target[1];
            for(int i=1; i<=n; i+=1)
            {
                int diff_first = cord[a[i]].first - cord[1].first; 
                int diff_second = cord[a[i]].second - cord[1].second;
                fake_cord[a[i]].first = diff_first + fake_cord[1].first;
                fake_cord[a[i]].second = diff_second + fake_cord[1].second;
            }
            // cout<<1<<" "<<fake_cord[1].first<<" "<<fake_cord[1].second<<'\n';
            // cout<<2<<" "<<fake_cord[2].first<<" "<<fake_cord[2].second<<'\n';
            // cout<<3<<" "<<fake_cord[3].first<<" "<<fake_cord[3].second<<'\n';
            if(fake_cord[1] == target[1] && fake_cord[2] == target[2] && fake_cord[3] == target[3])
            {
                pair<int,int>tmp = fake_cord[target_id];
                // cout<<tmp.first<<" "<<tmp.second<<'\n';
                string ans = to_string(tmp.first) + "," + to_string(tmp.second);
                return ans;
            }
        }
    }
    return "nothing";
}

int main()
{
    freopen("day6_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    int max_a = 0, n;
    string s;
    set<int>tmp_a;
    while(cin>>s)
    {
        s.push_back(',');
        bool fi = 0;
        string cur, x;
        for(int i=0; i<s.size(); i+=1)
        {
            if(fi == 0)
            {
                if(s[i]>'9' || s[i]<'0')
                {
                    fi = 1;
                    tmp_a.insert(stoi(x));
                    max_a = max(max_a, stoi(x));
                }
                else x += s[i];
            }
            else
            {
                if(s[i]>'9' || s[i]<'0')
                {
                    tmp_a.insert(stoi(cur));
                    max_a = max(max_a, stoi(cur));
                    adj[stoi(x)].push_back(stoi(cur));
                    adj[stoi(cur)].push_back(stoi(x));
                    cur = "";
                }
                else cur += s[i];
            }
        }
    }
    for(auto i: tmp_a) a.push_back(i);
    n = a.size();
    reverse(a.begin(), a.end());
    a.push_back(-1);
    reverse(a.begin(), a.end());
    cout<<sub1(a, n, max_a)<<'\n'<<sub2(a, n, max_a, 2026);
}