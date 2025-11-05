#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
using namespace std;

bool esPieza(char c)
{
    string piezas = "rnbqkpRNBQKP";
    return piezas.find(c) != string::npos;
}

bool validarFila(const string &fila)
{
    int sum = 0;
    for (char c : fila)
    {
        if (isdigit(c))
        {
            int num = c - '0';
            if (num < 1 || num > 8)
                return false;
            sum += num;
        }
        else if (esPieza(c))
        {
            sum++;
        }
        else
        {
            return false;
        }
        if (sum > 8)
            return false;
    }
    return sum == 8;
}

bool esCoordenadaValida(const string &coord)
{
    if (coord == "-")
        return true;
    if (coord.length() != 2)
        return false;

    char col = coord[0];
    char fila = coord[1];

    return (col >= 'a' && col <= 'h') &&
           ((fila == '3' && col >= 'a' && col <= 'h') ||
            (fila == '6' && col >= 'a' && col <= 'h'));
}

bool validarEnroque(const string &enroque)
{
    if (enroque == "-")
        return true;

    string validos = "KQkq";
    for (char c : enroque)
    {
        if (validos.find(c) == string::npos)
            return false;
    }

    // Verificar que no haya duplicados
    for (int i = 0; i < enroque.length(); i++)
    {
        for (int j = i + 1; j < enroque.length(); j++)
        {
            if (enroque[i] == enroque[j])
                return false;
        }
    }

    // Verificar orden (KQkq es el orden estándar)
    string ordenado = enroque;
    sort(ordenado.begin(), ordenado.end());
    return ordenado == enroque;
}

bool esNumeroValido(const string &str)
{
    if (str.empty())
        return false;
    for (char c : str)
    {
        if (!isdigit(c))
            return false;
    }
    int num = stoi(str);
    return num >= 0;
}

bool validarFEN(const string &fen)
{
    vector<string> campos;
    istringstream iss(fen);
    string tok;

    while (iss >> tok)
    {
        campos.push_back(tok);
    }

    if (campos.size() != 6)
    {
        return false;
    }

    // 1. Validar tablero
    string tablero = campos[0];
    vector<string> filas;
    string fila;
    stringstream ss(tablero);

    while (getline(ss, fila, '/'))
    {
        filas.push_back(fila);
    }

    if (filas.size() != 8)
    {
        return false;
    }

    for (auto &f : filas)
    {
        if (!validarFila(f))
        {
            return false;
        }
    }

    // 2. Validar turno
    string turno = campos[1];
    if (turno != "w" && turno != "b")
    {
        return false;
    }

    // 3. Validar enroque
    string enroque = campos[2];
    if (!validarEnroque(enroque))
    {
        return false;
    }

    // 4. Validar casilla de al paso
    string alPaso = campos[3];
    if (!esCoordenadaValida(alPaso))
    {
        return false;
    }

    // 5. Validar medio movimiento
    string medioMov = campos[4];
    if (!esNumeroValido(medioMov))
    {
        return false;
    }

    // 6. Validar número de movimiento
    string numMov = campos[5];
    if (!esNumeroValido(numMov))
    {
        return false;
    }

    int mov = stoi(numMov);
    if (mov < 1)
        return false;

    return true;
}

int main()
{
    cout << "=== VALIDADOR FEN ===" << endl;
    cout << "Ingrese una notacion FEN (o 'salir' para terminar):" << endl;

    string entrada;
    while (true)
    {
        cout << "\nFEN: ";
        getline(cin, entrada);

        if (entrada == "salir" || entrada == "exit")
        {
            break;
        }

        if (!entrada.empty())
        {
            bool esValida = validarFEN(entrada);
            cout << "Resultado: " << (esValida ? "VALIDA" : "INVALIDA") << endl;

            if (!esValida)
            {
                cout << "La notacion FEN no cumple con el formato estandar." << endl;
            }
        }
    }

    cout << "Programa terminado." << endl;
    return 0;
}
