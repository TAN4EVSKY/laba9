#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <locale.h>

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct {
    int** matrix;
    int vertices;
} GraphMatrix;

typedef struct {
    Node** lists;
    int vertices;
} GraphList;

typedef struct Queue {
    int front, rear, size;
    int capacity;
    int* array;
} Queue;

// Функции для работы с очередью
Queue* createQueue(int capacity) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->capacity = capacity;
    queue->front = queue->size = 0;
    queue->rear = capacity - 1;
    queue->array = (int*)malloc(capacity * sizeof(int));
    return queue;
}

int isQueueEmpty(Queue* queue) {
    return (queue->size == 0);
}

void enqueue(Queue* queue, int item) {
    if (queue->size == queue->capacity) return;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array[queue->rear] = item;
    queue->size++;
}

int dequeue(Queue* queue) {
    if (isQueueEmpty(queue)) return INT_MIN;
    int item = queue->array[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return item;
}

void freeQueue(Queue* queue) {
    free(queue->array);
    free(queue);
}

GraphMatrix* generateGraphMatrix(int vertices, double density) {
    GraphMatrix* graph = (GraphMatrix*)malloc(sizeof(GraphMatrix));
    graph->vertices = vertices;
    graph->matrix = (int**)malloc(vertices * sizeof(int*));

    for (int i = 0; i < vertices; i++) {
        graph->matrix[i] = (int*)calloc(vertices, sizeof(int));
    }

    for (int i = 0; i < vertices; i++) {
        for (int j = i + 1; j < vertices; j++) {
            if ((double)rand() / RAND_MAX < density) {
                graph->matrix[i][j] = 1;
                graph->matrix[j][i] = 1;
            }
        }
    }
    return graph;
}

GraphMatrix* inputGraphMatrix() {
    int vertices;
    printf("Введите количество вершин графа: ");
    scanf("%d", &vertices);

    if (vertices <= 0) {
        printf("Ошибка: количество вершин должно быть положительным!\n");
        return NULL;
    }

    GraphMatrix* graph = (GraphMatrix*)malloc(sizeof(GraphMatrix));
    graph->vertices = vertices;
    graph->matrix = (int**)malloc(vertices * sizeof(int*));

    printf("Введите матрицу смежности (%dx%d):\n", vertices, vertices);
    printf("(0 - нет ребра, 1 - есть ребро)\n");

    for (int i = 0; i < vertices; i++) {
        graph->matrix[i] = (int*)malloc(vertices * sizeof(int));
        for (int j = 0; j < vertices; j++) {
            int value;
            printf("matrix[%d][%d] = ", i, j);
            if (scanf("%d", &value) != 1) {
                printf("Ошибка ввода!\n");
                while (getchar() != '\n');
                j--;
                continue;
            }
            graph->matrix[i][j] = value;
        }
    }

    int symmetric = 1;
    for (int i = 0; i < vertices && symmetric; i++) {
        for (int j = i + 1; j < vertices && symmetric; j++) {
            if (graph->matrix[i][j] != graph->matrix[j][i]) {
                symmetric = 0;
                printf("Предупреждение: матрица не симметрична! Граф будет считаться ориентированным.\n");
            }
        }
    }

    return graph;
}

GraphMatrix* createGraph() {
    int choice;
    printf("\n=== ВЫБОР СПОСОБА СОЗДАНИЯ ГРАФА ===\n");
    printf("1. Ручной ввод матрицы смежности\n");
    printf("2. Случайная генерация\n");
    printf("Выберите способ (1 или 2): ");

    if (scanf("%d", &choice) != 1) {
        printf("Ошибка ввода! Используется случайная генерация.\n");
        choice = 2;
        while (getchar() != '\n');
    }

    if (choice == 1) {
        return inputGraphMatrix();
    }
    else {
        int vertices;
        double density;

        printf("Введите количество вершин: ");
        if (scanf("%d", &vertices) != 1 || vertices <= 0) {
            printf("Неверное количество вершин! Установлено значение 6.\n");
            vertices = 6;
            while (getchar() != '\n');
        }

        printf("Введите плотность графа (0,0 - 1,0): ");
        if (scanf("%lf", &density) != 1 || density < 0.0 || density > 1.0) {
            printf("Плотность должна быть в диапазоне [0,0 ; 1,0]. Установлено значение 0.3\n");
            density = 0.3;
        }

        return generateGraphMatrix(vertices, density);
    }
}

void printMatrix(GraphMatrix* graph) {
    if (graph == NULL || graph->matrix == NULL) {
        printf("Ошибка: граф не инициализирован!\n");
        return;
    }

    printf("Матрица смежности (%d вершин):\n   ", graph->vertices);
    for (int j = 0; j < graph->vertices; j++) {
        printf("%2d ", j);
    }
    printf("\n");

    for (int i = 0; i < graph->vertices; i++) {
        printf("%2d ", i);
        for (int j = 0; j < graph->vertices; j++) {
            printf("%2d ", graph->matrix[i][j]);
        }
        printf("\n");
    }
}

int** bfsMatrixAllPairs(GraphMatrix* graph) {
    if (graph == NULL) {
        return NULL;
    }

    int** distances = (int**)malloc(graph->vertices * sizeof(int*));
    for (int i = 0; i < graph->vertices; i++) {
        distances[i] = (int*)malloc(graph->vertices * sizeof(int));
        for (int j = 0; j < graph->vertices; j++) {
            distances[i][j] = -1;
        }
    }

    for (int start = 0; start < graph->vertices; start++) {
        int* visited = (int*)calloc(graph->vertices, sizeof(int));
        Queue* queue = createQueue(graph->vertices);

        distances[start][start] = 0;
        visited[start] = 1;
        enqueue(queue, start);

        while (!isQueueEmpty(queue)) {
            int current = dequeue(queue);

            for (int i = 0; i < graph->vertices; i++) {
                if (graph->matrix[current][i] == 1 && !visited[i]) {
                    distances[start][i] = distances[start][current] + 1;
                    visited[i] = 1;
                    enqueue(queue, i);
                }
            }
        }

        free(visited);
        freeQueue(queue);
    }
    return distances;
}

GraphList* matrixToList(GraphMatrix* graph) {
    if (graph == NULL) return NULL;

    GraphList* listGraph = (GraphList*)malloc(sizeof(GraphList));
    listGraph->vertices = graph->vertices;
    listGraph->lists = (Node**)malloc(graph->vertices * sizeof(Node*));

    for (int i = 0; i < graph->vertices; i++) {
        listGraph->lists[i] = NULL;
        for (int j = 0; j < graph->vertices; j++) {
            if (graph->matrix[i][j] == 1) {
                Node* newNode = (Node*)malloc(sizeof(Node));
                newNode->vertex = j;
                newNode->next = listGraph->lists[i];
                listGraph->lists[i] = newNode;
            }
        }
    }
    return listGraph;
}

int** bfsListAllPairs(GraphList* graph) {
    if (graph == NULL) {
        return NULL;
    }

    int** distances = (int**)malloc(graph->vertices * sizeof(int*));
    for (int i = 0; i < graph->vertices; i++) {
        distances[i] = (int*)malloc(graph->vertices * sizeof(int));
        for (int j = 0; j < graph->vertices; j++) {
            distances[i][j] = -1;
        }
    }

    for (int start = 0; start < graph->vertices; start++) {
        int* visited = (int*)calloc(graph->vertices, sizeof(int));
        Queue* queue = createQueue(graph->vertices);

        distances[start][start] = 0;
        visited[start] = 1;
        enqueue(queue, start);

        while (!isQueueEmpty(queue)) {
            int current = dequeue(queue);
            Node* temp = graph->lists[current];

            while (temp != NULL) {
                int neighbor = temp->vertex;
                if (!visited[neighbor]) {
                    distances[start][neighbor] = distances[start][current] + 1;
                    visited[neighbor] = 1;
                    enqueue(queue, neighbor);
                }
                temp = temp->next;
            }
        }

        free(visited);
        freeQueue(queue);
    }
    return distances;
}

void dfsMatrixUtil(GraphMatrix* graph, int start, int current, int** distances, int* visited, int distance) {
    visited[current] = 1;
    if (distances[start][current] == -1 || distance < distances[start][current]) {
        distances[start][current] = distance;
    }

    for (int i = 0; i < graph->vertices; i++) {
        if (graph->matrix[current][i] == 1 && !visited[i]) {
            dfsMatrixUtil(graph, start, i, distances, visited, distance + 1);
        }
    }

    visited[current] = 0;
}

int** dfsMatrixAllPairs(GraphMatrix* graph) {
    if (graph == NULL) {
        return NULL;
    }

    int** distances = (int**)malloc(graph->vertices * sizeof(int*));
    for (int i = 0; i < graph->vertices; i++) {
        distances[i] = (int*)malloc(graph->vertices * sizeof(int));
        for (int j = 0; j < graph->vertices; j++) {
            distances[i][j] = -1;
        }
    }

    for (int start = 0; start < graph->vertices; start++) {
        int* visited = (int*)calloc(graph->vertices, sizeof(int));
        dfsMatrixUtil(graph, start, start, distances, visited, 0);
        free(visited);
    }

    return distances;
}

void dfsListUtil(GraphList* graph, int start, int current, int** distances, int* visited, int distance) {
    visited[current] = 1;
    if (distances[start][current] == -1 || distance < distances[start][current]) {
        distances[start][current] = distance;
    }

    Node* temp = graph->lists[current];
    while (temp != NULL) {
        if (!visited[temp->vertex]) {
            dfsListUtil(graph, start, temp->vertex, distances, visited, distance + 1);
        }
        temp = temp->next;
    }

    visited[current] = 0;
}

int** dfsListAllPairs(GraphList* graph) {
    if (graph == NULL) {
        return NULL;
    }

    int** distances = (int**)malloc(graph->vertices * sizeof(int*));
    for (int i = 0; i < graph->vertices; i++) {
        distances[i] = (int*)malloc(graph->vertices * sizeof(int));
        for (int j = 0; j < graph->vertices; j++) {
            distances[i][j] = -1;
        }
    }

    for (int start = 0; start < graph->vertices; start++) {
        int* visited = (int*)calloc(graph->vertices, sizeof(int));
        dfsListUtil(graph, start, start, distances, visited, 0);
        free(visited);
    }

    return distances;
}

void printDistanceMatrix(int** distances, int vertices, const char* algorithm) {
    if (distances == NULL) {
        printf("Ошибка: матрица расстояний не вычислена!\n");
        return;
    }

    printf("\nМатрица расстояний (%s):\n", algorithm);
    printf("Из \\ В |");
    for (int j = 0; j < vertices; j++) {
        printf("%3d ", j);
    }
    printf("\n-------|");
    for (int j = 0; j < vertices; j++) {
        printf("----");
    }
    printf("\n");

    for (int i = 0; i < vertices; i++) {
        printf("%6d |", i);
        for (int j = 0; j < vertices; j++) {
            if (distances[i][j] == -1) {
                printf("  - ");
            }
            else {
                printf("%3d ", distances[i][j]);
            }
        }
        printf("\n");
    }
}

void freeGraphMatrix(GraphMatrix* graph) {
    if (graph == NULL) return;

    if (graph->matrix != NULL) {
        for (int i = 0; i < graph->vertices; i++) {
            free(graph->matrix[i]);
        }
        free(graph->matrix);
    }
    free(graph);
}

void freeGraphList(GraphList* graph) {
    if (graph == NULL) return;

    if (graph->lists != NULL) {
        for (int i = 0; i < graph->vertices; i++) {
            Node* current = graph->lists[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                free(temp);
            }
        }
        free(graph->lists);
    }
    free(graph);
}

void freeDistanceMatrix(int** matrix, int vertices) {
    if (matrix == NULL) return;

    for (int i = 0; i < vertices; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

double measureTimeMatrix(void* graph, int** (*algorithm)(void*)) {
    clock_t start_time = clock();
    int** result = algorithm(graph);
    clock_t end_time = clock();

    if (result != NULL) {
        int vertices;
        if (graph != NULL) {
            GraphMatrix* g = (GraphMatrix*)graph;
            vertices = g->vertices;
        }
        else {
            vertices = 0;
        }
        freeDistanceMatrix(result, vertices);
    }

    return ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
}

double measureTimeList(void* graph, int** (*algorithm)(void*)) {
    clock_t start_time = clock();
    int** result = algorithm(graph);
    clock_t end_time = clock();

    if (result != NULL) {
        int vertices;
        if (graph != NULL) {
            GraphList* g = (GraphList*)graph;
            vertices = g->vertices;
        }
        else {
            vertices = 0;
        }
        freeDistanceMatrix(result, vertices);
    }

    return ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
}

void performanceTest() {
    printf("\n=== ТЕСТИРОВАНИЕ ПРОИЗВОДИТЕЛЬНОСТИ ===\n");

    int test_sizes[] = { 50, 100, 200 };
    int num_tests = sizeof(test_sizes) / sizeof(test_sizes[0]);
    double densities[] = { 0.1, 0.3, 0.5 };

    for (int d = 0; d < 3; d++) {
        printf("\n--- Плотность графа: %.1f ---\n", densities[d]);
        printf("Размер графа | BFS (матрица) | BFS (списки) | DFS (матрица) | DFS (списки)\n");
        printf("---------------------------------------------------------------------------\n");

        for (int i = 0; i < num_tests; i++) {
            int size = test_sizes[i];

            GraphMatrix* test_graph = generateGraphMatrix(size, densities[d]);
            if (test_graph == NULL) continue;

            GraphList* test_list = matrixToList(test_graph);
            if (test_list == NULL) {
                freeGraphMatrix(test_graph);
                continue;
            }

            double time_bfs_matrix = measureTimeMatrix(test_graph, (int** (*)(void*))bfsMatrixAllPairs);
            double time_bfs_list = measureTimeList(test_list, (int** (*)(void*))bfsListAllPairs);
            double time_dfs_matrix = measureTimeMatrix(test_graph, (int** (*)(void*))dfsMatrixAllPairs);
            double time_dfs_list = measureTimeList(test_list, (int** (*)(void*))dfsListAllPairs);

            printf("%12d | %13.6f | %12.6f | %13.6f | %12.6f\n",
                size, time_bfs_matrix, time_bfs_list, time_dfs_matrix, time_dfs_list);

            freeGraphMatrix(test_graph);
            freeGraphList(test_list);
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int main_choice;

    do {
        printf("\n=== ОСНОВНОЕ МЕНЮ ===\n");
        printf("1. Работа с графом\n");
        printf("2. Тестирование производительности\n");
        printf("3. Выход\n");
        printf("Выберите действие (1-3): ");

        if (scanf("%d", &main_choice) != 1) {
            printf("Ошибка ввода! Попробуйте снова.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (main_choice) {
        case 1: {
            GraphMatrix* graph = createGraph();
            if (graph == NULL) {
                printf("Ошибка создания графа!\n");
                break;
            }

            printMatrix(graph);

            printf("\n=== МАТРИЦА РАССТОЯНИЙ BFS (МАТРИЦА) ===\n");
            int** bfs_matrix_distances = bfsMatrixAllPairs(graph);
            if (bfs_matrix_distances != NULL) {
                printDistanceMatrix(bfs_matrix_distances, graph->vertices, "BFS (матрица)");
                freeDistanceMatrix(bfs_matrix_distances, graph->vertices);
            }

            printf("\n=== ПРЕОБРАЗОВАНИЕ В СПИСКИ СМЕЖНОСТИ ===\n");
            GraphList* listGraph = matrixToList(graph);
            if (listGraph != NULL) {
                printf("\n=== МАТРИЦА РАССТОЯНИЙ BFS (СПИСКИ) ===\n");
                int** bfs_list_distances = bfsListAllPairs(listGraph);
                if (bfs_list_distances != NULL) {
                    printDistanceMatrix(bfs_list_distances, graph->vertices, "BFS (списки)");
                    freeDistanceMatrix(bfs_list_distances, graph->vertices);
                }

                printf("\n=== МАТРИЦА РАССТОЯНИЙ DFS (МАТРИЦА) ===\n");
                int** dfs_matrix_distances = dfsMatrixAllPairs(graph);
                if (dfs_matrix_distances != NULL) {
                    printDistanceMatrix(dfs_matrix_distances, graph->vertices, "DFS (матрица)");
                    freeDistanceMatrix(dfs_matrix_distances, graph->vertices);
                }

                printf("\n=== МАТРИЦА РАССТОЯНИЙ DFS (СПИСКИ) ===\n");
                int** dfs_list_distances = dfsListAllPairs(listGraph);
                if (dfs_list_distances != NULL) {
                    printDistanceMatrix(dfs_list_distances, graph->vertices, "DFS (списки)");
                    freeDistanceMatrix(dfs_list_distances, graph->vertices);
                }

                freeGraphList(listGraph);
            }

            freeGraphMatrix(graph);
            break;
        }
        case 2:
            performanceTest();
            break;
        case 3:
            printf("Программа завершена.\n");
            break;
        default:
            printf("Неверный выбор! Попробуйте снова.\n");
            break;
        }

    } while (main_choice != 3);

    return 0;
}