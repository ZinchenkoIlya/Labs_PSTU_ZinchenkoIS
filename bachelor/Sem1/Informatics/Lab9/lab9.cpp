#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <clocale>
#include <iostream>
using namespace std;
constexpr int MAXLINE = 255;

//Формирование файла F1
void create_file(const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        perror("Ошибка создания файла");
        exit(1);
    }
    cout << "Введите строки для файла " << filename << "." << endl;
    cout << "Пустая строка — завершение ввода (минимум 10 строк)." << endl;
    char buf[MAXLINE];
    int count = 0;
    bool f1 = false;
    while (!f1)
    {
        cout << "Строка " << (count + 1) << ": ";
        cin.getline(buf, MAXLINE);
        if (buf[0] == '\0')
        {
            if (count < 10)
                cout << "Нужно минимум 10 строк. Введено: " << count << ". Продолжайте." << endl;
            else
                f1 = true;
        }
        else
        {
            fputs(buf, f);
            fputs("\n", f);
            count++;
        }
    }

    fclose(f);
    cout << "Файл " << filename << " создан (" << count << " строк)." << endl;
}

//Печать файла
void print_file(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        perror("Ошибка открытия файла");
        return;
    }
    char buf[MAXLINE];
    int num = 1;
    cout << "\n--- Содержимое " << filename << " ---" << endl;
    while (fgets(buf, MAXLINE, f) != NULL)
    {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
        cout << num++ << ": " << buf << endl;
    }
    cout << "--- Конец файла ---" << endl;
    fclose(f);
}

//Копирование строк с N по K
void copy_lines(const char *src, const char *dst, int N, int K)
{
    FILE *in  = fopen(src, "r");
    FILE *out = fopen(dst, "w");
    if (!in || !out)
    {
        perror("Ошибка открытия файла");
        exit(1);
    }
    char buf[MAXLINE];
    int line_num = 1;
    while (fgets(buf, MAXLINE, in) != NULL)
    {
        if (line_num >= N && line_num <= K)
            fputs(buf, out);
        line_num++;
    }
    fclose(in);
    fclose(out);
    cout << "Строки с " << N << " по " << K << " скопированы в " << dst << "." << endl;
}

//Проверка на согласную букву
int is_consonant(char c)
{
    const char *rus = "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩ";
    const char *lat = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
    return (strchr(rus, c) != NULL) || (strchr(lat, c) != NULL);
}

//Подсчёт согласных в файле
int count_consonants(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        perror("Ошибка открытия файла");
        return -1;
    }
    char buf[MAXLINE];
    int count = 0;
    while (fgets(buf, MAXLINE, f) != NULL)
    {
        for (int i = 0; buf[i] != '\0'; i++)
            if (is_consonant(buf[i]))
                count++;
    }
    fclose(f);
    return count;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const char *F1 = "F1.txt";
    const char *F2 = "F2.txt";
    int N, K;

    //Создание F1
    create_file(F1);
    print_file(F1);

    //Ввод N и K
    cout << "\nВведите N (начальная строка): ";
    cin >> N;
    cout << "Введите K (конечная строка):  ";
    cin >> K;

    if (N < 1 || K < N)
    {
        cout << "Некорректный диапазон!" << endl;
        return 1;
    }
    //Копирование строк N..K
    copy_lines(F1, F2, N, K);
    print_file(F2);

    //Подсчёт согласных в F2
    int consonants = count_consonants(F2);
    cout << "\nКоличество согласных букв в файле " << F2 << ": " << consonants << endl;
    return 0;
}
