class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {

        vector<int> dp(matrix[0].begin(), matrix[0].end());

        int n = matrix.size();
        for(int i = 1; i < n; i++){

            vector<int> curr(n);
            for(int j = 0; j < n; j++){

                int mini = dp[j];

                if(j > 0) mini = min(mini, dp[j-1]);
                if(j < n-1) mini = min(mini, dp[j+1]);

                curr[j] = matrix[i][j] + mini;

            }
            dp = curr;

        }
        return *min_element(dp.begin(), dp.end());

    }
};
