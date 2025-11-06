#include <bits/stdc++.h>
using namespace std;

int N;
int delay_ms;
vector<int> pos;
bool stopAfterFirst = false;

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

void printBoard(int colHighlight = -1, int rowHighlight = -1, const string &action = "") {
    clearScreen();
    cout << "N-Queens Visualizer (N=" << N << ")    Delay: " << delay_ms << " ms\n";
    if (!action.empty()) cout << action << "\n\n";
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (pos[c] == r) cout << " Q ";
            else cout << " . ";
        }
        cout << "\n";
    }
    cout << "\nControls: press Ctrl+C to exit.\n";
    cout.flush();
    this_thread::sleep_for(chrono::milliseconds(delay_ms));
}

bool isSafe(int col, int row) {
    for (int c = 0; c < col; ++c) {
        int r = pos[c];
        if (r == row) return false;
        if (abs(r - row) == abs(c - col)) return false;
    }
    return true;
}

int solutionsFound = 0;

void solve(int col) {
    if (col == N) {
        ++solutionsFound;
        printBoard(-1,-1, string("Solution #") + to_string(solutionsFound));
        if (stopAfterFirst) exit(0);
        return;
    }
    for (int row = 0; row < N; ++row) {
        printBoard(col, row, string("Trying to place queen at (row=") + to_string(row) + ", col=" + to_string(col) + ")");
        if (isSafe(col, row)) {
            pos[col] = row;
            printBoard(col, row, string("Placed queen at (row=") + to_string(row) + ", col=" + to_string(col) + ")");
            solve(col + 1);
            pos[col] = -1;
            printBoard(col, row, string("Backtracking from (row=") + to_string(row) + ", col=" + to_string(col) + ")");
        } else {
            printBoard(col, row, string("Conflict at (row=") + to_string(row) + ", col=" + to_string(col) + ")");
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "Enter board size N (e.g., 8): ";
    if (!(cin >> N)) return 0;
    if (N < 1) return 0;
    cout << "Enter delay between steps in milliseconds (e.g., 200): ";
    if (!(cin >> delay_ms)) delay_ms = 200;
    cout << "Stop after first solution? (1 = yes, 0 = no): ";
    int t;
    if (!(cin >> t)) t = 1;
    stopAfterFirst = (t != 0);
    pos.assign(N, -1);
    printBoard(-1,-1,"Starting visualization...");
    solve(0);
    cout << "\nAll done. Total solutions found: " << solutionsFound << "\n";
    return 0;
}

