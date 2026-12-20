#include <iostream>
#include <clocale>
using namespace std;

// Структура узла односвязного списка
struct SinglyNode
{
    int data;
    SinglyNode* next;
};

// Структура-обёртка для управления односвязным списком
struct SinglyList
{
    SinglyNode* head = nullptr;
};

// Структура узла двусвязного списка
struct DoublyNode
{
    int data;
    DoublyNode* next;
    DoublyNode* prev;
};

// Структура-обёртка для управления двусвязным списком
struct DoublyList
{
    DoublyNode* head = nullptr;
    DoublyNode* tail = nullptr;
};


// ОДНОСВЯЗНЫЙ СПИСОК


// Инициализация пустого односвязного списка
void sInit(SinglyList& list)
{
    list.head = nullptr;
}

// Создание нового узла односвязного списка с заданным значением
SinglyNode* createSinglyNode(int val)
{
    SinglyNode* node = new SinglyNode;
    node->data = val;
    node->next = nullptr;
    return node;
}

// Добавление нового элемента в конец односвязного списка
void sPushBack(SinglyList& list, int val)
{
    SinglyNode* newNode = createSinglyNode(val);
    if (list.head == nullptr)
    {
        list.head = newNode;
        return;
    }
    SinglyNode* cur = list.head;
    while (cur->next)
        cur = cur->next;
    cur->next = newNode;
}

// Добавление нового элемента в начало односвязного списка
void sPushFront(SinglyList& list, int val)
{
    SinglyNode* newNode = createSinglyNode(val);
    newNode->next = list.head;
    list.head = newNode;
}

// Вставка нового элемента в односвязный список по указанному индексу
void sInsertAt(SinglyList& list, int index, int val)
{
    if (index <= 0 || list.head == nullptr)
    {
        sPushFront(list, val);
        return;
    }
    SinglyNode* cur = list.head;
    for (int i = 0; i < index - 1 && cur->next; i++)
        cur = cur->next;
    SinglyNode* newNode = createSinglyNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
}

// Вставка нового элемента ПЕРЕД узлом с заданным значением
void sInsertBefore(SinglyList& list, int target, int val)
{
    if (!list.head)
        return;
    if (list.head->data == target)
    {
        sPushFront(list, val);
        return;
    }
    SinglyNode* cur = list.head;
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

// Вставка нового элемента ПОСЛЕ узла с заданным значением
void sInsertAfter(SinglyList& list, int target, int val)
{
    SinglyNode* cur = list.head;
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

// Удаление элемента из односвязного списка по указанному индексу
void sRemoveAt(SinglyList& list, int index)
{
    if (!list.head || index < 0)
        return;
    if (index == 0)
    {
        SinglyNode* temp = list.head;
        list.head = list.head->next;
        delete temp;
        return;
    }
    SinglyNode* cur = list.head;
    for (int i = 0; i < index - 1 && cur; i++)
        cur = cur->next;
    if (cur && cur->next)
    {
        SinglyNode* temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }
}

// Удаление первого найденного элемента с заданным значением
void sRemoveByValue(SinglyList& list, int target)
{
    if (!list.head)
    {
        cout << "Список пуст!\n";
        return;
    }
    if (list.head->data == target)
    {
        SinglyNode* temp = list.head;
        list.head = list.head->next;
        delete temp;
        return;
    }
    SinglyNode* cur = list.head;
    while (cur->next && cur->next->data != target)
        cur = cur->next;
    if (cur->next)
    {
        SinglyNode* temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }
    else
    {
        cout << "Элемент " << target << " не найден!\n";
    }
}

// Добавление K элементов с клавиатуры, начиная с указанного индекса
void sAddKFromIndex(SinglyList& list, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Введите значение " << i + 1 << "-го добавляемого элемента: ";
        cin >> val;
        sInsertAt(list, index + i, val);
    }
}

// Удаление K элементов подряд, начиная с указанного индекса
void sRemoveKFromIndex(SinglyList& list, int index, int k)
{
    for (int i = 0; i < k; i++)
        sRemoveAt(list, index);
}

// Вывод текущего состояния отсортированной части односвязного списка на конкретном шаге
void sPrintSortedPart(SinglyNode* start, int step)
{
    cout << "шаг " << step << ": отсортированная часть -> ";
    while (start)
    {
        cout << start->data << " ";
        start = start->next;
    }
    cout << "\n";
}

// Сортировка односвязного списка методом вставки (по возрастанию) с пошаговым выводом
void sSortInsertion(SinglyList& list)
{
    if (!list.head)
        return;

    int step = 1;
    SinglyNode* sorted = list.head;
    SinglyNode* cur = list.head->next;
    sorted->next = nullptr;

    sPrintSortedPart(sorted, step++);

    while (cur)
    {
        SinglyNode* next = cur->next;
        if (sorted->data >= cur->data)
        {
            sPrintSortedPart(sorted, step++);
            cur->next = sorted;
            sorted = cur;
            sPrintSortedPart(sorted, step++);
        }
        else
        {
            SinglyNode* tmp = sorted;
            while (tmp->next && tmp->next->data < cur->data)
            {
                sPrintSortedPart(tmp->next, step++);
                tmp = tmp->next;
            }
            if (tmp->next)
                sPrintSortedPart(tmp->next, step++);

            cur->next = tmp->next;
            tmp->next = cur;
            sPrintSortedPart(cur, step++);
        }
        cur = next;
    }
    list.head = sorted;
}

// Вывод всех элементов односвязного списка на экран
void sPrint(const SinglyList& list)
{
    SinglyNode* cur = list.head;
    cout << "Singly: ";
    while (cur)
    {
        cout << cur->data << " -> ";
        cur = cur->next;
    }
    cout << "nullptr\n";
}

// Полная очистка односвязного списка и освобождение выделенной памяти
void sClear(SinglyList& list)
{
    while (list.head)
    {
        SinglyNode* temp = list.head;
        list.head = list.head->next;
        delete temp;
    }
}


// ДВУСВЯЗНЫЙ СПИСОК


// Инициализация пустого двусвязного списка
void dInit(DoublyList& list)
{
    list.head = nullptr;
    list.tail = nullptr;
}

// Создание нового узла двусвязного списка с заданным значением
DoublyNode* createDoublyNode(int val)
{
    DoublyNode* node = new DoublyNode;
    node->data = val;
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

// Добавление нового элемента в конец двусвязного списка
void dPushBack(DoublyList& list, int val)
{
    DoublyNode* newNode = createDoublyNode(val);
    if (!list.head)
    {
        list.head = list.tail = newNode;
        return;
    }
    list.tail->next = newNode;
    newNode->prev = list.tail;
    list.tail = newNode;
}

// Добавление нового элемента в начало двусвязного списка
void dPushFront(DoublyList& list, int val)
{
    DoublyNode* newNode = createDoublyNode(val);
    if (!list.head)
    {
        list.head = list.tail = newNode;
        return;
    }
    newNode->next = list.head;
    list.head->prev = newNode;
    list.head = newNode;
}

// Вставка нового элемента в двусвязный список по указанному индексу
void dInsertAt(DoublyList& list, int index, int val)
{
    if (index <= 0 || !list.head)
    {
        dPushFront(list, val);
        return;
    }
    DoublyNode* cur = list.head;
    for (int i = 0; i < index && cur; i++)
        cur = cur->next;
    if (!cur)
    {
        dPushBack(list, val);
        return;
    }
    DoublyNode* newNode = createDoublyNode(val);
    newNode->prev = cur->prev;
    newNode->next = cur;
    if (cur->prev)
        cur->prev->next = newNode;
    cur->prev = newNode;
}

// Вставка нового элемента ПЕРЕД узлом с заданным значением
void dInsertBefore(DoublyList& list, int target, int val)
{
    DoublyNode* cur = list.head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur)
    {
        cout << "Элемент " << target << " не найден!\n";
        return;
    }
    if (cur == list.head)
    {
        dPushFront(list, val);
        return;
    }
    DoublyNode* newNode = createDoublyNode(val);
    newNode->prev = cur->prev;
    newNode->next = cur;
    cur->prev->next = newNode;
    cur->prev = newNode;
}

// Вставка нового элемента ПОСЛЕ узла с заданным значением
void dInsertAfter(DoublyList& list, int target, int val)
{
    DoublyNode* cur = list.head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur)
    {
        cout << "Элемент " << target << " не найден!\n";
        return;
    }
    if (cur == list.tail)
    {
        dPushBack(list, val);
        return;
    }
    DoublyNode* newNode = createDoublyNode(val);
    newNode->next = cur->next;
    newNode->prev = cur;
    cur->next->prev = newNode;
    cur->next = newNode;
}

// Удаление элемента из двусвязного списка по указанному индексу
void dRemoveAt(DoublyList& list, int index)
{
    if (index < 0)
        return;
    DoublyNode* cur = list.head;
    for (int i = 0; i < index && cur; i++)
        cur = cur->next;
    if (!cur)
        return;
    if (cur == list.head)
    {
        list.head = cur->next;
        if (list.head)
            list.head->prev = nullptr;
        else
            list.tail = nullptr;
    }
    else if (cur == list.tail)
    {
        list.tail = cur->prev;
        list.tail->next = nullptr;
    }
    else
    {
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
    }
    delete cur;
}

// Удаление первого найденного элемента с заданным значением
void dRemoveByValue(DoublyList& list, int target)
{
    DoublyNode* cur = list.head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur)
    {
        cout << "Элемент " << target << " не найден!\n";
        return;
    }
    if (cur == list.head)
    {
        list.head = cur->next;
        if (list.head)
            list.head->prev = nullptr;
        else
            list.tail = nullptr;
    }
    else if (cur == list.tail)
    {
        list.tail = cur->prev;
        list.tail->next = nullptr;
    }
    else
    {
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
    }
    delete cur;
}

// Добавление K элементов с клавиатуры, начиная с указанного индекса
void dAddKFromIndex(DoublyList& list, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Введите значение " << i + 1 << "-го добавляемого элемента: ";
        cin >> val;
        dInsertAt(list, index + i, val);
    }
}

// Удаление K элементов подряд, начиная с указанного индекса
void dRemoveKFromIndex(DoublyList& list, int index, int k)
{
    for (int i = 0; i < k; i++)
        dRemoveAt(list, index);
}

// Вывод текущего состояния отсортированной части двусвязного списка на конкретном шаге
void dPrintSortedPart(DoublyNode* start, int step)
{
    cout << "шаг " << step << ": отсортированная часть -> ";
    while (start)
    {
        cout << start->data << " ";
        start = start->next;
    }
    cout << "\n";
}

// Сортировка двусвязного списка методом вставки (по возрастанию) с пошаговым выводом
void dSortInsertion(DoublyList& list)
{
    if (!list.head)
        return;

    int step = 1;
    DoublyNode* sorted = list.head;
    DoublyNode* cur = list.head->next;
    sorted->next = nullptr;
    sorted->prev = nullptr;

    dPrintSortedPart(sorted, step++);

    while (cur)
    {
        DoublyNode* next = cur->next;
        if (sorted->data >= cur->data)
        {
            dPrintSortedPart(sorted, step++);
            cur->next = sorted;
            cur->prev = nullptr;
            sorted->prev = cur;
            sorted = cur;
            dPrintSortedPart(sorted, step++);
        }
        else
        {
            DoublyNode* tmp = sorted;
            while (tmp->next && tmp->next->data < cur->data)
            {
                dPrintSortedPart(tmp->next, step++);
                tmp = tmp->next;
            }
            if (tmp->next)
                dPrintSortedPart(tmp->next, step++);

            cur->next = tmp->next;
            cur->prev = tmp;
            if (tmp->next)
                tmp->next->prev = cur;
            tmp->next = cur;
            dPrintSortedPart(cur, step++);
        }
        cur = next;
    }
    list.head = sorted;
    DoublyNode* t = list.head;
    while (t && t->next)
        t = t->next;
    list.tail = t;
}

// Вывод всех элементов двусвязного списка на экран (от начала к концу)
void dPrint(const DoublyList& list)
{
    DoublyNode* cur = list.head;
    cout << "Doubly: nullptr";
    while (cur)
    {
        cout << " <- " << cur->data << " -> ";
        cur = cur->next;
    }
    cout << "nullptr\n";
}

// Полная очистка двусвязного списка и освобождение выделенной памяти
void dClear(DoublyList& list)
{
    while (list.head)
    {
        DoublyNode* temp = list.head;
        list.head = list.head->next;
        delete temp;
    }
    list.tail = nullptr;
}

// Вывод форматированного заголовка для текущего задания
void taskHeader(const char* label, const char* description)
{
    cout << "\n--- " << label << ": " << description << " ---\n";
}

// Главная функция: последовательная демонстрация всех операций над списками
int main()
{
    setlocale(LC_ALL, ".UTF8");
    int n, val, index, target, k;

    cout << "-------------------------------------------\n";
    cout << "             ОДНОСВЯЗНЫЙ СПИСОК              \n";
    cout << "-------------------------------------------\n";

    SinglyList sList;
    sInit(sList);

    taskHeader("Задание 1", "Создание односвязного списка");
    cout << "Введите количество начальных элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cout << "Элемент [" << i << "]: ";
        cin >> val;
        sPushBack(sList, val);
    }
    sPrint(sList);

    taskHeader("Задание 2", "Добавление в начало, конец и по индексу");
    cout << "Введите число для добавления в начало: ";
    cin >> val;
    sPushFront(sList, val);
    sPrint(sList);

    cout << "Введите число для добавления в конец: ";
    cin >> val;
    sPushBack(sList, val);
    sPrint(sList);

    cout << "Введите индекс и число для вставки (через пробел): ";
    cin >> index >> val;
    sInsertAt(sList, index, val);
    sPrint(sList);

    taskHeader("Задание 3", "Добавление перед/после заданного элемента");
    cout << "Введите элемент, ПЕРЕД которым вставить, и новое значение: ";
    cin >> target >> val;
    sInsertBefore(sList, target, val);
    sPrint(sList);

    cout << "Введите элемент, ПОСЛЕ которого вставить, и новое значение: ";
    cin >> target >> val;
    sInsertAfter(sList, target, val);
    sPrint(sList);

    taskHeader("Задание 4", "Добавление/удаление K элементов с заданного индекса");
    cout << "Введите индекс и количество (K) элементов для добавления: ";
    cin >> index >> k;
    sAddKFromIndex(sList, index, k);
    sPrint(sList);

    cout << "Введите индекс и количество (K) элементов для удаления: ";
    cin >> index >> k;
    sRemoveKFromIndex(sList, index, k);
    sPrint(sList);

    taskHeader("Задание 5", "Удаление элемента по значению и по индексу");
    cout << "Введите значение элемента для удаления: ";
    cin >> target;
    sRemoveByValue(sList, target);
    sPrint(sList);

    cout << "Введите индекс элемента для удаления: ";
    cin >> index;
    sRemoveAt(sList, index);
    sPrint(sList);

    taskHeader("Задание 6", "Сортировка методом вставки (по возрастанию)");
    cout << "До сортировки:\n";
    sPrint(sList);
    sSortInsertion(sList);
    cout << "После сортировки:\n";
    sPrint(sList);

    taskHeader("Задание 7", "Удаление списка");
    sClear(sList);
    cout << "Список очищен. head = " << (sList.head == nullptr ? "nullptr" : "не nullptr") << "\n";

    cout << "\n-------------------------------------------\n";
    cout << "              ДВУСВЯЗНЫЙ СПИСОК              \n";
    cout << "-------------------------------------------\n";

    DoublyList dList;
    dInit(dList);

    taskHeader("Задание 1", "Создание двусвязного списка");
    cout << "Введите количество начальных элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cout << "Элемент [" << i << "]: ";
        cin >> val;
        dPushBack(dList, val);
    }
    dPrint(dList);

    taskHeader("Задание 2", "Добавление в начало, конец и по индексу");
    cout << "Введите число для добавления в начало: ";
    cin >> val;
    dPushFront(dList, val);
    dPrint(dList);

    cout << "Введите число для добавления в конец: ";
    cin >> val;
    dPushBack(dList, val);
    dPrint(dList);

    cout << "Введите индекс и число для вставки (через пробел): ";
    cin >> index >> val;
    dInsertAt(dList, index, val);
    dPrint(dList);

    taskHeader("Задание 3", "Добавление перед/после заданного элемента");
    cout << "Введите элемент, ПЕРЕД которым вставить, и новое значение: ";
    cin >> target >> val;
    dInsertBefore(dList, target, val);
    dPrint(dList);

    cout << "Введите элемент, ПОСЛЕ которого вставить, и новое значение: ";
    cin >> target >> val;
    dInsertAfter(dList, target, val);
    dPrint(dList);

    taskHeader("Задание 4", "Добавление/удаление K элементов с заданного индекса");
    cout << "Введите индекс и количество (K) элементов для добавления: ";
    cin >> index >> k;
    dAddKFromIndex(dList, index, k);
    dPrint(dList);

    cout << "Введите индекс и количество (K) элементов для удаления: ";
    cin >> index >> k;
    dRemoveKFromIndex(dList, index, k);
    dPrint(dList);

    taskHeader("Задание 5", "Удаление элемента по значению и по индексу");
    cout << "Введите значение элемента для удаления: ";
    cin >> target;
    dRemoveByValue(dList, target);
    dPrint(dList);

    cout << "Введите индекс элемента для удаления: ";
    cin >> index;
    dRemoveAt(dList, index);
    dPrint(dList);

    taskHeader("Задание 6", "Сортировка методом вставки (по возрастанию)");
    cout << "До сортировки:\n";
    dPrint(dList);
    dSortInsertion(dList);
    cout << "После сортировки:\n";
    dPrint(dList);

    taskHeader("Задание 7", "Удаление списка");
    dClear(dList);
    cout << "Список очищен. head = " << (dList.head == nullptr ? "nullptr" : "не nullptr") << "\n";

    return 0;
}
