class Solution {
public:
    bool canMouseWin(vector<string>& grid, int catJump, int mouseJump) {
        
        int m = grid.size();
        int n = grid[0].size();
        int N = m * n;

        int mouse, cat, food;

        vector<vector<int>> mouseMoves(N);
        vector<vector<int>> catMoves(N);

        int dx[4] = {0, 0, 1, -1};
        int dy[4] = {1, -1, 0, 0};

        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){

                if(grid[i][j] == '#') continue;

                int pos = i * n + j;

                if (grid[i][j] == 'M') mouse = pos;
                if (grid[i][j] == 'C') cat = pos;
                if (grid[i][j] == 'F') food = pos;

                mouseMoves[pos].push_back(pos);
                catMoves[pos].push_back(pos);

                for(int k = 0; k < 4; k++){

                    for(int step = 1; step <= mouseJump; step++){

                        int x = i + dx[k] * step;
                        int y = j + dy[k] * step;

                        if(x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == '#') break;

                        mouseMoves[pos].push_back(x * n + y);

                    }

                    for(int step = 1; step <= catJump; step++){

                        int x = i + dx[k] * step;
                        int y = j + dy[k] * step;

                        if(x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == '#') break;

                        catMoves[pos].push_back(x * n + y);

                    }
                }
            }
        }

        vector<vector<vector<int>>> dp(N, vector<vector<int>>(N, vector<int>(2, 0)));
        vector<vector<vector<int>>> degree(N, vector<vector<int>>(N, vector<int>(2, 0)));

        queue<array<int, 3>> q;

        for(int a = 0; a < N; a++){
            for(int b = 0; b < N; b++){

                if(mouseMoves[a].empty() || catMoves[b].empty()) continue;

                degree[a][b][0] = mouseMoves[a].size();
                degree[a][b][1] = catMoves[b].size();

            }
        }

        for(int i = 0; i < N; i++){

            if(mouseMoves[i].empty() || i == food) continue;

            dp[food][i][1] = 1;
            q.push({food, i, 1});

            dp[i][food][0] = 2;
            q.push({i, food, 0});

            dp[i][i][0] = 2;
            q.push({i, i, 0});

            dp[i][i][1] = 2;
            q.push({i, i, 1});

        }

        while(!q.empty()){

            auto [a, b, turn] = q.front();
            q.pop();

            int winner = dp[a][b][turn];

            int prevTurn = turn ^ 1;

            if(turn == 1){
                for(int prevMouse : mouseMoves[a]){

                    int pm = prevMouse;
                    int pc = b;

                    if(dp[pm][pc][prevTurn] != 0) continue;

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
                for(int prevCat : catMoves[b]){

                    int pm = a;
                    int pc = prevCat;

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

        return dp[mouse][cat][0] == 1;

    }
};
