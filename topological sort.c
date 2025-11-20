#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int vertex;
    struct Node* next;
};

struct Node* graph[MAX];
int visited[MAX];
int stack[MAX];
int top = -1;

void push(int v) {
    stack[++top] = v;
}

void addEdge(int u, int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = graph[u];
    graph[u] = newNode;
}

void dfs(int v) {
    visited[v] = 1;

    struct Node* temp = graph[v];
    while (temp != NULL) {
        if (!visited[temp->vertex])
            dfs(temp->vertex);
        temp = temp->next;
    }

    push(v);
}

int main() {
    int vertices, edges;
    printf("Enter number of vertices: ");
    scanf("%d", &vertices);

    printf("Enter number of edges: ");
    scanf("%d", &edges);


    for (int i = 0; i < vertices; i++) {
        graph[i] = NULL;
        visited[i] = 0;
    }

    printf("Enter edges (u v) meaning u -> v:\n");
    for (int i = 0; i < edges; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v);
    }


    for (int i = 0; i < vertices; i++) {
        if (!visited[i])
            dfs(i);
    }

    printf("\nTopological Sort Order:\n");
    while (top != -1) {
        printf("%d ", stack[top--]);
    }

    return 0;
}

