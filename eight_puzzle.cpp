// Aim: To solve the 8-Puzzle problem by moving tiles into the correct order using the A* Search algorithm.
#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <string>
using namespace std;

struct Node {
    vector<int> state;
    int g, h;
    string path;

    int f() const {
        return g + h;
    }
};

struct Compare {
    bool operator()(const Node& a, const Node& b) {
        return a.f() > b.f();
    }
};

string getKey(const vector<int>& state) {

    string key;

    for (int x : state)
        key += char('0' + x);

    return key;
}

int manhattanDistance(const vector<int>& state) {

    int distance = 0;

    for (int i = 0; i < 9; i++) {

        int value = state[i];

        if (value == 0)
            continue;

        int currentRow = i / 3;
        int currentCol = i % 3;

        int goalRow = (value - 1) / 3;
        int goalCol = (value - 1) % 3;

        distance += abs(currentRow - goalRow)
                  + abs(currentCol - goalCol);
    }

    return distance;
}

bool isSolvable(const vector<int>& state) {

    int inversions = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 9; j++) {

            if (state[i] != 0 && state[j] != 0 &&
                state[i] > state[j]) {

                inversions++;
            }
        }
    }

    return inversions % 2 == 0;
}

void printPuzzle(const vector<int>& state) {

    for (int i = 0; i < 9; i++) {

        if (state[i] == 0)
            cout << "_ ";
        else
            cout << state[i] << " ";

        if (i % 3 == 2)
            cout << endl;
    }

    cout << endl;
}

void solvePuzzle(vector<int> start) {

    vector<int> goal = {1, 2, 3, 4, 5, 6, 7, 8, 0};

    priority_queue<Node, vector<Node>, Compare> pq;

    unordered_map<string, int> visited;

    Node initial;

    initial.state = start;
    initial.g = 0;
    initial.h = manhattanDistance(start);
    initial.path = "";

    pq.push(initial);

    visited[getKey(start)] = 0;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    char moves[] = {'U', 'D', 'L', 'R'};

    while (!pq.empty()) {

        Node current = pq.top();
        pq.pop();

        string currentKey = getKey(current.state);

        if (current.g > visited[currentKey])
            continue;

        if (current.state == goal) {

            cout << "\nSolution Found!\n";
            cout << "Total Moves: " << current.g << endl;

            vector<int> result = start;

            cout << "\nInitial State:\n";
            printPuzzle(result);

            for (char move : current.path) {

                int pos = find(result.begin(),
                               result.end(), 0)
                          - result.begin();

                int r = pos / 3;
                int c = pos % 3;

                if (move == 'U')
                    r--;
                else if (move == 'D')
                    r++;
                else if (move == 'L')
                    c--;
                else if (move == 'R')
                    c++;

                swap(result[pos], result[r * 3 + c]);

                cout << "Move " << move << ":\n";
                printPuzzle(result);
            }

            return;
        }

        int pos = find(current.state.begin(),
                       current.state.end(), 0)
                  - current.state.begin();

        int row = pos / 3;
        int col = pos % 3;

        for (int i = 0; i < 4; i++) {

            int newRow = row + dr[i];
            int newCol = col + dc[i];

            if (newRow >= 0 && newRow < 3 &&
                newCol >= 0 && newCol < 3) {

                vector<int> nextState = current.state;

                int newPos = newRow * 3 + newCol;

                swap(nextState[pos], nextState[newPos]);

                int newG = current.g + 1;

                string nextKey = getKey(nextState);

                if (visited.find(nextKey) == visited.end() ||
                    newG < visited[nextKey]) {

                    visited[nextKey] = newG;

                    Node next;

                    next.state = nextState;
                    next.g = newG;
                    next.h = manhattanDistance(nextState);
                    next.path = current.path + moves[i];

                    pq.push(next);
                }
            }
        }
    }

    cout << "No solution found!\n";
}

int main() {

    vector<int> start(9);

    cout << "Enter the initial 8-puzzle state "
         << "(use 0 for blank):\n";

    for (int i = 0; i < 9; i++) {
        cin >> start[i];
    }

    vector<int> check = start;

    sort(check.begin(), check.end());

    for (int i = 0; i < 9; i++) {

        if (check[i] != i) {

            cout << "Invalid input! Enter numbers "
                 << "0 to 8 exactly once.\n";

            return 0;
        }
    }

    if (!isSolvable(start)) {

        cout << "This puzzle is not solvable!\n";
        return 0;
    }

    solvePuzzle(start);

    return 0;
}
