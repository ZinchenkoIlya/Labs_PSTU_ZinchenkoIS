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

SinglyNode* createSinglyNode(int val)
{
    SinglyNode* node = new SinglyNode;
    node->data = val;
    node->next = nullptr;
    return node;
}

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

void sPushFront(SinglyNode*& head, int val)
{
    SinglyNode* newNode = createSinglyNode(val);
    newNode->next = head;
    head = newNode;
}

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
    else
    {
        cout << "Элемент " << target << " не найден!\n";
    }
}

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
    else
    {
        cout << "Элемент " << target << " не найден!\n";
    }
}

void sRemoveAt(SinglyNode*& head, int index)
{
    if (!head || index < 0)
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

// Добавить K элементов, начиная с индекса (с вводом от пользователя)
void sAddKFromIndex(SinglyNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Введите значение " << i + 1 << "-го добавляемого элемента: ";
        cin >> val;
        sInsertAt(head, index + i, val);
    }
}

void sRemoveKFromIndex(SinglyNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
        sRemoveAt(head, index);
}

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

DoublyNode* createDoublyNode(int val)
{
    DoublyNode* node = new DoublyNode;
    node->data = val;
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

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

void dInsertBefore(DoublyNode*& head, DoublyNode*& tail, int target, int val)
{
    DoublyNode* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur)
    {
        cout << "Элемент " << target << " не найден!\n";
        return;
    }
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

void dInsertAfter(DoublyNode*& head, DoublyNode*& tail, int target, int val)
{
    DoublyNode* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur)
    {
        cout << "Элемент " << target << " не найден!\n";
        return;
    }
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

void dRemoveAt(DoublyNode*& head, DoublyNode*& tail, int index)
{
    if (index < 0)
        return;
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

// Добавить K элементов с индекса (с вводом от пользователя)
void dAddKFromIndex(DoublyNode*& head, DoublyNode*& tail, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Введите значение " << i + 1 << "-го добавляемого элемента: ";
        cin >> val;
        dInsertAt(head, tail, index + i, val);
    }
}

void dRemoveKFromIndex(DoublyNode*& head, DoublyNode*& tail, int index, int k)
{
    for (int i = 0; i < k; i++)
        dRemoveAt(head, tail, index);
}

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

void taskHeader(const char* label, const char* description)
{
    cout << "\n--- " << label << ": " << description << " ---\n";
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int n, val, index, target, k;

    cout << "=============================================\n";
    cout << "             ОДНОСВЯЗНЫЙ СПИСОК              \n";
    cout << "=============================================\n";

    SinglyNode* sHead = nullptr;

    taskHeader("Задание 1", "Создание односвязного списка");
    cout << "Введите количество начальных элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cout << "Элемент [" << i << "]: ";
        cin >> val;
        sPushBack(sHead, val);
    }
    sPrint(sHead);

    taskHeader("Задание 2", "Добавление в начало, конец и по индексу");
    cout << "Введите число для добавления в начало: ";
    cin >> val;
    sPushFront(sHead, val);
    sPrint(sHead);

    cout << "Введите число для добавления в конец: ";
    cin >> val;
    sPushBack(sHead, val);
    sPrint(sHead);

    cout << "Введите индекс и число для вставки (через пробел): ";
    cin >> index >> val;
    sInsertAt(sHead, index, val);
    sPrint(sHead);

    taskHeader("Задание 3", "Добавление перед/после заданного элемента");
    cout << "Введите элемент, ПЕРЕД которым вставить, и новое значение: ";
    cin >> target >> val;
    sInsertBefore(sHead, target, val);
    sPrint(sHead);

    cout << "Введите элемент, ПОСЛЕ которого вставить, и новое значение: ";
    cin >> target >> val;
    sInsertAfter(sHead, target, val);
    sPrint(sHead);

    taskHeader("Задание 4", "Добавление/удаление K элементов с заданного индекса");
    cout << "Введите индекс и количество (K) элементов для добавления: ";
    cin >> index >> k;
    sAddKFromIndex(sHead, index, k);
    sPrint(sHead);

    cout << "Введите индекс и количество (K) элементов для удаления: ";
    cin >> index >> k;
    sRemoveKFromIndex(sHead, index, k);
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
    cout << "Введите количество начальных элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cout << "Элемент [" << i << "]: ";
        cin >> val;
        dPushBack(dHead, dTail, val);
    }
    dPrint(dHead);

    taskHeader("Задание 2", "Добавление в начало, конец и по индексу");
    cout << "Введите число для добавления в начало: ";
    cin >> val;
    dPushFront(dHead, dTail, val);
    dPrint(dHead);

    cout << "Введите число для добавления в конец: ";
    cin >> val;
    dPushBack(dHead, dTail, val);
    dPrint(dHead);

    cout << "Введите индекс и число для вставки (через пробел): ";
    cin >> index >> val;
    dInsertAt(dHead, dTail, index, val);
    dPrint(dHead);

    taskHeader("Задание 3", "Добавление перед/после заданного элемента");
    cout << "Введите элемент, ПЕРЕД которым вставить, и новое значение: ";
    cin >> target >> val;
    dInsertBefore(dHead, dTail, target, val);
    dPrint(dHead);

    cout << "Введите элемент, ПОСЛЕ которого вставить, и новое значение: ";
    cin >> target >> val;
    dInsertAfter(dHead, dTail, target, val);
    dPrint(dHead);

    taskHeader("Задание 4", "Добавление/удаление K элементов с заданного индекса");
    cout << "Введите индекс и количество (K) элементов для добавления: ";
    cin >> index >> k;
    dAddKFromIndex(dHead, dTail, index, k);
    dPrint(dHead);

    cout << "Введите индекс и количество (K) элементов для удаления: ";
    cin >> index >> k;
    dRemoveKFromIndex(dHead, dTail, index, k);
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
