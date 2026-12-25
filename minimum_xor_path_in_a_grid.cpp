class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        
        int m = grid.size(), n = grid[0].size();
        const int K = 1024;

        vector<bitset<K>> dp(n);

        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                
                if(i == 0 && j == 0){

                    dp[0][grid[0][0]] = true;
                    continue;

                }

                bitset<K> from = dp[j];

                if(j > 0) from |= dp[j - 1];

                dp[j].reset();
                for(int x = 0; x < K; x++){
                    if(from[x]){

                        dp[j][x ^ grid[i][j]] = true;

                    }
                }
            }
        }

        for(int x = 0; x < K; x++){

            if(dp[n - 1][x]) return x;

        }

        return -1;

    }
};
