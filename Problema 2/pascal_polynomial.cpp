#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;

vector<vector<long long>> generarPascal(int n)
{
    vector<vector<long long>> T(n + 1);
    for (int i = 0; i <= n; ++i)
    {
        T[i].resize(i + 1, 1);
        for (int j = 1; j < i; ++j)
            T[i][j] = T[i - 1][j - 1] + T[i - 1][j];
    }
    return T;
}

int main()
{
    cout << "=== CALCULO DEL POLINOMIO (x+1)^n ===" << endl;

    // Entrada de n
    cout << "Ingrese n (entero >= 0): ";
    int n;
    if (!(cin >> n) || n < 0)
    {
        cerr << "Error: n debe ser un entero no negativo\n";
        return 1;
    }

    // Entrada de x
    cout << "Ingrese valor de x (real): ";
    double x;
    if (!(cin >> x))
    {
        cerr << "Error: x debe ser un numero real\n";
        return 1;
    }

    // Generar triángulo de Pascal
    cout << "\nGenerando triangulo de Pascal para n=" << n << "..." << endl;
    auto T = generarPascal(n);

    // Mostrar coeficientes
    cout << "\n--- COEFICIENTES DEL POLINOMIO ---" << endl;
    cout << "Coeficientes para (x+1)^" << n << ": ";
    for (int i = 0; i <= n; ++i)
    {
        cout << T[n][i];
        if (i < n)
            cout << ", ";
    }
    cout << endl;

    // Mostrar polinomio en forma legible
    cout << "\n--- FORMA DEL POLINOMIO ---" << endl;
    cout << "P(x) = (x+1)^" << n << " = ";
    bool primerTermino = true;
    for (int i = 0; i <= n; ++i)
    {
        long long coef = T[n][i];
        int exp = n - i;

        if (coef == 0)
            continue;

        if (!primerTermino && coef > 0)
            cout << " + ";
        else if (coef < 0)
            cout << " - ";

        if (abs(coef) != 1 || exp == 0)
        {
            if (!primerTermino)
                cout << abs(coef);
            else
                cout << coef;
        }

        if (exp > 0)
        {
            if (abs(coef) != 1 || primerTermino)
                cout << "*";
            cout << "x";
            if (exp > 1)
                cout << "^" << exp;
        }
        primerTermino = false;
    }
    cout << endl;

    // Cálculo paso a paso
    cout << "\n--- CALCULO PASO A PASO ---" << endl;
    cout << "Calculando f(" << x << ") = (" << x << "+1)^" << n << ":" << endl;
    cout << fixed << setprecision(6);

    double resultado = 0.0;
    for (int i = 0; i <= n; ++i)
    {
        long long coef = T[n][i];
        int exp = n - i;
        double potencia = pow(x, exp);
        double termino = coef * potencia;

        cout << "\nPaso " << (i + 1) << ":" << endl;
        cout << "  Coeficiente: C(" << n << "," << i << ") = " << coef << endl;
        cout << "  Potencia: " << x << "^" << exp << " = " << potencia << endl;
        cout << "  Termino: " << coef << " * " << potencia << " = " << termino << endl;

        resultado += termino;
        cout << "  Suma acumulada: " << resultado << endl;
    }

    // Resultado final
    cout << "\n--- RESULTADO FINAL ---" << endl;
    cout << fixed << setprecision(10);
    cout << "f(" << x << ") = (" << x << "+1)^" << n << " = " << resultado << endl;

    // Verificación con cálculo directo
    double verificacion = pow(x + 1, n);
    cout << "Verificacion: (" << x << "+1)^" << n << " = " << verificacion << endl;
    cout << "Diferencia: " << abs(resultado - verificacion) << endl;

    return 0;
}