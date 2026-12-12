// Whenever a problem requires finding the shortest distance from multiple possible sources to a target in an unweighted graph, initialize all valid sources in a single queue and perform Multi-Source BFS instead of running BFS separately from each source.
// If the graph is bidirectional and there is only one target, consider starting BFS from the target and finding the nearest valid source.
// Whenever directions are represented using bitmasking, ensure that the direction arrays follow exactly the same order as the corresponding bit positions
// TC-O(N*M) SC-O(N*M)
class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {

        int n=grid.size(), m=grid[0].size();

        // Source and destination coordinates.
        int sr=-1, sc=-1, dr=target[0], dc=target[1];

        // Queue stores {row, column, number of steps}.
        queue<vector<int>>q;

        // Common visited matrix for all starting points.
        vector<vector<int>>visited(n,vector<int>(m,0));

        // Identify valid entry points along the left and right boundaries.
        for(int i=0; i<n; i++){

            // Bit 3 represents the left direction.
            // (1 << 3) = 8
            // Check whether the cell has a left opening and is unvisited.
            if(!visited[i][0] and (grid[i][0] & (1<<3))) {
                sr=i;
                sc=0;

                // Entering the grid from outside requires one step.
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            } 

            // Bit 1 represents the right direction.
            // (1 << 1) = 2
            if(!visited[i][m-1] and (grid[i][m-1] & (1<<1))){
                sr=i;
                sc=m-1;
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            }
        }

        // Identify valid entry points along the top and bottom boundaries.
        for(int i=0; i<m; i++){

            // Bit 0 represents the upward direction.
            // (1 << 0) = 1
            if(!visited[0][i] and (grid[0][i] & (1<<0))){
                sr=0;
                sc=i;
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            }

            // Bit 2 represents the downward direction.
            // (1 << 2) = 4
            if(!visited[n-1][i] and (grid[n-1][i] & (1<<2))){
                sr=n-1;
                sc=i;
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            }
        }

        // Direction arrays follow the same order as the bit positions.
        // Bit 0 -> Up    (-1,  0)
        // Bit 1 -> Right ( 0,  1)
        // Bit 2 -> Down  ( 1,  0)
        // Bit 3 -> Left  ( 0, -1)
        vector<int>rowArr = {-1,0,1,0};
        vector<int>colArr = {0,1,0,-1};

        // Perform Multi-Source BFS from all valid boundary entry points.
        while(!q.empty()){

            // Extract the current cell and its distance.
            int r=q.front()[0];
            int c=q.front()[1];
            int step = q.front()[2];

            q.pop();

            // BFS explores cells in increasing order of distance.
            // The first occurrence of the target gives the minimum steps.
            if(r==dr and c==dc){
                return step;
            }

            // Explore all four possible movement directions.
            for(int i=0; i<4; i++){

                int row=rowArr[i];
                int col=colArr[i];

                // Generate the bitmask for the ith direction using (1 << i).
                // Bitwise AND checks whether that direction is open.
                // If the corresponding bit is not set, skip the direction.
                if((grid[r][c] & (1<<i)) == 0) continue;

                // Calculate the neighboring cell coordinates.
                int newR = r+row;
                int newC = c+col;

                // Check whether the neighboring cell is within the grid
                // and has not been visited previously.
                if(newR>=0 and newR<n and newC>=0 and newC<m and !visited[newR][newC]){

                    // Moving to an adjacent cell requires one additional step.
                    q.push({newR,newC,step+1});

                    // Mark the cell as visited during insertion
                    // to prevent duplicate processing.
                    visited[newR][newC]=1;
                }
            }
        }

        // Target is unreachable from all valid boundary entry points.
        return -1;
    }
};


//without comment
class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        int n=grid.size(), m=grid[0].size();
        int sr=-1, sc=-1, dr=target[0], dc=target[1];

        queue<vector<int>>q;
        vector<vector<int>>visited(n,vector<int>(m,0));
        for(int i=0; i<n; i++){

            if(!visited[i][0] and grid[i][0]&8) {
                sr=i;
                sc=0;
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            } 

            if(!visited[i][m-1] and grid[i][m-1]&2){
                sr=i;
                sc=m-1;
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            }
        }

        for(int i=0; i<m; i++){

            if(!visited[0][i] and (grid[0][i] & 1)){
                sr=0;
                sc=i;
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            }

            if(!visited[n-1][i] and grid[n-1][i] & 4){
                sr=n-1;
                sc=i;
                q.push({sr,sc,1});
                visited[sr][sc]=1;
            }
        }

        vector<int>rowArr = {-1,0,1,0};
        vector<int>colArr = {0,1,0,-1};

        while(!q.empty()){

            int r=q.front()[0];
            int c=q.front()[1];
            int step = q.front()[2];

            q.pop();
            
            if(r==dr and c==dc){
                return step;
            }
            

            for(int i=0; i<4; i++){
                int row=rowArr[i];
                int col=colArr[i];

                if((grid[r][c] & (1<<i)) == 0) continue;

                int newR = r+row;
                int newC = c+col;

                if(newR>=0 and newR<n and newC>=0 and newC<m and !visited[newR][newC]){
                    q.push({newR,newC,step+1});
                    visited[newR][newC]=1;
                }
            }
        }

        return -1;
    }
};


