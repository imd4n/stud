/*
 * Лабораторная работа № 3. Линейные списки.
 * Вариант 3: операции 1, 4, 7 и функция, которая после каждого звена
 * с заданным значением вставляет еще одно звено с таким же значением.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;           // значение элемента
    struct Node* next;  // указатель на следующее звено
} Node;

// Прототипы функций
int readNumber(void);
int findValue(Node* head, int value);
void deleteList(Node** head);
Node* createList(int n);
void printList(Node* head);
void insertEnd(Node** head, int value);
int deleteEnd(Node** head);
int duplicateAfterValue(Node* head, int value);

/*
 * Функция readNumber
 * 1. Назначение: ввод целого числа с повтором запроса при неверном вводе.
 * 2. Прототип: int readNumber(void)
 * 3. Обращение: int n = readNumber();
 * 4. Параметры: отсутствуют (void).
 *    Возвращаемое значение: int — введенное число.
 * 5. Блок-схема: рисунок 2 отчёта.
 */
int readNumber(void)
{
    int value;
    while (scanf("%d", &value) != 1)
    {
        printf("Ошибка ввода. Введите целое число: ");
        while (getchar() != '\n')
        {
            // пропускаем некорректные символы до конца строки
        }
    }
    return value;
} // readNumber

/*
 * Функция findValue (операция 1)
 * 1. Назначение: поиск в списке элемента с заданным значением; возвращает
 *    номер первого вхождения (нумерация с 1), 0 — если элемент не найден.
 * 2. Прототип: int findValue(Node* head, int value)
 * 3. Обращение: int pos = findValue(head, 12);
 * 4. Параметры:
 *    head  — Node* — указатель на первое звено списка (входной);
 *    value — int   — искомое значение (входной).
 *    Возвращаемое значение: int — номер позиции или 0.
 * 5. Блок-схема: рисунок 5 отчёта.
 */
int findValue(Node* head, int value)
{
    int pos = 1;
    for (Node* p = head; p != NULL; p = p->next, ++pos)
    {
        if (p->data == value) return pos;
    }
    return 0;
} // findValue

/*
 * Функция deleteList (удаление списка)
 * 1. Назначение: освобождение памяти всех звеньев и обнуление указателя
 *    на начало списка.
 * 2. Прототип: void deleteList(Node** head)
 * 3. Обращение: deleteList(&head);
 * 4. Параметры:
 *    head — Node** — адрес указателя на первое звено (входной/выходной).
 * 5. Блок-схема: рисунок 4 отчёта.
 */
void deleteList(Node** head)
{
    Node* p = *head;
    while (p != NULL)
    {
        Node* next = p->next; // сохраняем адрес следующего звена
        free(p);
        p = next;
    }
    *head = NULL;
    printf("Список удален.\n");
} // deleteList

/*
 * Функция createList (создание списка)
 * 1. Назначение: создание односвязного списка из n уникальных значений,
 *    вводимых пользователем. Повторное вхождение значения запрещено.
 * 2. Прототип: Node* createList(int n)
 * 3. Обращение: Node* head = createList(5);
 * 4. Параметры:
 *    n — int — число элементов списка (входной).
 *    Возвращаемое значение: Node* — указатель на первое звено.
 * 5. Блок-схема: рисунок 3 отчёта.
 */
Node* createList(int n)
{
    Node* head = NULL;
    Node* tail = NULL;

    for (int i = 0; i < n; ++i)
    {
        int value;
        for (;;)
        {
            printf("Элемент %d: ", i + 1);
            value = readNumber();
            if (findValue(head, value) == 0) break; // значение не повторяется
            printf("Это значение уже есть в списке. Введите другое.\n");
        }

        Node* node = (Node*)malloc(sizeof(Node));
        if (node == NULL)
        {
            printf("Ошибка выделения памяти.\n");
            deleteList(&head);
            return NULL;
        }
        node->data = value;
        node->next = NULL;

        if (head == NULL) head = node; // первое звено
        else tail->next = node;        // присоединение к концу
        tail = node;
    }
    return head;
} // createList

/*
 * Функция printList (вывод списка)
 * 1. Назначение: вывод на экран значений всех элементов списка.
 * 2. Прототип: void printList(Node* head)
 * 3. Обращение: printList(head);
 * 4. Параметры:
 *    head — Node* — указатель на первое звено списка (входной).
 * 5. Блок-схема: рисунок 6 отчёта.
 */
void printList(Node* head)
{
    if (head == NULL)
    {
        printf("Список пуст.\n");
        return;
    }
    printf("Список: ");
    for (Node* p = head; p != NULL; p = p->next)
    {
        printf("%d ", p->data);
    }
    printf("\n");
} // printList

/*
 * Функция insertEnd (операция 4)
 * 1. Назначение: включение нового элемента в конец списка. Повторное
 *    вхождение значения запрещено.
 * 2. Прототип: void insertEnd(Node** head, int value)
 * 3. Обращение: insertEnd(&head, 6);
 * 4. Параметры:
 *    head  — Node** — адрес указателя на первое звено (входной/выходной);
 *    value — int    — значение нового элемента (входной).
 * 5. Блок-схема: рисунок 7 отчёта.
 */
void insertEnd(Node** head, int value)
{
    if (findValue(*head, value) != 0)
    {
        printf("Значение %d уже есть в списке, вставка отменена.\n", value);
        return;
    }

    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        return;
    }
    node->data = value;
    node->next = NULL;

    if (*head == NULL)
    {
        *head = node; // список был пустым
    }
    else
    {
        Node* p = *head;
        while (p->next != NULL) p = p->next; // поиск последнего звена
        p->next = node;
    }
    printf("Элемент %d добавлен в конец списка.\n", value);
} // insertEnd

/*
 * Функция deleteEnd (операция 7)
 * 1. Назначение: удаление элемента из конца списка.
 * 2. Прототип: int deleteEnd(Node** head)
 * 3. Обращение: int deleted = deleteEnd(&head);
 * 4. Параметры:
 *    head — Node** — адрес указателя на первое звено (входной/выходной).
 *    Возвращаемое значение: int — 1 при удалении, 0 если список пуст.
 * 5. Блок-схема: рисунок 8 отчёта.
 */
int deleteEnd(Node** head)
{
    if (*head == NULL)
    {
        printf("Список пуст, удалять нечего.\n");
        return 0;
    }

    Node* p = *head;
    if (p->next == NULL)
    {
        *head = NULL; // в списке было одно звено
    }
    else
    {
        while (p->next->next != NULL) p = p->next; // предпоследнее звено
        Node* last = p->next;
        p->next = NULL;
        p = last;
    }

    int value = p->data;
    free(p);
    printf("Удален последний элемент: %d\n", value);
    return 1;
} // deleteEnd

/*
 * Функция duplicateAfterValue (дополнительная функция варианта 3)
 * 1. Назначение: после каждого звена с заданным значением вставляет еще
 *    одно звено с таким же значением. Возвращает число вставленных звеньев.
 * 2. Прототип: int duplicateAfterValue(Node* head, int value)
 * 3. Обращение: int count = duplicateAfterValue(head, 7);
 * 4. Параметры:
 *    head  — Node* — указатель на первое звено списка (входной);
 *    value — int   — значение, после которого вставляются копии (входной).
 *    Возвращаемое значение: int — количество вставленных звеньев.
 * 5. Блок-схема: рисунок 9 отчёта.
 */
int duplicateAfterValue(Node* head, int value)
{
    int count = 0;
    Node* p = head;

    while (p != NULL)
    {
        if (p->data == value)
        {
            Node* copy = (Node*)malloc(sizeof(Node));
            if (copy == NULL)
            {
                printf("Ошибка выделения памяти.\n");
                break;
            }
            copy->data = value;
            copy->next = p->next;
            p->next = copy;
            ++count;
            p = copy->next; // не обрабатываем только что вставленную копию
        }
        else
        {
            p = p->next;
        }
    }
    printf("Вставлено звеньев со значением %d: %d\n", value, count);
    return count;
} // duplicateAfterValue

/*
 * Функция main
 * 1. Назначение: реализация меню: создание, вывод и удаление списка,
 *    операции 1, 4, 7 и дублирование звеньев с заданным значением.
 * 2. Прототип: int main(void)
 * 3. Обращение: вызывается операционной системой при запуске программы.
 * 4. Параметры: отсутствуют (void).
 * 5. Блок-схема: рисунок 1 отчёта.
 */
int main(void)
{
    Node* head = NULL;
    int choice;

    setvbuf(stdout, NULL, _IONBF, 0); // вывод без задержки при перенаправлении

    do
    {
        printf("\n===== МЕНЮ =====\n");
        printf("1 - Создать список\n");
        printf("2 - Вывести список\n");
        printf("3 - Удалить список\n");
        printf("4 - Поиск элемента по значению (операция 1)\n");
        printf("5 - Вставка элемента в конец (операция 4)\n");
        printf("6 - Удаление элемента из конца (операция 7)\n");
        printf("7 - Дублирование звеньев с заданным значением (вариант 3)\n");
        printf("0 - Выход\n");
        printf("Выберите команду: ");
        choice = readNumber();

        switch (choice)
        {
            case 1:
            {
                if (head != NULL) deleteList(&head); // освобождаем старый список
                printf("Введите число элементов списка: ");
                int n = readNumber();
                if (n < 1)
                {
                    printf("Число элементов должно быть положительным.\n");
                    break;
                }
                head = createList(n);
                printf("Создан список из %d элементов.\n", n);
                break;
            }
            case 2:
                printList(head);
                break;
            case 3:
                if (head == NULL) printf("Список уже пуст.\n");
                else deleteList(&head);
                break;
            case 4:
            {
                printf("Введите искомое значение: ");
                int value = readNumber();
                int pos = findValue(head, value);
                if (pos == 0) printf("Элемент %d не найден.\n", value);
                else printf("Элемент %d найден на позиции %d.\n", value, pos);
                break;
            }
            case 5:
            {
                printf("Введите значение нового элемента: ");
                int value = readNumber();
                insertEnd(&head, value);
                break;
            }
            case 6:
                deleteEnd(&head);
                break;
            case 7:
            {
                printf("Введите значение для дублирования: ");
                int value = readNumber();
                duplicateAfterValue(head, value);
                break;
            }
            case 0:
                printf("Завершение работы.\n");
                break;
            default:
                printf("Неизвестная команда. Повторите ввод.\n");
                break;
        }
    } while (choice != 0);

    if (head != NULL) deleteList(&head); // очистка памяти перед выходом
    return 0;
} // main
