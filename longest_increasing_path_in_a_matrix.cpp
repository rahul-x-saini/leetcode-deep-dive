class Solution {
private:

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

public:

    int dfs(int r, int c, int m, int n, vector<vector<int>>& matrix, vector<vector<int>>& dp){

        if(dp[r][c] != 0) return dp[r][c];

        int best = 1;
        for(int i = 0; i < 4; i++){

            int nr = r + dr[i];
            int nc = c + dc[i];

            if(nr >= 0 && nr < m && nc >= 0 && nc < n && matrix[nr][nc] > matrix[r][c]){
                best = max(best, 1 + dfs(nr, nc, m, n, matrix, dp));
            }

        }
        return dp[r][c] = best;

    }

    int longestIncreasingPath(vector<vector<int>>& matrix) {
        
        int m = matrix.size();
        int n = matrix[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        int ans = 0;
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){

                ans = max(ans, dfs(i, j, m, n, matrix, dp));

            }
        }
        return ans;

    }
};
