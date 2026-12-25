class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& grid) {
        
        int n = grid.size();

        int firstMin = INT_MAX;
        int secondMin = INT_MAX;
        int firstIndex = -1;

        for(int j = 0; j < n; j++){

            if(grid[0][j] < firstMin){

                secondMin = firstMin;
                firstMin = grid[0][j];
                firstIndex = j;

            }
            else if(grid[0][j] < secondMin){

                secondMin = grid[0][j];

            }

        }

        for(int i = 1; i < n; i++){

            int newFirst = INT_MAX;
            int newSecond = INT_MAX;
            int newFirstIndex = -1;

            for(int j = 0; j < n; j++){

                int val = grid[i][j];

                if(j == firstIndex){

                    val += secondMin;

                }
                else{

                    val += firstMin;

                }

                if(val < newFirst){

                    newSecond = newFirst;
                    newFirst = val;
                    newFirstIndex = j;

                }
                else if(val < newSecond){

                    newSecond = val;

                }

            }

            firstMin = newFirst;
            secondMin = newSecond;
            firstIndex = newFirstIndex;

        }

        return firstMin;
        
    }
};
