#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <string>
#include <algorithm>
#include <regex>
using namespace std;

int main(int argc, char **argv)
{
    string filename = "codigo.c";
    if (argc >= 2)
        filename = argv[1];

    ifstream in(filename);
    if (!in)
    {
        cerr << "No se pudo abrir archivo: " << filename << endl;
        return 1;
    }

    string content((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    cout << "Archivo leido: " << filename << " (" << content.size() << " caracteres)" << endl;

    vector<pair<string, string>> dic = {
        {"auto", "automatico"}, {"break", "romper"}, {"case", "caso"}, {"char", "caracter"}, {"const", "constante"}, {"continue", "continuar"}, {"default", "por_defecto"}, {"do", "hacer"}, {"double", "doble"}, {"else", "sino"}, {"enum", "enumeracion"}, {"extern", "externo"}, {"float", "decimal"}, {"for", "para"}, {"goto", "ir_a"}, {"if", "si"}, {"int", "entero"}, {"long", "largo"}, {"register", "registro"}, {"return", "retornar"}, {"short", "corto"}, {"signed", "con_signo"}, {"sizeof", "tamano_de"}, {"static", "estatico"}, {"struct", "estructura"}, {"switch", "seleccionar"}, {"typedef", "tipo_def"}, {"union", "union"}, {"unsigned", "sin_signo"}, {"void", "vacio"}, {"volatile", "volatil"}, {"while", "mientras"}};

    set<string> encontradas;
    for (auto &p : dic)
    {
        string palabra = p.first;
        string pattern = "\\b" + palabra + "\\b";
        try
        {
            regex re(pattern);
            if (regex_search(content, re))
                encontradas.insert(palabra);
        }
        catch (regex_error &e)
        {
            cerr << "Error regex para " << palabra << endl;
        }
    }

    if (encontradas.empty())
    {
        cout << "No se encontraron palabras reservadas en " << filename << endl;
        return 0;
    }

    cout << "Palabras reservadas encontradas y traducciones:" << endl;
    for (auto &pal : encontradas)
    {
        auto it = find_if(dic.begin(), dic.end(),
                          [&](const pair<string, string> &pp)
                          { return pp.first == pal; });
        if (it != dic.end())
            cout << "  " << it->first << " -> " << it->second << endl;
    }

    string translated = content;
    sort(dic.begin(), dic.end(), [](auto &a, auto &b)
         { return a.first.size() > b.first.size(); });

    for (auto &p : dic)
    {
        string pattern = "\\b" + p.first + "\\b";
        try
        {
            regex re(pattern);
            translated = regex_replace(translated, re, p.second);
        }
        catch (const exception &e)
        {
            cerr << "Error en regex_replace para: " << p.first << endl;
        }
    }

    string outname = "codigo_traducido.c";
    ofstream out(outname);
    out << translated;
    out.close();
    cout << "Se ha creado el archivo traducido: " << outname << endl;

    return 0;
}