class Solution {
private:
    vector<int> topoSort(int n, vector<vector<int>>& adj,
                         vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for(int i=0;i<n;i++){
            if(indegree[i]==0)
                q.push(i);
        }

        while(!q.empty()){
            int node=q.front();
            q.pop();
            ans.push_back(node);

            for(auto& it:adj[node]){
                indegree[it]--;

                if(indegree[it]==0)
                    q.push(it);
            }
        }

        if(ans.size()!=n)
            return {};

        return ans;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for(int i=0;i<n;i++){
            if(group[i]==-1)
                group[i]=m++;
        }

        vector<vector<int>> itemAdj(n),groupAdj(m);
        vector<int> itemIndegree(n,0),groupIndegree(m,0);

        for(int i=0;i<n;i++){
            for(auto& prev:beforeItems[i]){
                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                if(group[prev]!=group[i]){
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> items=topoSort(n,itemAdj,itemIndegree);
        vector<int> groups=topoSort(m,groupAdj,groupIndegree);

        if(items.empty() || groups.empty())
            return {};

        vector<vector<int>> bucket(m);

        for(auto& it:items)
            bucket[group[it]].push_back(it);

        vector<int> ans;

        for(auto& g:groups){
            for(auto& it:bucket[g])
                ans.push_back(it);
        }

        return ans;
    }
};
