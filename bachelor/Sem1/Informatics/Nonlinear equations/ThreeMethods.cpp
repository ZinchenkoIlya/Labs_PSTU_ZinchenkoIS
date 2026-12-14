#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

typedef double (*Func)(double);

// Уравнение: 0.25*x^3 + x - 1.2502 = 0
double F(double x) 
{
    return 0.25*x*x*x + x - 1.2502;
}

// Производная: 0.75*x^2 + 1
double dF(double x)
{
    return 0.75*x*x + 1.0;
}

// Вторая производная: 1.5*x
double ddF(double x)
{
    return 1.5*x;
}

//       Метод половинного деления
double bisection(Func func, double a, double b, double eps)
{
    int n = 0;
    double c;
    cout << "\n\nМетод половинного деления\n";
    cout << setw(3) << "n" << setw(12) << "a" << setw(12) << "b"
         << setw(12) << "c" << setw(14) << "F(c)" << setw(12) << "b-a" << "\n";
    while ((b - a) > eps) 
    {
        c = (a + b) / 2.0;
        n++;
        cout << setw(3) << n << setw(12) << fixed << a
             << setw(12) << b << setw(12) << c
             << setw(14) << func(c)
             << setw(12) << (b - a) << "\n";
        if (func(a) * func(c) < 0)
            b = c;
        else
            a = c;
    }
    return (a + b) / 2.0;
}

//        Метод Ньютона 
double newton(Func func, Func df, double x0, double eps) 
{
    int n = 0;
    double x1;
    bool f = false;                 
    cout << "\n\nМетод Ньютона\n";
    cout << setw(3) << "n" << setw(12) << "x_n" << setw(14) << "F(x_n)"
         << setw(14) << "F'(x_n)" << setw(12) << "x_{n+1}" << setw(14) << "|dx|" << "\n";
    do 
    {
        x1 = x0 - func(x0) / df(x0);
        n++;
        cout << setw(3) << n << setw(12) << fixed << x0
             << setw(14) << func(x0)
             << setw(14) << df(x0)
             << setw(12) << x1
             << setw(14) << fabs(x1 - x0) << "\n";
        if (fabs(x1 - x0) < eps) 
            f = true;               
        else
            x0 = x1;
    } 
    while (!f);                     
    return x1;
}

//       Метод итераций
double iteration(Func func, double x0, double lambda, double eps) 
{
    int n = 0;
    double x1;
    bool f = false;                 
    cout << "\n\nМетод итераций\n";
    cout << "lambda = " << lambda << "\n";
    cout << setw(3) << "n" << setw(12) << "x_n" << setw(14) << "phi(x_n)"
         << setw(14) << "|x_{n+1}-x_n|" << "\n";
    do 
    {
        x1 = x0 + lambda * func(x0);
        n++;
        cout << setw(3) << n << setw(12) << fixed << x0
             << setw(14) << setprecision(8) << x1
             << setw(14) << fabs(x1 - x0) << "\n";
        if (fabs(x1 - x0) < eps) 
            f = true;              
        else
            x0 = x1;
    } 
    while (!f);                     
    return x1;
}

int main() 
{
    setlocale(LC_ALL, ".UTF8");
    double a = 0.0, b = 2.0, eps = 0.0001;
    double exact = 1.0001;

    cout << "Уравнение: 0.25*x^3 + x - 1.2502 = 0\n";
    cout << "Отрезок: [" << a << "; " << b << "], eps = " << eps << "\n";
    cout << "F(a) = " << F(a) << ", F(b) = " << F(b)
         << "  => F(a)*F(b) < 0, корень существует\n";

    double xBis = bisection(F, a, b, eps);
    double x0 = b; 
    double xNew = newton(F, dF, x0, eps);
    double lambda = -0.25;
    double xIter = iteration(F, 1.0, lambda, eps);

    cout << fixed;
    cout << "\n\nРезультаты\n";
    cout << "Метод половинного деления: x = " << xBis
         << ", погрешность = " << fabs(xBis - exact) << "\n";
    cout << "Метод Ньютона:              x = " << xNew
         << ", погрешность = " << fabs(xNew - exact) << "\n";
    cout << "Метод итераций:             x = " << xIter
         << ", погрешность = " << fabs(xIter - exact) << "\n";
    cout << "Точное значение:            x = " << exact << "\n";
    return 0;
}
