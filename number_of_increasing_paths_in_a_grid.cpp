class Solution {
private:
    
    int mod = 1e9 + 7;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

public:

    int dfs(int i, int j, int m, int n, vector<vector<int>>& grid, vector<vector<int>>& mem){

        if(mem[i][j] != 0) return mem[i][j];

        mem[i][j] = 1;
        for(int k = 0; k < 4; k++) {

            int r = i + dr[k];
            int c = j + dc[k];

            if(r >= 0 && r < m && c >= 0 && c < n && grid[r][c] > grid[i][j]) {
                mem[i][j] = (mem[i][j] + dfs(r, c, m, n, grid, mem)) % mod;
            }

        }
        return mem[i][j];

    }

    int countPaths(vector<vector<int>>& grid) {

        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> mem(m, vector<int>(n, 0));

        int ans = 0;
        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {

                ans = (ans + dfs(i, j, m, n, grid, mem)) % mod;
            }
        }
        return ans;

    }
};
