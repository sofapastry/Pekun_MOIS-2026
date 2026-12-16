//
//  main.cpp
//  моис1_лаба_код
//
//  Created by Софья Пекун on 16/10/2026.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAXN 50
#define MAXM 200
#define W 64
#define H 31
#define PI 3.14159265358979

typedef struct {
    int n, m;
    int eu[MAXM], ev[MAXM];
    int adj[MAXN][MAXN];
    int inc[MAXN][MAXM];
} Graph;

typedef struct {
    int data[MAXN];
    int top;
} Stack;

typedef struct {
    int data[MAXN];
    int head, tail;
} Queue;

void push(Stack *s, int x) { s->data[s->top++] = x; }
int pop(Stack *s) { return s->data[--s->top]; }
int peek(Stack *s) { return s->data[s->top - 1]; }
int stack_empty(Stack *s) { return s->top == 0; }

void enqueue(Queue *q, int x) { q->data[q->tail++] = x; }
int dequeue(Queue *q) { return q->data[q->head++]; }
int queue_empty(Queue *q) { return q->head == q->tail; }

int read_graph(const char *fname, Graph *g)
{
    FILE *f;
    int i, u, v;

    f = fopen(fname, "r");
    if (f == NULL) {
        printf("can't open %s\n", fname);
        return 0;
    }
    if (fscanf(f, "%d %d", &g->n, &g->m) != 2 || g->n < 1 || g->n > MAXN || g->m < 0 || g->m > MAXM) {
        printf("bad graph size (max %d vertices, %d edges)\n", MAXN, MAXM);
        fclose(f);
        return 0;
    }
    for (i = 0; i < g->m; i++) {
        if (fscanf(f, "%d %d", &u, &v) != 2 || u < 1 || u > g->n || v < 1 || v > g->n) {
            printf("bad edge %d\n", i + 1);
            fclose(f);
            return 0;
        }
        g->eu[i] = u - 1;
        g->ev[i] = v - 1;
    }
    fclose(f);
    return 1;
}

void make_adj(Graph *g)
{
    int i, j;
    for (i = 0; i < g->n; i++)
        for (j = 0; j < g->n; j++)
            g->adj[i][j] = 0;
    for (i = 0; i < g->m; i++) {
        g->adj[g->eu[i]][g->ev[i]] = 1;
        g->adj[g->ev[i]][g->eu[i]] = 1;
    }
}

void make_inc(Graph *g)
{
    int i, j;
    for (i = 0; i < g->n; i++)
        for (j = 0; j < g->m; j++)
            g->inc[i][j] = 0;
    for (j = 0; j < g->m; j++) {
        if (g->eu[j] == g->ev[j])
            g->inc[g->eu[j]][j] = 2;
        else {
            g->inc[g->eu[j]][j] = 1;
            g->inc[g->ev[j]][j] = 1;
        }
    }
}

void print_edges(Graph *g)
{
    int i;
    printf("n = %d, m = %d\n", g->n, g->m);
    for (i = 0; i < g->m; i++)
        printf("e%d = (%d, %d)\n", i + 1, g->eu[i] + 1, g->ev[i] + 1);
}

void print_adj(Graph *g)
{
    int i, j;
    printf("\nAdjacency matrix:\n    ");
    for (j = 0; j < g->n; j++)
        printf("%3d", j + 1);
    printf("\n");
    for (i = 0; i < g->n; i++) {
        printf("%3d ", i + 1);
        for (j = 0; j < g->n; j++)
            printf("%3d", g->adj[i][j]);
        printf("\n");
    }
}

void print_inc(Graph *g)
{
    int i, j;
    char buf[8];
    printf("\nIncidence matrix:\n    ");
    for (j = 0; j < g->m; j++) {
        sprintf(buf, "e%d", j + 1);
        printf("%5s", buf);
    }
    printf("\n");
    for (i = 0; i < g->n; i++) {
        printf("%3d ", i + 1);
        for (j = 0; j < g->m; j++)
            printf("%5d", g->inc[i][j]);
        printf("\n");
    }
}

void line(char c[H][W + 1], int x0, int y0, int x1, int y1, char ch)
{
    int dx = abs(x1 - x0), dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int err = dx - dy, e2;

    while (1) {
        c[y0][x0] = ch;
        if (x0 == x1 && y0 == y1)
            break;
        e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx)  { err += dx; y0 += sy; }
    }
}

void draw(Graph *g)
{
    char c[H][W + 1], buf[8];
    int x[MAXN], y[MAXN];
    int i, k, u, v, dx, dy, len;
    double a;
    char ch;

    for (i = 0; i < H; i++) {
        memset(c[i], ' ', W);
        c[i][W] = 0;
    }
    for (i = 0; i < g->n; i++) {
        a = -PI / 2 + 2 * PI * i / g->n;
        x[i] = (int)(W / 2 + (W / 2 - 4) * cos(a) + 0.5);
        y[i] = (int)(H / 2 + (H / 2 - 2) * sin(a) + 0.5);
    }
    for (i = 0; i < g->m; i++) {
        u = g->eu[i];
        v = g->ev[i];
        if (u == v) continue;
        dx = x[v] - x[u];
        dy = y[v] - y[u];
        if (abs(dx) > 4 * abs(dy)) ch = '-';
        else if (abs(dy) > abs(dx)) ch = '|';
        else if ((dx > 0) == (dy > 0)) ch = '\\';
        else ch = '/';
        line(c, x[u], y[u], x[v], y[v], ch);
    }
    for (i = 0; i < g->n; i++) {
        sprintf(buf, "(%d)", i + 1);
        len = strlen(buf);
        for (k = 0; k < len; k++)
            c[y[i]][x[i] - len / 2 + k] = buf[k];
    }
    printf("\n");
    for (i = 0; i < H; i++)
        printf("%s\n", c[i]);
}

void save_dot(Graph *g, const char *fname)
{
    FILE *f = fopen(fname, "w");
    int i;
    if (f == NULL) return;
    fprintf(f, "graph G {\n");
    for (i = 0; i < g->n; i++)
        fprintf(f, "  %d;\n", i + 1);
    for (i = 0; i < g->m; i++)
        fprintf(f, "  %d -- %d;\n", g->eu[i] + 1, g->ev[i] + 1);
    fprintf(f, "}\n");
    fclose(f);
}

void dfs(Graph *g, int start, int visited[])
{
    Stack s;
    int pos[MAXN];
    int i, v, w;

    for (i = 0; i < g->n; i++) pos[i] = 0;
    s.top = 0;
    push(&s, start);
    visited[start] = 1;
    printf(" %d", start + 1);

    while (!stack_empty(&s)) {
        v = peek(&s);
        w = pos[v];
        while (w < g->n && (!g->adj[v][w] || visited[w])) w++;
        if (w < g->n) {
            pos[v] = w + 1;
            visited[w] = 1;
            printf(" %d", w + 1);
            push(&s, w);
        } else pop(&s);
    }
}

void bfs(Graph *g, int start, int visited[])
{
    Queue q;
    int v, w;
    q.head = q.tail = 0;
    enqueue(&q, start);
    visited[start] = 1;
    while (!queue_empty(&q)) {
        v = dequeue(&q);
        printf(" %d", v + 1);
        for (w = 0; w < g->n; w++)
            if (g->adj[v][w] && !visited[w]) {
                visited[w] = 1;
                enqueue(&q, w);
            }
    }
}

int count_dfs(Graph *g)
{
    int visited[MAXN];
    int i, cnt = 0;
    for (i = 0; i < g->n; i++) visited[i] = 0;
    for (i = 0; i < g->n; i++)
        if (!visited[i]) {
            cnt++;
            printf("component %d:", cnt);
            dfs(g, i, visited);
            printf("\n");
        }
    return cnt;
}

int count_bfs(Graph *g)
{
    int visited[MAXN];
    int i, cnt = 0;
    for (i = 0; i < g->n; i++) visited[i] = 0;
    for (i = 0; i < g->n; i++)
        if (!visited[i]) {
            cnt++;
            printf("component %d:", cnt);
            bfs(g, i, visited);
            printf("\n");
        }
    return cnt;
}

int main(int argc, char *argv[])
{
    Graph g;
    char fname[512];
    const char *base = "/Users/sofapekun/Desktop/mois/моис_лаба5_код/tests5/test%02d.txt";
    const char *dotname = "/Users/sofapekun/Desktop/mois/моис_лаба5_код/graph.dot";
    int choice, k;

    if (argc > 1) {
        if (!read_graph(argv[1], &g)) return 1;
        make_adj(&g); make_inc(&g);
        print_edges(&g); print_adj(&g); print_inc(&g);
        draw(&g); save_dot(&g, dotname);
        printf("\nDFS:\n");
        k = count_dfs(&g);
        printf("number of components: %d\n", k);
        printf("\nBFS:\n");
        k = count_bfs(&g);
        printf("number of components: %d\n", k);
        return 0;
    }

    while (1) {
        printf("\n=======================\n");
        printf("Available tests:\n");
        printf("  1 - test01 (n=12, m=10, 4 components)\n");
        printf("  2 - test02 (n=5,  m=0,  5 components)\n");
        printf("  3 - test03 (chain 1-2-3-4-5-6)\n");
        printf("  4 - test04 (cycle C6)\n");
        printf("  5 - test05 (K5 complete)\n");
        printf("  6 - test06 (star)\n");
        printf("  7 - test07 (three triangles)\n");
        printf("  8 - test08 (loops)\n");
        printf("  9 - test09 (5 isolated edges)\n");
        printf(" 10 - test10 (16 vertices, 4 components)\n");
        printf("  0 - Exit\n");
        printf("=======================\n");
        printf("Select test number: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            continue;
        }

        if (choice == 0) {
            printf("Exit.\n");
            break;
        }
        if (choice < 1 || choice > 10) {
            printf("Invalid number. Try again.\n");
            continue;
        }

        sprintf(fname, base, choice);
        printf("\n========================\n");
        printf("Run test %d (%s)\n", choice, fname);
        printf("========================\n");

        if (!read_graph(fname, &g)) continue;

        make_adj(&g); make_inc(&g);
        print_edges(&g); print_adj(&g); print_inc(&g);
        draw(&g); save_dot(&g, dotname);

        printf("\nDFS:\n");
        k = count_dfs(&g);
        printf("number of components: %d\n", k);

        printf("\nBFS:\n");
        k = count_bfs(&g);
        printf("number of components: %d\n", k);
    }
    return 0;
}
