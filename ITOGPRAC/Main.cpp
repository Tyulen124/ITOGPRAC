#include <iostream>
#include <cmath>
#include <io.h>
#include <fcntl.h>

const int N = 4;

double v(double t)
{
    return -t * t * t - 6 * t * t + 22 * t + 10;
}


void Differences(double x[],double y[], double f[][N]) {
    for (int i = 0; i < N; i++)
    {
        f[i][0] = y[i];
    }
    for (int j = 1; j < N; j++)
    {
        for (int i = 0; i < N - j; i++)
        {
            f[i][j] = (f[i + 1][j - 1] - f[i][j - 1]) / (x[i + j] - x[i]);
        }
    }
}

double newton(double x[], double coef[], double t) {
    double res = coef[0];              
    double mult = 1.0;                  
    for (int i = 1; i < N; i++)
    {
        mult *= (t - x[i - 1]);         
        res += coef[i] * mult;          
    }
    return res;
}
void task1() {
    double x[N]{ 0, 1, 2, 3 };
    double y[N]{ 10, 25, 22, -5 };
    double f[N][N];
    double coef[N];

    Differences(x, y, f);
    for (int i = 0; i < N; i++)
    {
        coef[i] = f[0][i];
    }

    std::wcout << L"Задание 1\n";
    for (int i = 0; i < N; i++)
    {
        std::wcout << L"t=" << x[i] << L": ";
        for (int j = 0; j < N - i; j++)
            std::wcout << f[i][j] << L"  ";
        std::wcout << L"\n";
    }
    std::wcout << L"Многочлен Ньютона: N(t) = -t^3 - 6t^2 + 22t + 10\n";
    std::wcout << L"v(1.5) = " << newton(x, coef, 1.5) << L" м/с\n";

}



void task2() {
    double a = 2.75, b = 2.875;
    double eps = 0.000000000001;
    std::wcout << L"\nЗадание 2\n";
    std::wcout << L"v(2.75) = " << v(a) << L",  v(2.875) = " << v(b) << L"\n";

    double c = a;
    int iter = 0;
    while ((b - a) / 2 > eps) {
        c = (a + b) / 2;
        iter++;
        if (v(a) * v(c) < 0) b = c;
        else a = c;
    }
    c = (a + b) / 2;
    std::wcout << L"Апекс: t = " << c << L" с, итераций: " << iter << L"\n";
}

double trapezoid(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        double xi = a + i * h;
        double xi1 = a + (i + 1) * h;
        sum += (v(xi) + v(xi1)) / 2.0;
    }
    return h * sum;
}


void task3() {
    std::wcout << L"\nЗадание 3\n";
    double I2 = trapezoid(0, 3, 2);
    double I4 = trapezoid(0, 3, 4);
    std::wcout << L"I2 = " << I2 << L" м\n";
    std::wcout << L"I4 = " << I4 << L" м\n";


    double R = (I4 - I2) / (pow(2.0, 2.0) - 1.0);
    std::wcout << L"Погрешность Рунге  = " << R << L" м\n";
    std::wcout << L"Уточнённое значение  = " << I4 + R << L" м\n";
}

int main() {

    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);


    std::fixed;
    std::wcout.precision(12);

    task1();
    task2();
    task3();
    return 0;
}