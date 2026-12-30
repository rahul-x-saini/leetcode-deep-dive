class Solution {
public:
    int shortestPathAllKeys(vector<string>& grid) {
        
        int m = grid.size();
        int n = grid[0].size();

        int sr = 0, sc = 0;
        int totalKeys = 0;

        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){

                char ch = grid[i][j];

                if(ch == '@') sr = i, sc = j;

                if(ch >= 'a' && ch <= 'f'){

                    totalKeys = max(totalKeys, ch - 'a' + 1);
                    
                }
            }
        }
        
        int target = (1 << totalKeys) - 1;

        vector<vector<vector<bool>>> vis(m, vector<vector<bool>>(n, vector<bool>(1 << totalKeys, false)));

        queue<tuple<int,int,int>> q;

        q.push({sr, sc, 0});
        vis[sr][sc][0] = true;

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        int steps = 0;

        while(!q.empty()){

            int sz = q.size();

            while(sz--){

                auto [r, c, keys] = q.front();
                q.pop();

                for(int d = 0; d < 4; d++){

                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if(nr < 0 || nc < 0 || nr >= m || nc >= n) continue;

                    char ch = grid[nr][nc];

                    if(ch == '#') continue;

                    if(ch >= 'A' && ch <= 'F'){

                        if(!(keys & (1 << (ch - 'A')))) continue;

                    }

                    int newKeys = keys;

                    if(ch >= 'a' && ch <= 'f'){

                        newKeys |= (1 << (ch - 'a'));

                    }

                    if(newKeys == target) return ++steps;

                    if(!vis[nr][nc][newKeys]){

                        vis[nr][nc][newKeys] = true;
                        q.push({nr, nc, newKeys});

                    }
                }
            }

            steps++;

        }

        return -1;

    }
};
