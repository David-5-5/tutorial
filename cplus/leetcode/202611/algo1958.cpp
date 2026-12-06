#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkMove(vector<vector<char>>& board, int rMove, int cMove, char color) {
        const int dirs[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

        if (board[rMove][cMove] != '.') return false;

        for (auto d : dirs) {
            int len = 0;
            while (true) {
                len ++;
                auto x = rMove + len * d[0], y = cMove + len * d[1];
                if (x<0 || x == 8 || y<0 || y == 8) break;

                if (board[x][y] == '.') break;
                else if (len == 1 && board[x][y] == color) break;
                else if (board[x][y] == color) return true;
            }
        }

        return false;        
    }
};