class Solution {
public:

    int firstDfs(int node, int parent, int depth, vector<int>& ans, vector<int>& count, vector<vector<int>>& adj){

        int size = 0;
        ans[0] += depth;

        for(int child : adj[node]){

            if(child == parent) continue;

            size += firstDfs(child, node, depth + 1, ans, count, adj);

        }

        count[node] = size;
        return size + 1;

    }

    void secondDfs(int node, int parent, int n, vector<int>& ans, vector<int>& count, vector<vector<int>>& adj){

        for(int child : adj[node]){

            if(child == parent) continue;

            ans[child] = ans[node] + n - 2 * (1 + count[child]);

            secondDfs(child, node, n, ans, count, adj);

        }

    }

    vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) {
        
        vector<vector<int>> adj(n);

        for(auto& e : edges){

            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);

        }

        vector<int> count(n, 0), ans(n, 0);

        firstDfs(0, -1, 0, ans, count, adj);
        secondDfs(0, -1, n, ans, count, adj);

        return ans;

    }
};
