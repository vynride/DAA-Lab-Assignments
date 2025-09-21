#include<iostream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

class Box {
public:
    int val;
    char dir;
};

void printMatrix(const vector<vector<Box>>& boxes, int xLen, int yLen, const string& x, const string& y);
void printLCS(const string& a, const vector<vector<Box>>& boxes, int i, int j);

int main(void) {
    string x, y;
    cout << "Enter DNA sequence X: ";
    cin >> x;

    cout << "Enter DNA sequence Y: ";
    cin >> y;
    cout << endl;

    int xLen = x.length();
    int yLen = y.length();

    if (xLen == 0 || yLen == 0) {
        cout << "Final cost of LCS: " << 0 << endl;
        cout << "LCS is: " << endl;
        return 0;
    }

    vector<vector<Box>> boxes(xLen + 1, vector<Box>(yLen + 1));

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
            if (x[i - 1] == y[j - 1]) {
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

    cout << "Cost matrix with all costs and direction:" << endl;
    printMatrix(boxes, xLen, yLen, x, y);
    cout << endl;

    cout << "Final cost of LCS: " << boxes[xLen][yLen].val << endl;

    cout << "LCS is: ";
    printLCS(x, boxes, xLen, yLen);
    cout << endl;

    return 0;
}

void printMatrix(const vector<vector<Box>>& boxes, int xLen, int yLen, const string& x, const string& y) {
    cout << "      ";
    for (int j = 0; j < yLen; ++j) {
        cout.width(4);
        cout << left << y[j];
    }
    cout << endl;

    for (int i = 0; i <= xLen; i++) {
        if (i > 0) {
            cout << x[i-1] << " ";
        } else {
            cout << "  ";
        }
        for (int j = 0; j <= yLen; j++) {
            cout.width(4);
            cout << left << (to_string(boxes[i][j].val) + "/" + boxes[i][j].dir);
        }
        cout << endl;
    }
}

void printLCS(const string& a, const vector<vector<Box>>& boxes, int i, int j) {
    if (i == 0 || j == 0) {
        return;
    }
    if (boxes[i][j].dir == 'd') {
        printLCS(a, boxes, i - 1, j - 1);
        cout << a[i - 1];
    }
    else if (boxes[i][j].dir == 'u') {
        printLCS(a, boxes, i - 1, j);
    }
    else {
        printLCS(a, boxes, i, j - 1);
    }
}
