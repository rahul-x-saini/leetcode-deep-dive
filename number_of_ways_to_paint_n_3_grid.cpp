using ll = long long;

class Solution {
public:
    int numOfWays(int n) {
        const int MOD = 1e9 + 7;

        ll ABA = 6;
        ll ABC = 6;

        for(int i = 2; i <= n; i++){

            ll NextABA = (ABA * 3 + ABC * 2) % MOD;
            ll NextABC = (ABA * 2 + ABC * 2) % MOD;

            ABA = NextABA;
            ABC = NextABC;
            
        }

        return (ABA + ABC) % MOD;
    }
};
