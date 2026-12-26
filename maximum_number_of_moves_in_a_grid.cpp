class Solution {
public:
    int maxMoves(vector<vector<int>>& grid) {
        
        int m = grid.size();
        int n = grid[0].size();

        vector<int> dp(m, 0);

        for(int j = n - 2; j >= 0; j--){
            
            int prev = 0;

            for(int i = 0; i < m; i++){

                int best = 0;

                if(i > 0 && grid[i - 1][j + 1] > grid[i][j]){

                    best = max(best, 1 + prev);


                }

                if(grid[i][j + 1] > grid[i][j]){

                    best = max(best, 1 + dp[i]);

                }

                if(i + 1 < m && grid[i + 1][j + 1] > grid[i][j]){

                    best = max(best, 1 + dp[i + 1]);

                }

                prev = dp[i];
                dp[i] = best;

            }

        }

        return *max_element(dp.begin(), dp.end());
        
    }
};
