class Solution {
public:
    int catMouseGame(vector<vector<int>>& graph) {
        
        int n = graph.size();

        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(2, 0)));
        vector<vector<vector<int>>> degree(n, vector<vector<int>>(n, vector<int>(2, 0)));

        queue<array<int, 3>> q;

        for(int m = 0; m < n; m++){
            for(int c = 1; c < n; c++){

                degree[m][c][0] = graph[m].size();

                for(int next : graph[c]){

                    if(next != 0) degree[m][c][1]++;

                }
            }
        }

        for(int pos = 1; pos < n; pos++){

            dp[0][pos][1] = 1;

            q.push({0, pos, 1});

        }

        for(int pos = 1; pos < n; pos++){
            for(int turn = 0; turn < 2; turn++){

                dp[pos][pos][turn] = 2;
                q.push({pos, pos, turn});

            }
        }

        while(!q.empty()){

            auto [m, c, turn] = q.front();
            q.pop();

            int winner = dp[m][c][turn];

            if(turn == 1){
                for(int prevMouse : graph[m]){

                    int pm = prevMouse;
                    int pc = c;
                    int prevTurn = 0;

                    if (dp[pm][pc][prevTurn] != 0) continue;

                    if(winner == 1){

                        dp[pm][pc][prevTurn] = 1;
                        q.push({pm, pc, prevTurn});

                    }
                    else{
                        degree[pm][pc][prevTurn]--;
                        if(degree[pm][pc][prevTurn] == 0){

                            dp[pm][pc][prevTurn] = 2;
                            q.push({pm, pc, prevTurn});

                        }
                    }
                }
            }
            else{
                for(int prevCat : graph[c]){

                    if(prevCat == 0) continue;

                    int pm = m;
                    int pc = prevCat;
                    int prevTurn = 1;

                    if(dp[pm][pc][prevTurn] != 0) continue;

                    if(winner == 2){

                        dp[pm][pc][prevTurn] = 2;
                        q.push({pm, pc, prevTurn});

                    }
                    else{
                        degree[pm][pc][prevTurn]--;
                        if(degree[pm][pc][prevTurn] == 0){

                            dp[pm][pc][prevTurn] = 1;
                            q.push({pm, pc, prevTurn});

                        }
                    }
                }
            }
        }

        return dp[1][2][0];

    }
};
