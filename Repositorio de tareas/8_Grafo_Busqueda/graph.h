#ifndef Graph_H_
#define Graph_H_

#include <string>
#include <sstream>
#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <algorithm>

using namespace std;

class Graph {
private:
    int nodes;
    vector<int> *adjList;
    int *adjMatrix;

    string depthHelper(int, int, stack<int>&, list<int>&, vector<vector<int>>&);
    string breadthHelper(int, int, queue<int>&, list<int>&, vector<vector<int>>&);
    string print_visited(list<int>);
    string print_path(vector<vector<int>>&, int, int);
    bool contains(list<int>, int);

public:
    Graph();
    ~Graph();
    void loadGraphList(string, int);
    void loadGraphMat(string, int, int);
    string printAdjList();
    string printAdjMat();
    string DFS(int, int);
    string BFS(int, int);
};

Graph::Graph() {
    nodes = 0;
    adjList = NULL;
    adjMatrix = NULL;
}

Graph::~Graph() {
    delete[] adjList;
    delete[] adjMatrix;
}

void Graph::loadGraphList(string input, int vertices) {
    nodes = vertices;
    adjList = new vector<int>[nodes];

    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] < '0' || input[i] > '9') input[i] = ' ';
    }
    stringstream ss(input);
    int u, v;
    while (ss >> u >> v) {
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }
    for (int i = 0; i < nodes; i++)
        sort(adjList[i].begin(), adjList[i].end());
}

void Graph::loadGraphMat(string input, int rows, int cols) {
    nodes = rows;
    adjMatrix = new int[nodes * nodes];
    for (int i = 0; i < nodes * nodes; i++) adjMatrix[i] = 0;

    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] < '0' || input[i] > '9') input[i] = ' ';
    }
    stringstream ss(input);
    int u, v;
    while (ss >> u >> v) {
        adjMatrix[u * nodes + v] = 1;
        adjMatrix[v * nodes + u] = 1;
    }
}

string Graph::printAdjList() {
    stringstream aux;
    for (int i = 0; i < nodes; i++) {
        aux << "vertex " << i << " :";
        for (size_t j = 0; j < adjList[i].size(); j++)
            aux << " " << adjList[i][j];
        aux << " ";
    }
    return aux.str();
}

string Graph::printAdjMat() {
    stringstream aux;
    for (int i = 0; i < nodes * nodes; i++)
        aux << adjMatrix[i] << " ";
    return aux.str();
}

string Graph::DFS(int start, int goal) {
    if (adjList == NULL || start < 0 || start >= nodes || goal < 0 || goal >= nodes)
        return " node not found";
    stack<int> st;
    list<int> visited;
    vector<vector<int>> paths(nodes, vector<int>(1, -1));

    st.push(start);
    string ans = depthHelper(-1, goal, st, visited, paths);
    if (ans == " node not found") return ans;
    return ans + print_path(paths, start, goal);
}

string Graph::depthHelper(int current, int goal, stack<int> &st,
                          list<int> &visited, vector<vector<int>> &paths) {
    if (current == goal) {
        return print_visited(visited);
    } else if (st.empty()) {
        return " node not found";
    }
    current = st.top();
    st.pop();
    if (contains(visited, current)) {
        return depthHelper(-1, goal, st, visited, paths);
    }
    visited.push_back(current);
    for (size_t i = 0; i < adjList[current].size(); i++) {
        int nb = adjList[current][i];
        if (!contains(visited, nb)) {
            st.push(nb);
            paths[nb][0] = current;
        }
    }
    return depthHelper(current, goal, st, visited, paths);
}

string Graph::BFS(int start, int goal) {
    if (adjList == NULL || start < 0 || start >= nodes || goal < 0 || goal >= nodes)
        return " node not found";
    queue<int> qu;
    list<int> visited;
    vector<vector<int>> paths(nodes, vector<int>(1, -1));

    qu.push(start);
    string ans = breadthHelper(-1, goal, qu, visited, paths);
    if (ans == " node not found") return ans;
    return ans + print_path(paths, start, goal);
}

string Graph::breadthHelper(int current, int goal, queue<int> &qu,
                            list<int> &visited, vector<vector<int>> &paths) {
    if (current == goal) {
        return print_visited(visited);
    } else if (qu.empty()) {
        return " node not found";
    }
    current = qu.front();
    qu.pop();
    visited.push_back(current);
    for (size_t i = 0; i < adjList[current].size(); i++) {
        int nb = adjList[current][i];
        if (!contains(visited, nb) && paths[nb][0] == -1) {
            paths[nb][0] = current;
            qu.push(nb);
        }
    }
    return breadthHelper(current, goal, qu, visited, paths);
}

bool Graph::contains(list<int> ls, int node) {
    return find(ls.begin(), ls.end(), node) != ls.end();
}

string Graph::print_visited(list<int> q) {
    stringstream aux;
    aux << "visited: ";
    while (!q.empty()) {
        aux << q.front() << " ";
        q.pop_front();
    }
    return aux.str();
}

string Graph::print_path(vector<vector<int>> &path, int start, int goal) {
    stringstream aux;
    aux << "path:";
    if (goal == start) {
        aux << " " << start;
        return aux.str();
    }
    int node = path[goal][0];
    stack<int> reverse;
    reverse.push(goal);
    while (node != start) {
        reverse.push(node);
        node = path[node][0];
    }
    reverse.push(start);
    while (!reverse.empty()) {
        aux << " " << reverse.top();
        reverse.pop();
    }
    return aux.str();
}

#endif