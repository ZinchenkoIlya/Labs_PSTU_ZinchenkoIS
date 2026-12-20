#include <iostream>
#include <clocale>
using namespace std;

// Структура узла односвязного стека
struct Node
{
    int data;
    Node* next;
};

// Структура стека
struct Stack
{
    Node* top = nullptr;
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

// Создание (инициализация) стека
Stack createStack()
{
    Stack s;
    s.top = nullptr;
    s.size = 0;
    return s;
}

// Проверка стека на пустоту
bool isEmpty(const Stack& s)
{
    return s.top == nullptr;
}

// Добавление в начало (вершину)
void pushFront(Stack& s, int val)
{
    Node* newNode = createNode(val);
    newNode->next = s.top;
    s.top = newNode;
    s.size++;
}

// Добавление в конец (дно)
void pushBack(Stack& s, int val)
{
    Node* newNode = createNode(val);
    if (!s.top)
    {
        s.top = newNode;
        s.size++;
        return;
    }
    Node* cur = s.top;
    while (cur->next)
        cur = cur->next;
    cur->next = newNode;
    s.size++;
}

// Добавление по индексу
void insertAt(Stack& s, int index, int val)
{
    if (index <= 0 || !s.top)
    {
        pushFront(s, val);
        return;
    }
    Node* cur = s.top;
    for (int i = 0; i < index - 1 && cur->next; i++)
        cur = cur->next;
    Node* newNode = createNode(val);
    newNode->next = cur->next;
    cur->next = newNode;
    s.size++;
}

// Вставка ПОСЛЕ узла с заданным значением
void insertAfterValue(Stack& s, int target, int val)
{
    Node* cur = s.top;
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
    s.size++;
}

// Вставка ПЕРЕД узлом с заданным значением
void insertBeforeValue(Stack& s, int target, int val)
{
    if (!s.top)
    {
        cout << "Стек пуст!\n";
        return;
    }
    if (s.top->data == target)
    {
        pushFront(s, val);
        return;
    }

    Node* cur = s.top;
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
    s.size++;
}

// Удаление узла по индексу
void removeAt(Stack& s, int index)
{
    if (!s.top || index < 0)
        return;
    if (index == 0)
    {
        Node* temp = s.top;
        s.top = s.top->next;
        delete temp;
        s.size--;
        return;
    }
    Node* cur = s.top;
    for (int i = 0; i < index - 1 && cur; i++)
        cur = cur->next;
    if (cur && cur->next)
    {
        Node* temp = cur->next;
        cur->next = temp->next;
        delete temp;
        s.size--;
    }
}

// Удаление первого найденного элемента с заданным значением
void removeByValue(Stack& s, int target)
{
    if (!s.top)
    {
        cout << "Стек пуст!\n";
        return;
    }
    if (s.top->data == target)
    {
        Node* temp = s.top;
        s.top = s.top->next;
        delete temp;
        s.size--;
        return;
    }
    Node* cur = s.top;
    while (cur->next && cur->next->data != target)
        cur = cur->next;
    if (cur->next)
    {
        Node* temp = cur->next;
        cur->next = temp->next;
        delete temp;
        s.size--;
    }
    else
    {
        cout << "Элемент со значением " << target << " не найден!\n";
    }
}

// Добавить K элементов, начиная с заданного индекса
void addKFromIndex(Stack& s, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Введите значение элемента " << i + 1 << ": ";
        cin >> val;
        insertAt(s, index + i, val);
    }
}

// Удалить K элементов, начиная с заданного индекса
void removeKFromIndex(Stack& s, int index, int k)
{
    for (int i = 0; i < k; i++)
        removeAt(s, index);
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

// Сортировка методом вставки с пошаговым выводом
void sortInsertion(Stack& s)
{
    if (!s.top)
        return;

    int step = 1;
    Node* sorted = s.top;
    Node* cur = s.top->next;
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
    s.top = sorted;
}

// Вывод стека
void print(const Stack& s)
{
    cout << "Stack (вершина слева, размер " << s.size << "): ";
    if (!s.top)
    {
        cout << "пусто\n\n";
        return;
    }
    Node* cur = s.top;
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
void clear(Stack& s)
{
    while (s.top)
    {
        Node* temp = s.top;
        s.top = s.top->next;
        delete temp;
    }
    s.size = 0;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Stack stack = createStack();

    int n;
    cout << "Введите количество узлов стека: ";
    cin >> n;
    cout << "Введите узлы стека: ";
    for (int i = 0; i < n; i++)
    {
        int temp;
        cin >> temp;
        pushFront(stack, temp);
    }

    cout << "Исходный стек:\n";
    print(stack);

    // 1. Добавление в начало, конец, по индексу, после и перед значением
    int start;
    cout << "Введите значение узла, который будет добавлен в начало: ";
    cin >> start;
    pushFront(stack, start);
    print(stack);

    int end;
    cout << "Введите значение узла, который будет добавлен в конец: ";
    cin >> end;
    pushBack(stack, end);
    print(stack);

    int idx, valIdx;
    cout << "Введите индекс, по которому будет добавлен узел: ";
    cin >> idx;
    cout << "Введите значение узла: ";
    cin >> valIdx;
    insertAt(stack, idx, valIdx);
    cout << "После добавления по индексу:\n";
    print(stack);

    int afterTarget, afterValue;
    cout << "Введите значение узла, ПОСЛЕ которого будет добавлен новый узел: ";
    cin >> afterTarget;
    cout << "Введите значение нового узла: ";
    cin >> afterValue;
    insertAfterValue(stack, afterTarget, afterValue);
    print(stack);

    int beforeTarget, beforeValue;
    cout << "Введите значение узла, ПЕРЕД которым будет добавлен новый узел: ";
    cin >> beforeTarget;
    cout << "Введите значение нового узла: ";
    cin >> beforeValue;
    insertBeforeValue(stack, beforeTarget, beforeValue);
    print(stack);

    // 2. Удаление элемента с заданным значением и по заданному индексу
    int remVal;
    cout << "Введите значение узла для удаления: ";
    cin >> remVal;
    removeByValue(stack, remVal);
    print(stack);

    int remSingleIdx;
    cout << "Введите индекс узла для удаления: ";
    cin >> remSingleIdx;
    removeAt(stack, remSingleIdx);
    print(stack);

    // 3. Добавление и удаление K элементов, начиная с заданного индекса
    int addIdx, kAdd;
    cout << "Введите индекс, начиная с которого будут добавлены K элементов: ";
    cin >> addIdx;
    cout << "Введите количество K элементов для добавления: ";
    cin >> kAdd;
    addKFromIndex(stack, addIdx, kAdd);
    print(stack);

    int remIdx, kRem;
    cout << "Введите индекс, начиная с которого будут удалены K элементов: ";
    cin >> remIdx;
    cout << "Введите количество K элементов для удаления: ";
    cin >> kRem;
    removeKFromIndex(stack, remIdx, kRem);
    print(stack);

    // 4. Сортировка методом вставки с поэтапным выводом
    cout << "Сортировка стека методом вставки:\n";
    sortInsertion(stack);
    cout << "\nОтсортированный стек:\n";
    print(stack);

    clear(stack);
    return 0;
}
