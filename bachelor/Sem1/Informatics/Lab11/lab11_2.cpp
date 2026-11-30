#include <iostream>
#include <clocale>
using namespace std;

// Структура узла односвязного стека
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

// Добавление в начало
void pushFront(Node*& top, int val)
{
    Node* newNode = createNode(val);
    newNode->next = top;
    top = newNode;
}

// Добавление в конец
void pushBack(Node*& top, int val)
{
    Node* newNode = createNode(val);
    if (!top)
    {
        top = newNode;
        return;
    }
    Node* cur = top;
    while (cur->next)
        cur = cur->next;
    cur->next = newNode;
}

// Добавление по индексу
void insertAt(Node*& top, int index, int val)
{
    if (index <= 0 || !top)
    {
        pushFront(top, val);
        return;
    }
    Node* cur = top;
    for (int i = 0; i < index - 1 && cur->next; i++)
        cur = cur->next;
    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
}

// Вставка перед узлом с заданным значением
void insertBefore(Node*& top, int target, int val)
{
    if (!top)
        return;
    if (top->data == target)
    {
        pushFront(top, val);
        return;
    }
    Node* cur = top;
    while (cur->next && cur->next->data != target)
        cur = cur->next;
    if (cur->next)
    {
        Node* newNode = createNode(val);
        newNode->next = cur->next;
        cur->next = newNode;
    }
}

// Вставка после узла с заданным индексом
void insertAfter(Node* top, int index, int val)
{
    if (index < 0 || !top)
        return;
    Node* cur = top;
    for (int i = 0; i < index && cur; i++)
        cur = cur->next;
    if (!cur)
        return;
    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
}

// Удаление узла по индексу
void removeAt(Node*& top, int index)
{
    if (!top)
        return;
    if (index == 0)
    {
        Node* temp = top;
        top = top->next;
        delete temp;
        return;
    }
    Node* cur = top;
    for (int i = 0; i < index - 1 && cur; i++)
        cur = cur->next;
    if (cur && cur->next)
    {
        Node* temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }
}

// Добавить узлы, начиная с индекса
void addKFromIndex(Node*& top, int index, int k)
{
    for (int i = 0; i < k; i++)
        insertAt(top, index + i, 100 + i);
}

// Удалить узлы, начиная с индекса
void removeKFromIndex(Node*& top, int index, int k)
{
    for (int i = 0; i < k; i++)
        removeAt(top, index);
}

// Сортировка методом вставки
void sortInsertion(Node*& top)
{
    if (!top || !top->next)
        return;
    Node* sorted = nullptr;
    Node* cur = top;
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
    top = sorted;
}

// Вывод стека
void print(Node* top)
{
    cout << "Stack (вершина слева): ";
    if (!top)
    {
        cout << "пусто\n";
        return;
    }
    Node* cur = top;
    while (cur)
    {
        cout << cur->data;
        if (cur->next)
            cout << " -> ";
        cur = cur->next;
    }
    cout << "\n\n";
}

// Удаление всего стека
void clear(Node*& top)
{
    while (top)
    {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Node* top = nullptr;

    int n;
    cout << "Введите количество узлов стека: ";
    cin >> n;
    cout << "Введите узлы стека: ";
    for (int i = 0; i < n; i++)
    {
        int temp;
        cin >> temp;
        pushFront(top, temp);
    }

    cout << "Исходный стек: ";
    print(top);

    int start;
    cout << "Введите значение узла, который будет добавлен в начало: ";
    cin >> start;
    pushFront(top, start);
    print(top);

    int end;
    cout << "Введите значение узла, который будет добавлен в конец: ";
    cin >> end;
    pushBack(top, end);
    print(top);

    int idx, valIdx;
    cout << "Введите индекс, по которому будет добавлен узел: ";
    cin >> idx;
    cout << "\nВведите значение узла: ";
    cin >> valIdx;
    insertAt(top, idx, valIdx);
    cout << "После добавления по индексу:\n";
    print(top);

    int afterIndex, afterValue;
    cout << "Введите индекс узла, после которого будет добавлен ещё один узел: ";
    cin >> afterIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    insertAfter(top, afterIndex, afterValue);
    print(top);

    int beforeIndex, beforeValue;
    cout << "Введите индекс узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    insertAt(top, beforeIndex, beforeValue);
    print(top);

    int s_e;
    int count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    for (int i = 0; i < count_e; i++)
        removeAt(top, s_e);

    print(top);

    int s_p;
    int count_p;
    cout << "Введите индекс узла, после которого будут добавлены ещё несколько узлов: ";
    cin >> s_p;
    cout << "Введите количество узлов, которые будут добавлены: ";
    cin >> count_p;
    for (int i = 0; i < count_p; i++)
    {
        int temp;
        cout << "Введите значение узла, который будет добавлен: ";
        cin >> temp;
        insertAfter(top, s_p, temp);
        s_p++;
    }
    print(top);
    cout << "Стек, отсортированный с помощью метода вставки: ";
    sortInsertion(top);
    print(top);
    clear(top);
    return 0;
}
