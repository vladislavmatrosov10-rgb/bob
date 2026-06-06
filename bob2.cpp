#include <iostream>
#include <vector>
#include <climits>
#include <queue>
#include <windows.h>
using namespace std;

class FordFulkerson {
private:
    vector<vector<int>> graph;
    int n;
    int iterations;

    int dfs(int s, int t, vector<bool>& visited, int minCap) {
        if (s == t) {
            return minCap;
        }

        visited[s] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[s][v] > 0) {
                int newMin = min(minCap, graph[s][v]);
                int result = dfs(v, t, visited, newMin);

                if (result > 0) {
                    graph[s][v] -= result;
                    graph[v][s] += result;
                    return result;
                }
            }
        }
        return 0;
    }

public:
    FordFulkerson(const vector<vector<int>>& g) {
        graph = g;
        n = g.size();
        iterations = 0;
    }

    int maxFlow(int s, int t) {
        int maxFlow = 0;

        while (true) {
            vector<bool> visited(n, false);
            int pathFlow = dfs(s, t, visited, INT_MAX);
            iterations++;

            if (pathFlow == 0) {
                break;
            }

            maxFlow += pathFlow;
            cout << "Итерация " << iterations << ": добавлено " << pathFlow << ", суммарный поток = " << maxFlow << endl;
        }

        cout << "Всего итераций (Форд-Фалкерсон): " << iterations << endl;
        return maxFlow;
    }
};

class EdmondsKarp {
private:
    vector<vector<int>> graph;
    int n;
    int iterations;

    bool bfs(int s, int t, vector<int>& parent) {
        vector<bool> visited(n, false);
        queue<int> q;

        q.push(s);
        visited[s] = true;
        parent[s] = -1;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v = 0; v < n; v++) {
                if (!visited[v] && graph[u][v] > 0) {
                    visited[v] = true;
                    parent[v] = u;
                    if (v == t) {
                        return true;
                    }
                    q.push(v);
                }
            }
        }
        return false;
    }

public:
    EdmondsKarp(const vector<vector<int>>& g) {
        graph = g;
        n = g.size();
        iterations = 0;
    }

    int maxFlow(int s, int t) {
        int maxFlow = 0;
        vector<int> parent(n);

        while (bfs(s, t, parent)) {
            iterations++;

            int pathFlow = INT_MAX;
            for (int v = t; v != s; v = parent[v]) {
                int u = parent[v];
                pathFlow = min(pathFlow, graph[u][v]);
            }

            for (int v = t; v != s; v = parent[v]) {
                int u = parent[v];
                graph[u][v] -= pathFlow;
                graph[v][u] += pathFlow;
            }

            maxFlow += pathFlow;
            cout << "Итерация " << iterations << ": добавлено " << pathFlow << ", суммарный поток = " << maxFlow << endl;
        }

        cout << "Всего итераций (Эдмондс-Карп): " << iterations << endl;
        return maxFlow;
    }
};

int main() {
    SetConsoleOutputCP(1251);

    vector<vector<int>> graph = {
        //   0   1   2   3
        {0, 1000, 1000, 0},
        {0, 0, 1, 1000},
        {0, 1, 0, 1000},
        {0, 0, 0, 0}
    };

    cout << "========== АЛГОРИТМ ФОРДА-ФАЛКЕРСОНА ==========" << endl;
    FordFulkerson ff(graph);
    int flow1 = ff.maxFlow(0, 3);
    cout << "Максимальный поток: " << flow1 << endl;

    cout << "\n========== АЛГОРИТМ ЭДМОНДСА-КАРПА ==========" << endl;
    EdmondsKarp ek(graph);
    int flow2 = ek.maxFlow(0, 3);
    cout << "Максимальный поток: " << flow2 << endl;

    return 0;
}
