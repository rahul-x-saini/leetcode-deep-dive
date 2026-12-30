class Solution {
public:
    int numRollsToTarget(int n, int k, int target) {
        
        int mod = 1e9 + 7;

        vector<int> dp(target + 1, 0);
        dp[0] = 1;

        for(int i = 1; i <= n; i++){
            vector<int> curr(target + 1, 0);

            for(int t = i; t <= min(target, i * k); t++){
                for(int face = 1; face <= min(k, t - i + 1); face++){

                    curr[t] = (curr[t] + dp[t - face]) % mod;

                }
            }

            dp = curr;
        }

        return dp[target];

    }
};
