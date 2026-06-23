// CPP program to solve Rat in a maze
// problem with backtracking using stack

#include <cstring>
#include <iostream>
#include <stack>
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



using namespace std;

#define N 4
#define M 5

class node {
public:
    int x, y;
    int dir;

    node(int i, int j)
    {
        x = i;
        y = j;

        // Initially direction
        // set to 0
        dir = 0;
    }
};

// maze of n*m matrix
int n = N, m = M;

// Coordinates of food
int fx, fy;
bool visited[N][M];

bool isReachable(int maze[N][M])
{
    // Initially starting at (0, 0).
    int i = 0, j = 0;

    stack<node> s;

    node temp(i, j);

    s.push(temp);

    while (!s.empty()) {

        // Pop the top node and move to the
        // left, right, top, down or retract
        // back according the value of node's
        // dir variable.
        temp = s.top();
        int d = temp.dir;
        i = temp.x, j = temp.y;

        // Increment the direction and
        // push the node in the stack again.
        temp.dir++;
        s.pop();
        s.push(temp);

        // If we reach the Food coordinates
        // return true
        if (i == fx and j == fy) {
            return true;
        }

        // Checking the Up direction.
        if (d == 0) {
            if (i - 1 >= 0 and maze[i - 1][j] and
                                    visited[i - 1][j]) {
                node temp1(i - 1, j);
                visited[i - 1][j] = false;
                s.push(temp1);
            }
        }

        // Checking the left direction
        else if (d == 1) {
            if (j - 1 >= 0 and maze[i][j - 1] and
                                    visited[i][j - 1]) {
                node temp1(i, j - 1);
                visited[i][j - 1] = false;
                s.push(temp1);
            }
        }

        // Checking the down direction
        else if (d == 2) {
            if (i + 1 < n and maze[i + 1][j] and
                                    visited[i + 1][j]) {
                node temp1(i + 1, j);
                visited[i + 1][j] = false;
                s.push(temp1);
            }
        }
        // Checking the right direction
        else if (d == 3) {
            if (j + 1 < m and maze[i][j + 1] and
                                    visited[i][j + 1]) {
                node temp1(i, j + 1);
                visited[i][j + 1] = false;
                s.push(temp1);
            }
        }

        // If none of the direction can take
        // the rat to the Food, retract back
        // to the path where the rat came from.
        else {
            visited[temp.x][temp.y] = true;
            s.pop();
        }
    }

    // If the stack is empty and
    // no path is found return false.
    return false;
}

// Driver code
int main()
{
    memset(visited, true, sizeof(visited));

    // Maze matrix
    int maze[N][M] = {
        { 1, 0, 1, 1, 0 },
        { 1, 1, 1, 0, 1 },
        { 0, 1, 0, 1, 1 },
        { 1, 1, 1, 1, 1 }
    };

    // Food coordinates
    fx = 2;
    fy = 3;

    if (isReachable(maze)) {
        cout << "Path Found!" << '\n';
    }
    else
        cout << "No Path Found!" << '\n';

    return 0;
}