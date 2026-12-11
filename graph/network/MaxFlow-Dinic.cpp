#pragma once
#include<vector>
#include<queue>
#include<algorithm>
using std::vector;
using std::queue;
struct MaxFlow
{
    static constexpr int INF=0x3f3f3f3f;
    struct node_t
    {
        int v,w,nxt;
        node_t()=default;
        node_t(int v,int w,int nxt):v(v),w(w),nxt(nxt){}
    };
    int n,s,t;
    vector<node_t>edge;
    vector<int>head;
    vector<int>cur;
    vector<int>div;
    MaxFlow(int n):n(n),head(n+1,-1),cur(n+1),div(n+1){}
    void addedge(int u,int v,int w)
    {
        edge.emplace_back(v,w,head[u]);
        head[u]=edge.size()-1;
    }
    void addflow(int u,int v,int w)
    {
        addedge(u,v,w);
        addedge(v,u,0);
    }
    bool bfs()
    {
        fill(div.begin(),div.end(),0);
        vector<int>vis(n+1);
        queue<int>q;
        q.emplace(s);
        div[s]=1;
        cur[s]=head[s];
        while(!q.empty())
        {
            int u=q.front();
            q.pop();
            if(vis[u])continue;
            vis[u]=1;
            for(int e=head[u];~e;e=edge[e].nxt)
            {
                auto& [v,w,nxt]=edge[e];
                if(w&&!div[v])
                {
                    div[v]=div[u]+1;
                    cur[v]=head[v];
                    q.emplace(v);
                    if(v==t)return true;
                }
            }
        }
        return false;
    }
    int dfs(int u,int limit)
    {
        if(u==t)return limit;
        int flow=0;
        for(int& e=cur[u];~e;e=edge[e].nxt)
        {
            auto& [v,w,nxt]=edge[e];
            if(flow>=limit)return flow;
            if(div[v]==div[u]+1&&w)
            {
                int addf=dfs(v,std::min(limit-flow,w));
                if(!addf)div[v]=0;
                edge[e  ].w-=addf;
                edge[e^1].w+=addf;
                flow+=addf;
            }
        }
        return flow;
    }
    int dinic()
    {
        int flow=0;
        while(bfs())
        {
            int addf=0;
            while((addf=dfs(s,INF)))flow+=addf;
        }
        return flow;
    }
    int dinic(int s0,int t0)
    {
        s=s0,t=t0;
        return dinic();
    }
};