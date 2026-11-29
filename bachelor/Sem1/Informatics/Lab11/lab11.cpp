#include <iostream>
#include <clocale>
using namespace std;

// Структура узла односвязного списка
struct SinglyNode
{
    int data;
    SinglyNode* next;
};

// Структура узла двусвязного списка
struct DoublyNode
{
    int data;
    DoublyNode* next;
    DoublyNode* prev;
};

// ==========================================================
// ОДНОСВЯЗНЫЙ СПИСОК
// ==========================================================

// Создание нового узла
SinglyNode* createSinglyNode(int val)
{
    SinglyNode* node = new SinglyNode;
    node->data = val;
    node->next = nullptr;
    return node;
}

// Добавление в конец
void sPushBack(SinglyNode*& head, int val)
{
    SinglyNode* newNode = createSinglyNode(val);
    if (head == nullptr)
    {
        head = newNode;
        return;
    }
    SinglyNode* cur = head;
    while (cur->next)
        cur = cur->next;
    cur->next = newNode;
}

// Добавление в начало
void sPushFront(SinglyNode*& head, int val)
{
    SinglyNode* newNode = createSinglyNode(val);
    newNode->next = head;
    head = newNode;
}

// Добавление по индексу (0-based)
void sInsertAt(SinglyNode*& head, int index, int val)
{
    if (index <= 0 || head == nullptr)
    {
        sPushFront(head, val);
        return;
    }
    SinglyNode* cur = head;
    for (int i = 0; i < index - 1 && cur->next; i++)
        cur = cur->next;
    SinglyNode* newNode = createSinglyNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
}

// Вставка ПЕРЕД элементом с заданным значением
void sInsertBefore(SinglyNode*& head, int target, int val)
{
    if (!head)
        return;
    if (head->data == target)
    {
        sPushFront(head, val);
        return;
    }
    SinglyNode* cur = head;
    while (cur->next && cur->next->data != target)
        cur = cur->next;
    if (cur->next)
    {
        SinglyNode* newNode = createSinglyNode(val);
        newNode->next = cur->next;
        cur->next = newNode;
    }
}

// Вставка ПОСЛЕ элемента с заданным значением
void sInsertAfter(SinglyNode* head, int target, int val)
{
    SinglyNode* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (cur)
    {
        SinglyNode* newNode = createSinglyNode(val);
        newNode->next = cur->next;
        cur->next = newNode;
    }
}

// Удаление элемента по индексу
void sRemoveAt(SinglyNode*& head, int index)
{
    if (!head)
        return;
    if (index == 0)
    {
        SinglyNode* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    SinglyNode* cur = head;
    for (int i = 0; i < index - 1 && cur; i++)
        cur = cur->next;
    if (cur && cur->next)
    {
        SinglyNode* temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }
}

// Добавить K элементов, начиная с индекса
void sAddKFromIndex(SinglyNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
        sInsertAt(head, index + i, 100 + i);
}

// Удалить K элементов, начиная с индекса
void sRemoveKFromIndex(SinglyNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
        sRemoveAt(head, index);
}

// Сортировка методом вставки
void sSortInsertion(SinglyNode*& head)
{
    if (!head || !head->next)
        return;
    SinglyNode* sorted = nullptr;
    SinglyNode* cur = head;
    while (cur)
    {
        SinglyNode* next = cur->next;
        if (!sorted || sorted->data >= cur->data)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            SinglyNode* tmp = sorted;
            while (tmp->next && tmp->next->data < cur->data)
                tmp = tmp->next;
            cur->next = tmp->next;
            tmp->next = cur;
        }
        cur = next;
    }
    head = sorted;
}

// Вывод односвязного списка
void sPrint(SinglyNode* head)
{
    cout << "Singly: ";
    while (head)
    {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "nullptr\n";
}

// Удаление всего списка
void sClear(SinglyNode*& head)
{
    while (head)
    {
        SinglyNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// ==========================================================
// ДВУСВЯЗНЫЙ СПИСОК
// ==========================================================

// Создание нового узла
DoublyNode* createDoublyNode(int val)
{
    DoublyNode* node = new DoublyNode;
    node->data = val;
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

// Добавление в конец
void dPushBack(DoublyNode*& head, DoublyNode*& tail, int val)
{
    DoublyNode* newNode = createDoublyNode(val);
    if (!head)
    {
        head = tail = newNode;
        return;
    }
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
}

// Добавление в начало
void dPushFront(DoublyNode*& head, DoublyNode*& tail, int val)
{
    DoublyNode* newNode = createDoublyNode(val);
    if (!head)
    {
        head = tail = newNode;
        return;
    }
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
}

// Добавление по индексу
void dInsertAt(DoublyNode*& head, DoublyNode*& tail, int index, int val)
{
    if (index <= 0 || !head)
    {
        dPushFront(head, tail, val);
        return;
    }
    DoublyNode* cur = head;
    for (int i = 0; i < index && cur; i++)
        cur = cur->next;
    if (!cur)
    {
        dPushBack(head, tail, val);
        return;
    }
    DoublyNode* newNode = createDoublyNode(val);
    newNode->prev = cur->prev;
    newNode->next = cur;
    if (cur->prev)
        cur->prev->next = newNode;
    cur->prev = newNode;
}

// Вставка ПЕРЕД элементом
void dInsertBefore(DoublyNode*& head, DoublyNode*& tail, int target, int val)
{
    DoublyNode* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur)
        return;
    if (cur == head)
    {
        dPushFront(head, tail, val);
        return;
    }
    DoublyNode* newNode = createDoublyNode(val);
    newNode->prev = cur->prev;
    newNode->next = cur;
    cur->prev->next = newNode;
    cur->prev = newNode;
}

// Вставка ПОСЛЕ элемента
void dInsertAfter(DoublyNode*& head, DoublyNode*& tail, int target, int val)
{
    DoublyNode* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur)
        return;
    if (cur == tail)
    {
        dPushBack(head, tail, val);
        return;
    }
    DoublyNode* newNode = createDoublyNode(val);
    newNode->next = cur->next;
    newNode->prev = cur;
    cur->next->prev = newNode;
    cur->next = newNode;
}

// Удаление по индексу
void dRemoveAt(DoublyNode*& head, DoublyNode*& tail, int index)
{
    DoublyNode* cur = head;
    for (int i = 0; i < index && cur; i++)
        cur = cur->next;
    if (!cur)
        return;
    if (cur == head)
    {
        head = cur->next;
        if (head)
            head->prev = nullptr;
        else
            tail = nullptr;
    }
    else if (cur == tail)
    {
        tail = cur->prev;
        tail->next = nullptr;
    }
    else
    {
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
    }
    delete cur;
}

// Добавить K элементов с индекса
void dAddKFromIndex(DoublyNode*& head, DoublyNode*& tail, int index, int k)
{
    for (int i = 0; i < k; i++)
        dInsertAt(head, tail, index + i, 200 + i);
}

// Удалить K элементов с индекса
void dRemoveKFromIndex(DoublyNode*& head, DoublyNode*& tail, int index, int k)
{
    for (int i = 0; i < k; i++)
        dRemoveAt(head, tail, index);
}

// Сортировка методом вставки
void dSortInsertion(DoublyNode*& head, DoublyNode*& tail)
{
    if (!head || !head->next)
        return;
    DoublyNode* sorted = nullptr;
    DoublyNode* cur = head;
    while (cur)
    {
        DoublyNode* next = cur->next;
        if (!sorted || sorted->data >= cur->data)
        {
            cur->next = sorted;
            cur->prev = nullptr;
            if (sorted)
                sorted->prev = cur;
            sorted = cur;
        }
        else
        {
            DoublyNode* tmp = sorted;
            while (tmp->next && tmp->next->data < cur->data)
                tmp = tmp->next;
            cur->next = tmp->next;
            cur->prev = tmp;
            if (tmp->next)
                tmp->next->prev = cur;
            tmp->next = cur;
        }
        cur = next;
    }
    head = sorted;
    DoublyNode* t = head;
    while (t && t->next)
        t = t->next;
    tail = t;
}

// Вывод двусвязного списка
void dPrint(DoublyNode* head)
{
    cout << "Doubly: nullptr";
    while (head)
    {
        cout << " <- " << head->data << " -> ";
        head = head->next;
    }
    cout << "nullptr\n";
}

// Удаление всего списка
void dClear(DoublyNode*& head, DoublyNode*& tail)
{
    while (head)
    {
        DoublyNode* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

//ЗАГОЛОВОК ЗАДАНИЯ
void taskHeader(const char* label, const char* description)
{
    cout << "\n--- " << label << ": " << description << " ---\n";
}


int main()
{
    setlocale(LC_ALL,".UTF8");
    cout << "=============================================\n";
    cout << "             ОДНОСВЯЗНЫЙ СПИСОК              \n";
    cout << "=============================================\n";

    SinglyNode* sHead = nullptr;

    taskHeader("Задание 1", "Создание односвязного списка");
    sPushBack(sHead, 10);
    sPushBack(sHead, 20);
    sPushBack(sHead, 30);
    cout << "Создан список из элементов 10, 20, 30\n";
    sPrint(sHead);

    taskHeader("Задание 2", "Добавление в начало, конец и по индексу");
    sPushFront(sHead, 5);
    cout << "Добавили в начало число 5:\n";
    sPrint(sHead);
    sPushBack(sHead, 40);
    cout << "Добавили в конец число 40:\n";
    sPrint(sHead);
    sInsertAt(sHead, 2, 15);
    cout << "Добавили число 15 по индексу 2:\n";
    sPrint(sHead);

    taskHeader("Задание 3", "Добавление перед/после заданного элемента");
    sInsertBefore(sHead, 20, 18);
    cout << "Вставили 18 ПЕРЕД элементом 20:\n";
    sPrint(sHead);
    sInsertAfter(sHead, 20, 22);
    cout << "Вставили 22 ПОСЛЕ элемента 20:\n";
    sPrint(sHead);

    taskHeader("Задание 4", "Добавление/удаление K элементов с заданного индекса");
    cout << "Добавляем 3 элемента (100, 101, 102) начиная с индекса 1:\n";
    sAddKFromIndex(sHead, 1, 3);
    sPrint(sHead);
    cout << "Удаляем 3 элемента начиная с индекса 1:\n";
    sRemoveKFromIndex(sHead, 1, 3);
    sPrint(sHead);

    taskHeader("Задание 6", "Сортировка методом вставки (по возрастанию)");
    cout << "До сортировки:\n";
    sPrint(sHead);
    sSortInsertion(sHead);
    cout << "После сортировки:\n";
    sPrint(sHead);

    taskHeader("Задание 7", "Удаление списка");
    sClear(sHead);
    cout << "Список очищен. head = " << (sHead == nullptr ? "nullptr" : "не nullptr") << "\n";

    cout << "\n=============================================\n";
    cout << "              ДВУСВЯЗНЫЙ СПИСОК              \n";
    cout << "=============================================\n";

    DoublyNode* dHead = nullptr;
    DoublyNode* dTail = nullptr;

    taskHeader("Задание 1", "Создание двусвязного списка");
    dPushBack(dHead, dTail, 100);
    dPushBack(dHead, dTail, 200);
    dPushBack(dHead, dTail, 300);
    cout << "Создан список из элементов 100, 200, 300\n";
    dPrint(dHead);

    taskHeader("Задание 2", "Добавление в начало, конец и по индексу");
    dPushFront(dHead, dTail, 50);
    cout << "Добавили в начало число 50:\n";
    dPrint(dHead);
    dPushBack(dHead, dTail, 400);
    cout << "Добавили в конец число 400:\n";
    dPrint(dHead);
    dInsertAt(dHead, dTail, 2, 150);
    cout << "Добавили число 150 по индексу 2:\n";
    dPrint(dHead);

    taskHeader("Задание 3", "Добавление перед/после заданного элемента");
    dInsertBefore(dHead, dTail, 200, 180);
    cout << "Вставили 180 ПЕРЕД элементом 200:\n";
    dPrint(dHead);
    dInsertAfter(dHead, dTail, 200, 220);
    cout << "Вставили 220 ПОСЛЕ элемента 200:\n";
    dPrint(dHead);

    taskHeader("Задание 4", "Добавление/удаление K элементов с заданного индекса");
    cout << "Добавляем 3 элемента (200, 201, 202) начиная с индекса 1:\n";
    dAddKFromIndex(dHead, dTail, 1, 3);
    dPrint(dHead);
    cout << "Удаляем 3 элемента начиная с индекса 1:\n";
    dRemoveKFromIndex(dHead, dTail, 1, 3);
    dPrint(dHead);

    taskHeader("Задание 6", "Сортировка методом вставки (по возрастанию)");
    cout << "До сортировки:\n";
    dPrint(dHead);
    dSortInsertion(dHead, dTail);
    cout << "После сортировки:\n";
    dPrint(dHead);

    taskHeader("Задание 7", "Удаление списка");
    dClear(dHead, dTail);
    cout << "Список очищен. head = " << (dHead == nullptr ? "nullptr" : "не nullptr") << "\n";
    return 0;
}
