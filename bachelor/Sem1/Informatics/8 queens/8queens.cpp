#include <iostream>

using namespace std;

const int BOARD_SIZE = 8;        // размер доски
int board[BOARD_SIZE][BOARD_SIZE]{}; // шахматная доска
int solutionCount = 0;           // счётчик найденных решений

// Вывод текущей расстановки
void showBoard()
{
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
            cout << (board[row][col] ? "| " : "_ ");
        cout << '\n';
    }
}

// Проверка, можно ли поставить ферзя в клетку
bool isSafe(int row, int col)
{
    // Проверка столбца вверх
    for (int i = 0; i < row; i++)
        if (board[i][col])
            return false;

    // Проверка диагонали вверх-влево
    for (int i = 1; row - i >= 0 && col - i >= 0; i++)
        if (board[row - i][col - i])
            return false;

    // Проверка диагонали вверх-вправо
    for (int i = 1; row - i >= 0 && col + i < BOARD_SIZE; i++)
        if (board[row - i][col + i])
            return false;

    return true;
}
// Поиск всех расстановок
void solve(int row)
{
    if (row == BOARD_SIZE)
    {
        cout << "Расстановка №" << ++solutionCount << endl << endl;
        showBoard();
        cout << endl;
        return;
    }
    for (int col = 0; col < BOARD_SIZE; col++)
    {
        if (isSafe(row, col))
        {
            board[row][col] = 1;   // поставить ферзя
            solve(row + 1);        // перейти к следующей строке
            board[row][col] = 0;   // откат
        }
    }
}
int main()
{
    setlocale(LC_ALL,".UTF8");
    solve(0);
    cout << "Всего найдено расстановок: " << solutionCount << endl;
    return 0;
}
