#include <iostream>
#include <clocale>
using namespace std;

// Структура узла односвязной очереди
struct Node
{
    int data;
    Node* next;
};

// Структура очереди
struct Queue
{
    Node* head = nullptr; // начало очереди
    Node* tail = nullptr; // конец очереди
    int size = 0;
};

// Создание нового узла
Node* createNode(int val)
{
    Node* node = new Node;
    node->data = val;
    node->next = nullptr;
    return node;
}

// Создание (инициализация) очереди
Queue createQueue()
{
    Queue q;
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
    return q;
}

// Проверка очереди на пустоту
bool isEmpty(const Queue& q)
{
    return q.head == nullptr;
}

// Добавление в конец очереди
void pushBack(Queue& q, int val)
{
    Node* newNode = createNode(val);
    if (!q.head)
    {
        q.head = q.tail = newNode;
        q.size++;
        return;
    }
    q.tail->next = newNode;
    q.tail = newNode;
    q.size++;
}

// Извлечение из начала очереди
void popFront(Queue& q, int& outVal)
{
    if (!q.head) return;
    outVal = q.head->data;
    Node* temp = q.head;
    q.head = q.head->next;
    if (!q.head) q.tail = nullptr;
    delete temp;
    q.size--;
}

// Добавление узла в начало
void pushFront(Queue& q, int val)
{
    if (!q.head)
    {
        pushBack(q, val);
        return;
    }

    pushBack(q, val);
    int count = q.size;

    for (int i = 0; i < count - 1; i++)
    {
        int tempVal;
        popFront(q, tempVal);
        pushBack(q, tempVal);
    }
}

// Добавление по индексу
void insertAt(Queue& q, int index, int val)
{
    if (index <= 0 || !q.head)
    {
        pushFront(q, val);
        return;
    }
    Node* cur = q.head;
    for (int i = 0; i < index - 1 && cur->next; i++)
        cur = cur->next;
    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
    if (newNode->next == nullptr)
        q.tail = newNode;
    q.size++;
}

// Вставка ПОСЛЕ узла с заданным значением
void insertAfterValue(Queue& q, int target, int val)
{
    Node* cur = q.head;
    while (cur && cur->data != target)
        cur = cur->next;

    if (!cur)
    {
        cout << "Элемент со значением " << target << " не найден!\n";
        return;
    }

    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
    if (newNode->next == nullptr)
        q.tail = newNode;
    q.size++;
}

// Вставка ПЕРЕД узлом с заданным значением
void insertBeforeValue(Queue& q, int target, int val)
{
    if (!q.head)
    {
        cout << "Очередь пуста!\n";
        return;
    }
    if (q.head->data == target)
    {
        pushFront(q, val);
        return;
    }

    Node* cur = q.head;
    while (cur->next && cur->next->data != target)
        cur = cur->next;

    if (!cur->next)
    {
        cout << "Элемент со значением " << target << " не найден!\n";
        return;
    }

    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
    q.size++;
}

// Удаление узла по индексу
void removeAt(Queue& q, int index)
{
    if (!q.head || index < 0)
        return;
    if (index == 0)
    {
        int dummy;
        popFront(q, dummy);
        return;
    }
    Node* cur = q.head;
    for (int i = 0; i < index - 1 && cur; i++)
        cur = cur->next;
    if (cur && cur->next)
    {
        Node* temp = cur->next;
        cur->next = temp->next;
        if (temp == q.tail)
            q.tail = cur;
        delete temp;
        q.size--;
    }
}

// Удаление первого найденного элемента с заданным значением
void removeByValue(Queue& q, int target)
{
    if (!q.head)
    {
        cout << "Очередь пуста!\n";
        return;
    }
    if (q.head->data == target)
    {
        int dummy;
        popFront(q, dummy);
        return;
    }
    Node* cur = q.head;
    while (cur->next && cur->next->data != target)
        cur = cur->next;
    if (cur->next)
    {
        Node* temp = cur->next;
        cur->next = temp->next;
        if (temp == q.tail)
            q.tail = cur;
        delete temp;
        q.size--;
    }
    else
    {
        cout << "Элемент со значением " << target << " не найден!\n";
    }
}

// Добавление K элементов, начиная с заданного индекса
void addKFromIndex(Queue& q, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Введите значение элемента " << i + 1 << ": ";
        cin >> val;
        insertAt(q, index + i, val);
    }
}

// Удаление K элементов, начиная с заданного индекса
void removeKFromIndex(Queue& q, int index, int k)
{
    for (int i = 0; i < k; i++)
        removeAt(q, index);
}

// Вспомогательная функция вывода отсортированной части
void printSortedList(Node* sorted, int step)
{
    cout << "шаг " << step << ": ";
    while (sorted)
    {
        cout << sorted->data << " ";
        sorted = sorted->next;
    }
    cout << "\n";
}

// Сортировка методом вставки с пошаговым выводом (по возрастанию)
void sortInsertion(Queue& q)
{
    if (!q.head)
        return;

    int step = 1;
    Node* sorted = q.head;
    Node* cur = q.head->next;
    sorted->next = nullptr;

    printSortedList(sorted, step++);

    while (cur)
    {
        Node* next = cur->next;

        if (sorted->data >= cur->data)
        {
            cur->next = sorted;
            sorted = cur;
            printSortedList(sorted, step++);
        }
        else
        {
            Node* tmp = sorted;
            while (tmp->next && tmp->next->data < cur->data)
            {
                printSortedList(sorted, step++);
                tmp = tmp->next;
            }

            cur->next = tmp->next;
            tmp->next = cur;
            printSortedList(sorted, step++);
        }

        cur = next;
    }

    q.head = sorted;
    // восстанавливаем tail
    q.tail = q.head;
    while (q.tail && q.tail->next)
        q.tail = q.tail->next;
}

// Вывод очереди
void print(const Queue& q)
{
    cout << "Queue (начало слева, конец справа, размер " << q.size << "): ";
    if (!q.head)
    {
        cout << "пусто\n\n";
        return;
    }
    Node* cur = q.head;
    while (cur)
    {
        cout << cur->data;
        if (cur->next)
            cout << " -> ";
        cur = cur->next;
    }
    cout << "\n\n";
}

// Удаление всей очереди
void clear(Queue& q)
{
    while (q.head)
    {
        Node* temp = q.head;
        q.head = q.head->next;
        delete temp;
    }
    q.tail = nullptr;
    q.size = 0;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Queue queue = createQueue();

    int n;
    cout << "Введите количество узлов очереди: ";
    cin >> n;
    if (n < 0) n = 0;

    cout << "Введите узлы очереди: ";
    for (int i = 0; i < n; i++)
    {
        int temp;
        cin >> temp;
        pushBack(queue, temp);
    }

    cout << "Исходная очередь:\n";
    print(queue);

    // 1. Добавление в начало, конец, по индексу, после и перед значением
    int start;
    cout << "Введите значение узла, который будет добавлен в начало: ";
    cin >> start;
    pushFront(queue, start);
    print(queue);

    int end;
    cout << "Введите значение узла, который будет добавлен в конец: ";
    cin >> end;
    pushBack(queue, end);
    print(queue);

    int idx, valIdx;
    cout << "Введите индекс, по которому будет добавлен узел: ";
    cin >> idx;
    cout << "Введите значение узла: ";
    cin >> valIdx;
    insertAt(queue, idx, valIdx);
    cout << "После добавления по индексу:\n";
    print(queue);

    int afterTarget, valAfterTarget;
    cout << "Введите значение узла, ПОСЛЕ которого будет добавлен новый узел: ";
    cin >> afterTarget;
    cout << "Введите значение нового узла: ";
    cin >> valAfterTarget;
    insertAfterValue(queue, afterTarget, valAfterTarget);
    print(queue);

    int beforeTarget, valBeforeTarget;
    cout << "Введите значение узла, ПЕРЕД которым будет добавлен новый узел: ";
    cin >> beforeTarget;
    cout << "Введите значение нового узла: ";
    cin >> valBeforeTarget;
    insertBeforeValue(queue, beforeTarget, valBeforeTarget);
    print(queue);

    // 2. Удаление элемента с заданным значением и по заданному индексу
    int remVal;
    cout << "Введите значение узла для удаления: ";
    cin >> remVal;
    removeByValue(queue, remVal);
    print(queue);

    int remSingleIdx;
    cout << "Введите индекс узла для удаления: ";
    cin >> remSingleIdx;
    removeAt(queue, remSingleIdx);
    print(queue);

    // 3. Добавление и удаление K элементов, начиная с заданного индекса
    int addIdx, kAdd;
    cout << "Введите индекс, начиная с которого будут добавлены K элементов: ";
    cin >> addIdx;
    cout << "Введите количество K элементов для добавления: ";
    cin >> kAdd;
    addKFromIndex(queue, addIdx, kAdd);
    print(queue);

    int remIdx, kRem;
    cout << "Введите индекс, начиная с которого будут удалены K элементов: ";
    cin >> remIdx;
    cout << "Введите количество K элементов для удаления: ";
    cin >> kRem;
    removeKFromIndex(queue, remIdx, kRem);
    print(queue);

    // 4. Сортировка методом вставки с поэтапным выводом
    cout << "Очередь, отсортированная методом вставки:\n";
    sortInsertion(queue);
    cout << "\nИтоговая очередь:\n";
    print(queue);

    clear(queue);
    return 0;
}
