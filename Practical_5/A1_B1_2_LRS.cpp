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

void printMatrix(const vector<vector<Box>>& boxes, int sLen, const string& s);
void printLRS(const string& a, const vector<vector<Box>>& boxes, int i, int j);

int main(void) {
    string s;
    cout << "Enter the string: ";
    cin >> s;
    cout << endl;

    int sLen = s.length();

    if (sLen == 0) {
        cout << "Length of LRS: " << 0 << endl;
        cout << "LRS is: " << endl;
        return 0;
    }

    string x = s;
    string y = s;

    vector<vector<Box>> boxes(sLen + 1, vector<Box>(sLen + 1));

    for (int i = 0; i <= sLen; i++) {
        boxes[i][0].val = 0;
        boxes[i][0].dir = 'h';
    }

    for (int j = 0; j <= sLen; j++) {
        boxes[0][j].val = 0;
        boxes[0][j].dir = 'h';
    }

    for (int i = 1; i <= sLen; i++) {
        for (int j = 1; j <= sLen; j++) {
            if (x[i - 1] == y[j - 1] && i != j) {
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
    printMatrix(boxes, sLen, s);
    cout << endl;

    cout << "Length of LRS: " << boxes[sLen][sLen].val << endl;

    cout << "LRS is: ";
    printLRS(s, boxes, sLen, sLen);
    cout << endl;

    return 0;
}

void printMatrix(const vector<vector<Box>>& boxes, int sLen, const string& s) {
    cout << "      ";
    for (int j = 0; j < sLen; ++j) {
        cout.width(4);
        cout << left << s[j];
    }
    cout << endl;

    for (int i = 0; i <= sLen; i++) {
        if (i > 0) {
            cout << s[i-1] << " ";
        } else {
            cout << "  ";
        }
        for (int j = 0; j <= sLen; j++) {
            cout.width(4);
            cout << left << (to_string(boxes[i][j].val) + "/" + boxes[i][j].dir);
        }
        cout << endl;
    }
}

void printLRS(const string& a, const vector<vector<Box>>& boxes, int i, int j) {
    if (i == 0 || j == 0) {
        return;
    }
    if (boxes[i][j].dir == 'd') {
        printLRS(a, boxes, i - 1, j - 1);
        cout << a[i - 1];
    }
    else if (boxes[i][j].dir == 'u') {
        printLRS(a, boxes, i - 1, j);
    }
    else {
        printLRS(a, boxes, i, j - 1);
    }
}
