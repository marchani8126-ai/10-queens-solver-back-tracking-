#include <iostream>
using namespace std;

class CNode {
public:
    char** info;
    CNode* pnxt;
    int    CurrRow;
};

class CStack {
public:
    CNode* pHead = NULL;
    void push(CNode* p) {
        p->pnxt = pHead;
        pHead = p;
    }
    CNode* pop() {
        CNode* p = pHead;
        pHead = pHead->pnxt;
        p->pnxt = NULL;
        return p;
    }
};

CNode* CreatInit(int n) {
    CNode* pnn = new CNode();
    pnn->info = new char* [n];
    for (int r = 0; r < n; r++) {
        pnn->info[r] = new char[n];
        for (int c = 0; c < n; c++) {
            pnn->info[r][c] = ' ';
        }
    }
    pnn->CurrRow = 0;
    pnn->pnxt = NULL;
    return pnn;
}

void DeleteNode(CNode* p, int n) {
    for (int r = 0; r < n; r++) {
        delete[] p->info[r];
    }
    delete[] p->info;
    delete p;
}

int GoodChild(CNode* p, int c, int n) {
    int r = p->CurrRow - 1;
    int ctbad = 0;

    for (int i = 0; i < r; i++) {
        int d = r - i;
        if (p->info[i][c] == 'Q') {
            ctbad = 1;//bel tool
        }
        if (c - d >= 0 && p->info[i][c - d] == 'Q') {
            ctbad = 1;//diagonal el 4emal
        }
        if (c + d < n && p->info[i][c + d] == 'Q') {
            ctbad = 1; //diagonal el yemin
        }
    }
    if (ctbad == 0) {
        return 1;
    }
    else { return 0; }
}

void PrintBoard(CNode* p, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            cout << p->info[r][c] << '|';
        }
        cout << endl;
    }
    cout << endl;
}

void HappyFamily(CNode* pFthr, CStack& S, int& sol, int n) {
    for (int ch = 0; ch < n; ch++) {
        CNode* pnn = new CNode();

        pnn->info = new char* [n];
        for (int r = 0; r < n; r++) {
            pnn->info[r] = new char[n];
            for (int c = 0; c < n; c++) {
                pnn->info[r][c] = pFthr->info[r][c];
            }
        }

        pnn->CurrRow = pFthr->CurrRow;
        pnn->info[pnn->CurrRow][ch] = 'Q';
        pnn->CurrRow++;
        pnn->pnxt = NULL;

        if (GoodChild(pnn, ch, n) == 1) {
            if (pnn->CurrRow == n) {
                sol++;
                PrintBoard(pnn, n);
                DeleteNode(pnn, n);
                break;
            }
            else {
                S.push(pnn);
            }
        }
        else {
            cout << endl << "false" << endl;
            DeleteNode(pnn, n);
        }
    }
    DeleteNode(pFthr, n);
}

void BK(int& sol, int n) {
    CStack S;
    CNode* pnn;
    CNode* pFthr;

    pnn = CreatInit(n);
    S.push(pnn);
    while (S.pHead != NULL) {
        pFthr = S.pop();
        HappyFamily(pFthr, S, sol, n);
    }
}

void main() {
    int sol = 0, n = 0;
    cin >> n;

    BK(sol, n);
    cout << endl << "there is " << sol << " solutions";
}