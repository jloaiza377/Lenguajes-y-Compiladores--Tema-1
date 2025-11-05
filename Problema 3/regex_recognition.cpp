#include <iostream>
#include <regex>
#include <string>
using namespace std;

bool matchRegex(const string &s, const string &pattern)
{
    try
    {
        regex re(pattern);
        return regex_match(s, re);
    }
    catch (regex_error &e)
    {
        cerr << "Regex error: " << e.what() << '\n';
        return false;
    }
}

int main()
{
    cout << "Ingrese cadena a identificar: ";
    string entrada;
    if (!getline(cin, entrada))
        return 0;

    // limpiar espacios al inicio/fin
    auto l = entrada.find_first_not_of(" \t\r\n");
    if (l == string::npos)
    {
        cout << "Entrada vacia\n";
        return 0;
    }
    entrada = entrada.substr(l, entrada.find_last_not_of(" \t\r\n") - l + 1);

    // patrones simplificados para C++ regex
    string scientific = "^[+-]?[0-9]+(\\.[0-9]+)?[eE][+-]?[0-9]+$"; // 3.2e-4, -1E+10, 10e5
    string ip4 = "^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$";
    string email = "^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$";

    cout << "Cadena ingresada: '" << entrada << "'" << endl;

    if (matchRegex(entrada, scientific))
    {
        cout << "Notacion cientifica" << endl;
    }
    else if (matchRegex(entrada, ip4))
    {
        cout << "Direccion IPv4 valida" << endl;
    }
    else if (matchRegex(entrada, email))
    {
        cout << "Correo electronico valido" << endl;
    }
    else
    {
        cout << "No coincide con ningun patron conocido" << endl;
    }

    return 0;
}