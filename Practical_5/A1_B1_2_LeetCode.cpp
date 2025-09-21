class Box {
    public:
        int val;
        char dir;
};

class Solution {
public:
        int longestCommonSubsequence(string text1, string text2) {           

        int xLen = text1.length();
        int yLen = text2.length();

        vector<vector<Box>>boxes(xLen + 1, vector<Box>(yLen + 1));
        for (int i = 0; i <= xLen; i++) {
            boxes[i][0].val = 0;
            boxes[i][0].dir = 'h';
        }

        for (int j = 0; j <= yLen; j++) {
            boxes[0][j].val = 0;
            boxes[0][j].dir = 'h';
        }

        for (int i = 1; i <= xLen; i++) {
            for (int j = 1; j <= yLen; j++) {
                if (text1[i - 1] == text2[j - 1]) {
                    boxes[i][j].dir = 'd';
                    boxes[i][j].val = boxes[i - 1][j - 1].val + 1;
                }

                else {
                    if (boxes[i - 1][j].val >= boxes[i][j - 1].val) {
                        boxes[i][j].dir = 'u';
                        boxes[i][j].val = boxes[i - 1][j].val;
                    }

                    else {
                        boxes[i][j].dir = 's';
                        boxes[i][j].val = boxes[i][j - 1].val;
                    }
                }
            }
        }
        
        return boxes[xLen][yLen].val;

    }

};
