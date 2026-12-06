#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <queue>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif

struct QNode {
    int value;
    struct QNode* next;
};

struct MyQueue {
    struct QNode* head;
    struct QNode* tail;
};

void initQueue(struct MyQueue* q) {
    q->head = NULL;
    q->tail = NULL;
}

int isEmpty(struct MyQueue* q) {
    return q->head == NULL;
}

void push(struct MyQueue* q, int v) {
    struct QNode* p = (struct QNode*)malloc(sizeof(struct QNode));
    p->value = v;
    p->next = NULL;
    if (q->tail == NULL)
        q->head = p;
    else
        q->tail->next = p;
    q->tail = p;
}

int pop(struct MyQueue* q) {
    struct QNode* p = q->head;
    int v = p->value;
    q->head = p->next;
    if (q->head == NULL)
        q->tail = NULL;
    free(p);
    return v;
}

struct Node {
    int vertex;
    struct Node* next;
};

void addToList(struct Node** head, int v) {
    struct Node* p = (struct Node*)malloc(sizeof(struct Node));
    p->vertex = v;
    p->next = *head;
    *head = p;
}

//Задание 1
void bfsMatrix(int** g, int n, int* visited, int start, int print) {
    int* queue = (int*)malloc(n * sizeof(int));
    int head = 0, tail = 0;
    queue[tail++] = start;
    visited[start] = 1;
    while (head < tail) {
        int v = queue[head++];
        if (print) printf("%d ", v + 1);
        for (int i = 0; i < n; i++) {
            if (g[v][i] == 1 && visited[i] == 0) {
                queue[tail++] = i;
                visited[i] = 1;
            }
        }
    }
    free(queue);
}

void bfsLists(struct Node** lists, int n, int* visited, int start) {
    int* queue = (int*)malloc(n * sizeof(int));
    int head = 0, tail = 0;
    queue[tail++] = start;
    visited[start] = 1;
    while (head < tail) {
        int v = queue[head++];
        printf("%d ", v + 1);
        struct Node* p = lists[v];
        while (p != NULL) {
            if (visited[p->vertex] == 0) {
                queue[tail++] = p->vertex;
                visited[p->vertex] = 1;
            }
            p = p->next;
        }
    }
    free(queue);
}

//Задание 2
void bfsMatrixMyQueue(int** g, int n, int* visited, int start, int print) {
    struct MyQueue q;
    initQueue(&q);
    push(&q, start);
    visited[start] = 1;
    while (!isEmpty(&q)) {
        int v = pop(&q);
        if (print) printf("%d ", v + 1);
        for (int i = 0; i < n; i++) {
            if (g[v][i] == 1 && visited[i] == 0) {
                push(&q, i);
                visited[i] = 1;
            }
        }
    }
}

void bfsMatrixStdQueue(int** g, int n, int* visited, int start, int print) {
    std::queue<int> q;
    q.push(start);
    visited[start] = 1;
    while (!q.empty()) {
        int v = q.front(); q.pop();
        if (print) printf("%d ", v + 1);
        for (int i = 0; i < n; i++) {
            if (g[v][i] == 1 && !visited[i]) {
                q.push(i);
                visited[i] = 1;
            }
        }
    }
}

int** createGraph(int n) {
    int i, j;
    int** g = (int**)malloc(n * sizeof(int*));
    for (i = 0; i < n; i++)
        g[i] = (int*)calloc(n, sizeof(int));
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++) {
            g[i][j] = rand() % 2;
            g[j][i] = g[i][j];
        }
    return g;
}

void deleteGraph(int** g, int n) {
    for (int i = 0; i < n; i++)
        free(g[i]);
    free(g);
}

void clearVisited(int* visited, int n) {
    for (int i = 0; i < n; i++)
        visited[i] = 0;
}

int main() {
    int n, start, i, j;
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    printf("Введите количество вершин: ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("Вершина должна быть больше 0");
        return 1;
    }
    printf("Введите начальную вершину: ");
    scanf("%d", &start);
    if (n < start) {
        printf("Некорректно выбранная вершина");
        return 1;
    }
    start--;

    int** g = createGraph(n); int* visited = (int*)calloc(n, sizeof(int));

    printf("\nМатрица смежности:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%d ", g[i][j]);
        printf("\n");
    }

    struct Node** lists = (struct Node**)calloc(n, sizeof(struct Node*));
    for (i = 0; i < n; i++)
        for (j = n - 1; j >= 0; j--)
            if (g[i][j] == 1)
                addToList(&lists[i], j);

    printf("\nСписки смежности:\n");
    for (i = 0; i < n; i++) {
        printf("%d: ", i + 1);
        struct Node* p = lists[i];
        while (p != NULL) {
            printf("%d ", p->vertex + 1);
            p = p->next;
        }
        printf("\n");
    }

    printf("\nОбход в ширину (матрица, очередь на массиве): ");
    bfsMatrix(g, n, visited, start, 1);
    printf("\n");

    clearVisited(visited, n);
    printf("Обход в ширину (списки): ");
    bfsLists(lists, n, visited, start);
    printf("\n");

    clearVisited(visited, n);
    printf("Обход в ширину (матрица, очередь на списке): ");
    bfsMatrixMyQueue(g, n, visited, start, 1);
    printf("\n");

    clearVisited(visited, n);
    printf("Обход в ширину (матрица, std::queue): ");
    bfsMatrixStdQueue(g, n, visited, start, 1);
    printf("\n");

    printf("\nСравнение времени (обход с вершины 1):\n");
    printf("Вершин\t\tstd::queue, мс\t\tсвоя очередь, мс\n");
    int sizes[] = { 500, 1000, 2000, 4000 };
    for (int k = 0; k < 4; k++) {
        int m = sizes[k];
        int** h = createGraph(m);
        int* vis = (int*)calloc(m, sizeof(int));
        int repeat = 20;
        int r;

        clock_t t1 = clock();
        for (r = 0; r < repeat; r++) {
            clearVisited(vis, m);
            bfsMatrixStdQueue(h, m, vis, 0, 0);
        }
        double time1 = (double)(clock() - t1) * 1000 / CLOCKS_PER_SEC / repeat;

        clock_t t2 = clock();
        for (r = 0; r < repeat; r++) {
            clearVisited(vis, m);
            bfsMatrixMyQueue(h, m, vis, 0, 0);
        }
        double time2 = (double)(clock() - t1) * 1000 / CLOCKS_PER_SEC / repeat;

        printf("%d\t\t%.2f\t\t%.2f\n", m, time1, time2);
        free(vis);
        deleteGraph(h, m);
    }

    return 0;
}