
#include <iostream>
#include <stack>
#include <vector>
#include <cstring>
#include <thread>
#include <chrono>
#include <algorithm>

using namespace std;

#define N 4
#define M 5

class Node {
public:
    int x, y;
    int dir;

    Node(int x, int y)
    {
        this->x = x;
        this->y = y;
        dir = 0;
    }
};

bool visited[N][M];

int sx = 0;
int sy = 0;

int fx = 2;
int fy = 3;

void printStack(stack<Node> s)
{
    cout << "Stack: ";

    if (s.empty()) {
        cout << "(kosong)\n";
        return;
    }

    vector<Node> temp;

    while (!s.empty()) {
        temp.push_back(s.top());
        s.pop();
    }

    for (int i = temp.size() - 1; i >= 0; i--) {
        cout << "(" << temp[i].x << "," << temp[i].y << ")";

        if (i != 0)
            cout << " -> ";
    }

    cout << "\n";
}

string directionName(int d)
{
    switch (d) {
    case 0: return "ATAS";
    case 1: return "KIRI";
    case 2: return "BAWAH";
    case 3: return "KANAN";
    default: return "BACKTRACK";
    }
}

void printMaze(int maze[N][M], int ratX, int ratY)
{
    cout << "\n";

    for (int i = 0; i < N; i++) {

        for (int j = 0; j < M; j++) {

            if (i == ratX && j == ratY)
                cout << "R ";

            else if (i == sx && j == sy)
                cout << "S ";

            else if (i == fx && j == fy)
                cout << "F ";

            else if (maze[i][j] == 0)
                cout << "# ";

            else if (!visited[i][j])
                cout << ". ";

            else
                cout << "1 ";
        }

        cout << endl;
    }

    cout << endl;
}

void printFinalPath(int maze[N][M], vector<pair<int,int>> path)
{
    cout << "\n====================================\n";
    cout << "JALUR SOLUSI AKHIR\n";
    cout << "====================================\n\n";

    bool solution[N][M];
    memset(solution, false, sizeof(solution));

    for (auto p : path)
        solution[p.first][p.second] = true;

    for (int i = 0; i < N; i++) {

        for (int j = 0; j < M; j++) {

            if (i == sx && j == sy)
                cout << "S ";

            else if (i == fx && j == fy)
                cout << "F ";

            else if (maze[i][j] == 0)
                cout << "# ";

            else if (solution[i][j])
                cout << "* ";

            else
                cout << "1 ";
        }

        cout << endl;
    }

    cout << endl;
}

bool isReachable(int maze[N][M])
{
    stack<Node> s;

    visited[sx][sy] = false;

    s.push(Node(sx, sy));

    int step = 1;

    while (!s.empty()) {

        Node temp = s.top();

        int x = temp.x;
        int y = temp.y;
        int d = temp.dir;

        cout << "\n====================================\n";
        cout << "STEP " << step++ << endl;
        cout << "Posisi Tikus : (" << x << "," << y << ")\n";
        cout << "Mencoba arah : " << directionName(d) << endl;

        printStack(s);
        printMaze(maze, x, y);

        this_thread::sleep_for(chrono::milliseconds(500));

        temp.dir++;

        s.pop();
        s.push(temp);

        if (x == fx && y == fy) {

            cout << "\n🎉 TUJUAN DITEMUKAN!\n";

            vector<pair<int,int>> path;

            stack<Node> copy = s;

            while (!copy.empty()) {
                path.push_back(
                    {copy.top().x, copy.top().y}
                );
                copy.pop();
            }

            reverse(path.begin(), path.end());

            cout << "\nJalur yang ditemukan:\n";

            for (int i = 0; i < path.size(); i++) {

                cout << "("
                     << path[i].first
                     << ","
                     << path[i].second
                     << ")";

                if (i != path.size() - 1)
                    cout << " -> ";
            }

            cout << "\n";

            printFinalPath(maze, path);

            return true;
        }

        if (d == 0) {

            if (x - 1 >= 0 &&
                maze[x - 1][y] == 1 &&
                visited[x - 1][y]) {

                cout << "↑ Bergerak ke ATAS\n";

                visited[x - 1][y] = false;

                s.push(Node(x - 1, y));
            }
        }

        else if (d == 1) {

            if (y - 1 >= 0 &&
                maze[x][y - 1] == 1 &&
                visited[x][y - 1]) {

                cout << "← Bergerak ke KIRI\n";

                visited[x][y - 1] = false;

                s.push(Node(x, y - 1));
            }
        }

        else if (d == 2) {

            if (x + 1 < N &&
                maze[x + 1][y] == 1 &&
                visited[x + 1][y]) {

                cout << "↓ Bergerak ke BAWAH\n";

                visited[x + 1][y] = false;

                s.push(Node(x + 1, y));
            }
        }

        else if (d == 3) {

            if (y + 1 < M &&
                maze[x][y + 1] == 1 &&
                visited[x][y + 1]) {

                cout << "→ Bergerak ke KANAN\n";

                visited[x][y + 1] = false;

                s.push(Node(x, y + 1));
            }
        }

        else {

            cout << "❌ Dead End ditemukan\n";
            cout << "↩ Melakukan Backtracking\n";

            visited[x][y] = true;

            s.pop();
        }
    }

    return false;
}

int main()
{
    system("cls");
    memset(visited, true, sizeof(visited));

    int maze[N][M] = {
        {1, 0, 1, 1, 0},
        {1, 1, 1, 0, 1},
        {0, 1, 0, 1, 1},
        {1, 1, 1, 1, 1}
    };

    cout << "====================================\n";
    cout << "RAT IN A MAZE - BACKTRACKING\n";
    cout << "====================================\n\n";

    cout << "Keterangan:\n";
    cout << "S = Start\n";
    cout << "F = Food/Goal\n";
    cout << "R = Posisi Tikus\n";
    cout << "# = Dinding\n";
    cout << ". = Sudah Dikunjungi\n";
    cout << "* = Jalur Solusi\n\n";

    if (isReachable(maze))
        cout << "\nPath Found!\n";
    else
        cout << "\nNo Path Found!\n";

    return 0;
}

