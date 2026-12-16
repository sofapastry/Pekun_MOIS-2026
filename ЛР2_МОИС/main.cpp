//
//  main.cpp
//  моис2_лаба_код
//
//  Created by Софья Пекун on 15/10/2026.
//

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
using namespace std;

#define MAXN 30
#define MAXE 400

struct Graph {
    int adj[MAXN][MAXN];
    int deg[MAXN];
    int n;
    int m;
};

struct Solver {
    int euAdj[MAXN][MAXN];
    int euStack[MAXE * 2];
    int euTop;
    int euPath[MAXE * 2];
    int euLen;
    int used[MAXN];
    int path[MAXN];
    int nextCandidate[MAXN];
    int hamFound;
};

void initGraph(Graph* g) {
    for (int i = 0; i < MAXN; i++) {
        g->deg[i] = 0;
        for (int j = 0; j < MAXN; j++) {
            g->adj[i][j] = 0;
        }
    }
    g->n = 0;
    g->m = 0;
}

void initSolver(Solver* s) {
    for (int i = 0; i < MAXN; i++) {
        s->used[i] = 0;
        s->path[i] = 0;
        s->nextCandidate[i] = 0;
        for (int j = 0; j < MAXN; j++) {
            s->euAdj[i][j] = 0;
        }
    }
    s->euTop = 0;
    s->euLen = 0;
    s->hamFound = 0;
}

void addEdge(Graph* g, int u, int v) {
    g->adj[u][v]++;
    g->adj[v][u]++;
    g->deg[u]++;
    g->deg[v]++;
    if (u > g->n) g->n = u;
    if (v > g->n) g->n = v;
    g->m++;
}

int readTest(Graph* g, const char* filename) {
    ifstream f(filename);
    if (!f.is_open()) {
        cout << "Error: cannot open file " << filename << endl;
        return 0;
    }
    int vertices;
    f >> vertices;
    int u, v;
    while (f >> u >> v) {
        addEdge(g, u, v);
    }
    if (vertices > g->n) g->n = vertices;
    f.close();
    return 1;
}

int isConnected(Graph* g) {
    int vis[MAXN];
    for (int i = 0; i <= MAXN; i++) vis[i] = 0;
    int start = -1;
    for (int i = 1; i <= g->n; i++) {
        if (g->deg[i] > 0) { start = i; break; }
    }
    if (start == -1) return 1;
    int stack[MAXN];
    int top = 0;
    stack[top++] = start;
    vis[start] = 1;
    while (top > 0) {
        int v = stack[--top];
        for (int i = 1; i <= g->n; i++) {
            if (g->adj[v][i] > 0 && !vis[i]) {
                vis[i] = 1;
                stack[top++] = i;
            }
        }
    }
    for (int i = 1; i <= g->n; i++) {
        if (g->deg[i] > 0 && !vis[i]) return 0;
    }
    return 1;
}

int checkEuler(Graph* g) {
    if (g->n == 0) return 0;
    if (!isConnected(g)) return 0;
    for (int i = 1; i <= g->n; i++) {
        if (g->deg[i] % 2 != 0) return 0;
    }
    return 1;
}

void findEulerCycle(Graph* g, Solver* s) {
    for (int i = 0; i <= MAXN; i++)
        for (int j = 0; j <= MAXN; j++)
            s->euAdj[i][j] = g->adj[i][j];
    int start = 1;
    for (int i = 1; i <= g->n; i++) {
        if (g->deg[i] > 0) { start = i; break; }
    }
    s->euTop = 0;
    s->euLen = 0;
    s->euStack[s->euTop++] = start;
    while (s->euTop > 0) {
        int v = s->euStack[s->euTop - 1];
        int found = 0;
        for (int u = 1; u <= g->n; u++) {
            if (s->euAdj[v][u] > 0) {
                s->euAdj[v][u]--;
                s->euAdj[u][v]--;
                s->euStack[s->euTop++] = u;
                found = 1;
                break;
            }
        }
        if (!found) {
            s->euPath[s->euLen++] = v;
            s->euTop--;
        }
    }
}

void printEulerCycle(Graph* g, Solver* s) {
    cout << "Euler cycle: ";
    for (int i = s->euLen - 1; i >= 0; i--) {
        cout << s->euPath[i];
        if (i > 0) cout << " -> ";
    }
    cout << endl;
}

void findHamiltonCycle(Graph* g, Solver* s) {
    s->hamFound = 0;
    for (int i = 0; i < MAXN; i++) {
        s->used[i] = 0;
        s->path[i] = 0;
        s->nextCandidate[i] = 1;
    }
    int depth = 0;
    s->path[0] = 1;
    s->used[1] = 1;
    depth = 1;
    s->nextCandidate[1] = 2;
    while (depth > 0) {
        if (depth == g->n) {
            if (g->adj[s->path[depth - 1]][s->path[0]] > 0) {
                s->hamFound = 1;
                return;
            }
            s->used[s->path[depth - 1]] = 0;
            depth--;
            continue;
        }
        int found = 0;
        for (int v = s->nextCandidate[depth]; v <= g->n; v++) {
            if (g->adj[s->path[depth - 1]][v] > 0 && !s->used[v]) {
                s->path[depth] = v;
                s->used[v] = 1;
                s->nextCandidate[depth] = v + 1;
                depth++;
                s->nextCandidate[depth] = 1;
                found = 1;
                break;
            }
        }
        if (!found) {
            s->used[s->path[depth - 1]] = 0;
            s->nextCandidate[depth] = 1;
            depth--;
        }
    }
}

void printHamiltonCycle(Graph* g, Solver* s) {
    if (!s->hamFound) {
        cout << "Hamilton cycle not found." << endl;
        return;
    }
    cout << "Hamilton cycle: ";
    for (int i = 0; i < g->n; i++) cout << s->path[i] << " -> ";
    cout << s->path[0] << endl;
}

void checkDirac(Graph* g) {
    if (g->n < 3) {
        cout << "Dirac condition: n < 3, not applicable." << endl;
        return;
    }
    int ok = 1;
    for (int i = 1; i <= g->n; i++) {
        if (g->deg[i] < g->n / 2.0) { ok = 0; break; }
    }
    if (ok) cout << "Dirac condition: satisfied." << endl;
    else cout << "Dirac condition: not satisfied." << endl;
}

void printGraphInfo(Graph* g) {
    cout << "Vertices: " << g->n << ", edges: " << g->m << endl;
    cout << "Degrees: ";
    for (int i = 1; i <= g->n; i++) {
        cout << "v" << i << "=" << g->deg[i] << " ";
    }
    cout << endl;
}

void checkBoth(Graph* g, Solver* s) {
    cout << "--- Euler ---" << endl;
    if (checkEuler(g)) {
        cout << "Euler criterion satisfied." << endl;
        findEulerCycle(g, s);
        printEulerCycle(g, s);
    } else {
        cout << "Euler cycle does not exist." << endl;
    }
    cout << "--- Hamilton ---" << endl;
    checkDirac(g);
    findHamiltonCycle(g, s);
    printHamiltonCycle(g, s);
}

int main() {
    Graph g;
    Solver s;
    int choice;
    while (true) {
        cout << "Enter test number (1-10, 0 to exit): ";
        cin >> choice;
        if (choice == 0) {
            cout << "Exit." << endl;
            break;
        }
        if (choice < 1 || choice > 10) {
            cout << "Invalid number. Try again." << endl << endl;
            continue;
        }
        char filename[64];
        sprintf(filename, "tests/test%02d.txt", choice);
        cout << endl;
        cout << "==============================" << endl;
        cout << "Run test " << choice << " (" << filename << ")" << endl;
        cout << "==============================" << endl;
        initGraph(&g);
        initSolver(&s);
        if (!readTest(&g, filename)) {
            cout << endl;
            continue;
        }
        printGraphInfo(&g);
        checkBoth(&g, &s);
        cout << endl;
    }
    return 0;
}
