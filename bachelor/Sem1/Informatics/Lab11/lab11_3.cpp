#include <iostream>
#include <clocale>
using namespace std;

// Структура узла односвязной очереди
struct Node
{
    int data;
    Node* next;
};

// Создание нового узла
Node* createNode(int val)
{
    Node* node = new Node;
    node->data = val;
    node->next = nullptr;
    return node;
}

// Добавление в конец очереди
void pushBack(Node*& head, Node*& tail, int val)
{
    Node* newNode = createNode(val);
    if (!head)
    {
        head = tail = newNode;
        return;
    }
    tail->next = newNode;
    tail = newNode;
}

void popFront(Node*& head, Node*& tail, int& outVal)
{
    if (!head) return;
    outVal = head->data;
    Node* temp = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete temp;
}

// Добавление узла в начало 
void pushFront(Node*& head, Node*& tail, int val)
{
    if (!head)
    {
        pushBack(head, tail, val);
        return;
    }

    pushBack(head, tail, val);
    int size = 0;
    Node* cur = head;
    while (cur) { size++; cur = cur->next; }

    for (int i = 0; i < size - 1; i++)
    {
        int tempVal;
        popFront(head, tail, tempVal); 
        pushBack(head, tail, tempVal); 
    }
}

// Добавление по индексу
void insertAt(Node*& head, Node*& tail, int index, int val)
{
    if (index <= 0 || !head)
    {
        pushFront(head, tail, val);
        return;
    }
    Node* cur = head;
    for (int i = 0; i < index - 1 && cur->next; i++)
        cur = cur->next;
    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
    if (newNode->next == nullptr)
        tail = newNode;
}

// Вставка после узла с заданным индексом
void insertAfter(Node*& head, Node*& tail, int index, int val)
{
    if (index < 0 || !head)
        return;
    Node* cur = head;
    for (int i = 0; i < index && cur; i++)
        cur = cur->next;
    if (!cur)
        return;
    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
    if (newNode->next == nullptr)
        tail = newNode;
}

// Удаление узла по индексу
void removeAt(Node*& head, Node*& tail, int index)
{
    if (!head)
        return;
    if (index <= 0)
    {
        int dummy;
        popFront(head, tail, dummy);
        return;
    }
    Node* cur = head;
    for (int i = 0; i < index - 1 && cur; i++)
        cur = cur->next;
    if (cur && cur->next)
    {
        Node* temp = cur->next;
        cur->next = temp->next;
        if (temp == tail)
            tail = cur;
        delete temp;
    }
}

// Сортировка методом вставки (по возрастанию)
void sortInsertion(Node*& head, Node*& tail)
{
    if (!head || !head->next)
        return;
    Node* sorted = nullptr;
    Node* cur = head;
    while (cur)
    {
        Node* next = cur->next;
        if (!sorted || sorted->data >= cur->data)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            Node* tmp = sorted;
            while (tmp->next && tmp->next->data < cur->data)
                tmp = tmp->next;
            cur->next = tmp->next;
            tmp->next = cur;
        }
        cur = next;
    }
    head = sorted;
    // восстанавливаем tail
    tail = head;
    while (tail && tail->next)
        tail = tail->next;
}

// Вывод очереди
void print(Node* head)
{
    cout << "Queue (начало слева, конец справа): ";
    if (!head)
    {
        cout << "пусто\n\n";
        return;
    }
    Node* cur = head;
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
void clear(Node*& head, Node*& tail)
{
    while (head)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Node* head = nullptr; // начало очереди
    Node* tail = nullptr; // конец очереди

    int n;
    cout << "Введите количество узлов очереди: ";
    cin >> n;
    if (n < 0) n = 0;

    cout << "Введите узлы очереди: ";
    for (int i = 0; i < n; i++)
    {
        int temp;
        cin >> temp;
        pushBack(head, tail, temp);
    }

    cout << "Исходная очередь:\n";
    print(head);

    int start;
    cout << "Введите значение узла, который будет добавлен в начало: ";
    cin >> start;
    pushFront(head, tail, start);
    print(head);

    int end;
    cout << "Введите значение узла, который будет добавлен в конец: ";
    cin >> end;
    pushBack(head, tail, end);
    print(head);

    int idx, valIdx;
    cout << "Введите индекс, по которому будет добавлен узел: ";
    cin >> idx;
    cout << "Введите значение узла: ";
    cin >> valIdx;
    insertAt(head, tail, idx, valIdx);
    cout << "После добавления по индексу:\n";
    print(head);

    int afterIndex, afterValue;
    cout << "Введите индекс узла, после которого будет добавлен ещё один узел: ";
    cin >> afterIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    insertAfter(head, tail, afterIndex, afterValue);
    print(head);

    int beforeIndex, beforeValue;
    cout << "Введите индекс узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    insertAt(head, tail, beforeIndex, beforeValue);
    print(head);

    int s_e, count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    for (int i = 0; i < count_e; i++)
        removeAt(head, tail, s_e);

    print(head);

    int s_p, count_p;
    cout << "Введите индекс узла, после которого будут добавлены ещё несколько узлов: ";
    cin >> s_p;
    cout << "Введите количество узлов, которые будут добавлены: ";
    cin >> count_p;
    for (int i = 0; i < count_p; i++)
    {
        int temp;
        cout << "Введите значение узла, который будет добавлен: ";
        cin >> temp;
        insertAfter(head, tail, s_p, temp);
        s_p++;
    }
    print(head);

    cout << "Очередь, отсортированная методом вставки:\n";
    sortInsertion(head, tail);
    print(head);

    clear(head, tail);
    return 0;
}
