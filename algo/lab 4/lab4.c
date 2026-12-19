/*
 * Лабораторная работа № 4. Бинарные деревья поиска.
 * Вариант 7: сумма элементов, кратных 5, отдельно в левом и правом поддеревьях.
 * Диапазон ключей этапа 1: D = [-50; 50].
 *
 * Рандомизированное дерево понимается как дерево поиска, в которое ключи
 * вставляются в случайном порядке (случайная перестановка исходной
 * последовательности). Высота усредняется по REPEATS перестановкам.
 */
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define STAGE1_SIZE 22
#define STAGE1_MIN (-50)
#define STAGE1_MAX 50
#define TOTAL_KEYS 300
#define REPEATS 20

typedef struct Node
{
    int key;               // значение ключа
    struct Node* left;     // левое поддерево
    struct Node* right;    // правое поддерево
} Node;

// --- Операции над деревом поиска ---

Node* createNode(int key);
Node* insert(Node* root, int key);
Node* findNode(Node* root, int key);
Node* findNodeTrace(Node* root, int key, int* step);
Node* removeNode(Node* root, int key, int* removed);
void printTree(Node* root, int depth, char side);
int height(Node* root);
int countNodes(Node* root);
void inorder(Node* root);
void deleteTree(Node* root);
void deleteTreeRec(Node* root);

// --- Дополнительная функция варианта 7 ---

long long sumMultiples(Node* root);
void subtreeSums(Node* root, long long* leftSum, long long* rightSum);

// --- Вспомогательные функции ---

int* generateUnique(int n, int minVal, int maxVal);
int contains(const int* a, int n, int value);
int cmpInt(const void* pa, const void* pb);
void shuffle(int* a, int n);
double buildHeight(const int* keys, int n, int randomized, int repeats);
int findByChildCount(Node* root, int need, int* key);
int readNumber(void);
void runStage2(void);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    setvbuf(stdout, NULL, _IONBF, 0); // вывод без задержки при перенаправлении
    srand(42);                       // воспроизводимость результатов экспериментов

    Node* root = NULL;               // дерево пока пусто
    int choice;                      // сюда читаем номер выбранной команды

    printf("============================================================\n");
    printf("Лабораторная работа № 4. Бинарные деревья поиска.\n");
    printf("Вариант 7. D = [-50; 50].\n");
    printf("============================================================\n");

    do                               // меню крутится до тех пор, пока не введут 0
    {
        printf("\n===== МЕНЮ =====\n");
        printf("1  - Создать дерево из %d случайных ключей (этап 1)\n", STAGE1_SIZE);
        printf("2  - Вывести дерево (L - левое ребро, R - правое ребро)\n");
        printf("3  - Симметричный обход\n");
        printf("4  - Высота и число узлов\n");
        printf("5  - Вариант 7: суммы кратных 5 в поддеревьях корня\n");
        printf("6  - Вставить ключ\n");
        printf("7  - Найти ключ\n");
        printf("8  - Удалить ключ\n");
        printf("9  - Удалить всё дерево\n");
        printf("10 - Эксперимент: высота от числа ключей (этап 2)\n");
        printf("0  - Выход\n");
        printf("Выберите команду: ");
        choice = readNumber();       // прочитали номер команды

        switch (choice)              // разобрали, что выбрал пользователь
        {
            case 1:
            {
                if (root != NULL)    // освобождаем старое дерево
                {
                    deleteTree(root);
                    root = NULL;
                }
                int* keys = generateUnique(STAGE1_SIZE, STAGE1_MIN, STAGE1_MAX);
                printf("Случайный массив (%d элементов):\n", STAGE1_SIZE);
                for (int i = 0; i < STAGE1_SIZE; ++i) printf("%d ", keys[i]);
                printf("\n");
                for (int i = 0; i < STAGE1_SIZE; ++i) root = insert(root, keys[i]);
                free(keys);
                printf("Создано дерево из %d уникальных ключей.\n", STAGE1_SIZE);
                break;
            }
            case 2:
                if (root == NULL) printf("Дерево пусто.\n");
                else
                {
                    printf("Дерево (L - левое ребро, R - правое ребро):\n");
                    printTree(root, 0, ' ');
                }
                break;
            case 3:
                if (root == NULL) printf("Дерево пусто.\n");
                else
                {
                    printf("Симметричный обход (отсортированная последовательность):\n");
                    inorder(root);
                    printf("\n");
                }
                break;
            case 4:
                printf("Высота дерева (число узлов на самом длинном пути): %d\n",
                       height(root));
                printf("Количество узлов: %d\n", countNodes(root));
                break;
            case 5:
            {
                long long leftSum = 0, rightSum = 0;
                subtreeSums(root, &leftSum, &rightSum);
                printf("Вариант 7: сумма кратных 5 в левом поддереве корня = %lld, "
                       "в правом поддереве корня = %lld\n", leftSum, rightSum);
                break;
            }
            case 6:
            {
                printf("Введите значение нового элемента: ");
                int value = readNumber();
                root = insert(root, value);
                printf("Вставка ключа %d: найден = %s, узлов стало %d\n",
                       value, findNode(root, value) != NULL ? "да" : "нет",
                       countNodes(root));
                break;
            }
            case 7:
            {
                printf("Введите искомое значение: ");
                int value = readNumber();
                printf("Поиск ключа %d (промежуточные значения):\n", value);
                int step = 1;
                Node* found = findNodeTrace(root, value, &step);
                printf("Результат: ключ %d %s\n", value,
                       found != NULL ? "найден" : "не найден");
                break;
            }
            case 8:
            {
                if (root == NULL) { printf("Дерево пусто.\n"); break; }
                printf("Введите ключ для удаления: ");
                int value = readNumber();
                Node* node = findNode(root, value);
                if (node == NULL)
                {
                    printf("Ключ %d не найден.\n", value);
                    break;
                }
                // Определяем случай удаления до того, как узел будет освобождён.
                int children = (node->left != NULL) + (node->right != NULL);
                const char* caseName[3] =
                    {"лист (0 детей)", "один ребёнок", "два ребёнка"};
                int removed = 0;
                root = removeNode(root, value, &removed);
                printf("Удаление (%s): ключ %d, выполнено = %s, узлов осталось %d, "
                       "высота %d\n", caseName[children], value,
                       removed ? "да" : "нет", countNodes(root), height(root));
                break;
            }
            case 9:
                if (root == NULL) printf("Дерево уже пусто.\n");
                else
                {
                    deleteTree(root);
                    root = NULL;     // после освобождения памяти указатель нельзя использовать
                    printf("Дерево удалено.\n");
                }
                break;
            case 10:
                runStage2();
                break;
            case 0:
                printf("Завершение работы.\n");
                break;
            default:
                printf("Неизвестная команда. Повторите ввод.\n");
                break;
        }
    } while (choice != 0);           // пока не выбрали «выход»

    if (root != NULL) deleteTree(root); // очистка памяти перед выходом
    return 0;
} // main

Node* createNode(int key)
{
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        exit(1);
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
} // createNode

// Вставка: дубликаты игнорируются.
Node* insert(Node* root, int key)
{
    if (root == NULL) return createNode(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    return root;
} // insert

Node* findNode(Node* root, int key)
{
    if (root == NULL) return NULL;
    if (key == root->key) return root;
    if (key < root->key) return findNode(root->left, key);
    return findNode(root->right, key);
} // findNode

// Поиск с выводом промежуточных значений: печатает каждый посещённый узел,
// результат сравнения и выбранное направление. step - номер текущего шага.
Node* findNodeTrace(Node* root, int key, int* step)
{
    if (root == NULL)
    {
        printf("  шаг %d: пустой указатель - ключ не найден\n", *step);
        return NULL;
    }
    printf("  шаг %d: узел %d - ", (*step)++, root->key);
    if (key == root->key)
    {
        printf("совпадение, ключ найден\n");
        return root;
    }
    if (key < root->key)
    {
        printf("%d < %d, идём влево\n", key, root->key);
        return findNodeTrace(root->left, key, step);
    }
    printf("%d > %d, идём вправо\n", key, root->key);
    return findNodeTrace(root->right, key, step);
} // findNodeTrace

// Удаление минимального узла поддерева: его ключ возвращается через minKey.
Node* deleteMin(Node* root, int* minKey)
{
    if (root->left == NULL)
    {
        *minKey = root->key;
        Node* right = root->right;
        free(root);
        return right;
    }
    root->left = deleteMin(root->left, minKey);
    return root;
} // deleteMin

// Три случая: 0 детей, 1 ребёнок, 2 ребёнка (замена на минимальный из правого поддерева).
Node* removeNode(Node* root, int key, int* removed)
{
    if (root == NULL) return NULL;
    if (key < root->key)
    {
        root->left = removeNode(root->left, key, removed);
    }
    else if (key > root->key)
    {
        root->right = removeNode(root->right, key, removed);
    }
    else
    {
        *removed = 1;
        if (root->left == NULL)
        {
            Node* right = root->right;
            free(root);
            return right;
        }
        if (root->right == NULL)
        {
            Node* left = root->left;
            free(root);
            return left;
        }
        int minKey;
        root->right = deleteMin(root->right, &minKey);
        root->key = minKey;
    }
    return root;
} // removeNode

void printTree(Node* root, int depth, char side)
{
    if (root == NULL) return;
    printTree(root->right, depth + 1, 'R');
    if (depth == 0)
        printf("root: %d\n", root->key);
    else
        printf("%*s%c: %d\n", depth * 2, "", side, root->key);
    printTree(root->left, depth + 1, 'L');
} // printTree

int height(Node* root)
{
    if (root == NULL) return 0;
    int hl = height(root->left);
    int hr = height(root->right);
    return 1 + (hl > hr ? hl : hr);
} // height

int countNodes(Node* root)
{
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
} // countNodes

// Обход для получения отсортированной последовательности ключей.
void inorder(Node* root)
{
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
} // inorder

// Удаление дерева: сначала поддеревья, затем корень.
void deleteTree(Node* root)
{
    deleteTreeRec(root);
} // deleteTree

void deleteTreeRec(Node* root)
{
    if (root == NULL) return;
    deleteTreeRec(root->left);
    deleteTreeRec(root->right);
    free(root);
} // deleteTreeRec

long long sumMultiples(Node* root)
{
    if (root == NULL) return 0;
    long long sum = (root->key % 5 == 0) ? root->key : 0;
    return sum + sumMultiples(root->left) + sumMultiples(root->right);
} // sumMultiples

// Суммы кратных 5 отдельно в левом и правом поддеревьях корня.
void subtreeSums(Node* root, long long* leftSum, long long* rightSum)
{
    if (root == NULL)
    {
        *leftSum = 0;
        *rightSum = 0;
        return;
    }
    *leftSum = sumMultiples(root->left);
    *rightSum = sumMultiples(root->right);
} // subtreeSums

// Случайная последовательность уникальных чисел из [minVal, maxVal].
int* generateUnique(int n, int minVal, int maxVal)
{
    int* a = (int*)malloc(n * sizeof(int));
    if (a == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        exit(1);
    }
    for (int i = 0; i < n; ++i)
    {
        int value;
        do
        {
            value = minVal + rand() % (maxVal - minVal + 1);
        } while (contains(a, i, value));
        a[i] = value;
    }
    return a;
} // generateUnique

int contains(const int* a, int n, int value)
{
    for (int i = 0; i < n; ++i)
        if (a[i] == value) return 1;
    return 0;
} // contains

int cmpInt(const void* pa, const void* pb)
{
    int a = *(const int*)pa;
    int b = *(const int*)pb;
    return (a > b) - (a < b);
} // cmpInt

void shuffle(int* a, int n)
{
    for (int i = n - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
    }
} // shuffle

// Высота дерева из первых n ключей. При randomized = 1 ключи вставляются
// в случайном порядке; результат усредняется по repeats перестановкам.
double buildHeight(const int* keys, int n, int randomized, int repeats)
{
    if (!randomized)
    {
        Node* root = NULL;
        for (int i = 0; i < n; ++i) root = insert(root, keys[i]);
        int h = height(root);
        deleteTree(root);
        return h;
    }
    int* copy = (int*)malloc(n * sizeof(int));
    double total = 0;
    for (int r = 0; r < repeats; ++r)
    {
        for (int i = 0; i < n; ++i) copy[i] = keys[i];
        shuffle(copy, n);
        Node* root = NULL;
        for (int i = 0; i < n; ++i) root = insert(root, copy[i]);
        total += height(root);
        deleteTree(root);
    }
    free(copy);
    return total / repeats;
} // buildHeight

// Поиск первого узла с заданным числом детей (обход в прямом порядке).
int findByChildCount(Node* root, int need, int* key)
{
    if (root == NULL) return 0;
    int children = (root->left != NULL) + (root->right != NULL);
    if (children == need)
    {
        *key = root->key;
        return 1;
    }
    if (findByChildCount(root->left, need, key)) return 1;
    return findByChildCount(root->right, need, key);
} // findByChildCount

/* Читает целое число с клавиатуры, не давая программе упасть на мусоре во вводе. */
int readNumber(void)
{
    int value;
    while (scanf("%d", &value) != 1)  // пока scanf не прочитал число (вернул не 1)
    {
        printf("Ошибка ввода. Введите целое число: ");
        while (getchar() != '\n')     // чистим буфер: выкидываем мусор до Enter
        {
            // пропускаем некорректные символы до конца строки
        }
    }
    return value;                     // вернули то число, что прочитали
} // readNumber

/* Этап 2: таблицы высоты для обычного и рандомизированного деревьев. */
void runStage2(void)
{
    printf("\nЭТАП 2. Зависимость высоты дерева от числа ключей\n\n");
    printf("Случайные ключи: %d уникальных значений из [1; %d].\n",
           TOTAL_KEYS, 1000000);
    printf("Обычное дерево строится в порядке следования ключей; "
           "рандомизированное - по случайной перестановке, "
           "среднее по %d перестановкам.\n\n", REPEATS);

    int* randomKeys = generateUnique(TOTAL_KEYS, 1, 1000000);
    int* sortedKeys = (int*)malloc(TOTAL_KEYS * sizeof(int));
    for (int i = 0; i < TOTAL_KEYS; ++i) sortedKeys[i] = randomKeys[i];
    qsort(sortedKeys, TOTAL_KEYS, sizeof(int), cmpInt);

    printf("Первые 25 случайных ключей:");
    for (int i = 0; i < 25; ++i) printf(" %d", randomKeys[i]);
    printf("\nПервые 25 отсортированных ключей:");
    for (int i = 0; i < 25; ++i) printf(" %d", sortedKeys[i]);
    printf("\n\n");

    printf("Таблица 1 — случайная последовательность\n");
    printf("| n | Обычное дерево | Рандомизированное дерево |\n");
    printf("|---|----------------|--------------------------|\n");
    for (int n = 25; n <= TOTAL_KEYS; n += 25)
    {
        double ordinary = buildHeight(randomKeys, n, 0, REPEATS);
        double randomized = buildHeight(randomKeys, n, 1, REPEATS);
        printf("| %d | %.0f | %.2f |\n", n, ordinary, randomized);
    }
    printf("\n");

    printf("Таблица 2 — отсортированная последовательность\n");
    printf("| n | Обычное дерево | Рандомизированное дерево |\n");
    printf("|---|----------------|--------------------------|\n");
    for (int n = 25; n <= TOTAL_KEYS; n += 25)
    {
        double ordinary = buildHeight(sortedKeys, n, 0, REPEATS);
        double randomized = buildHeight(sortedKeys, n, 1, REPEATS);
        printf("| %d | %.0f | %.2f |\n", n, ordinary, randomized);
    }
    printf("\n");

    free(randomKeys);
    free(sortedKeys);
} // runStage2
