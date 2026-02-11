#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <locale>
#include <codecvt>

using namespace std;

// Estructura para almacenar resultados
struct Resultados {
    int totalPalabras;
    int totalEspacios;
    int totalSaltos;
    int vocalesMinusculas;
    int vocalesMayusculas;
    int simbolosPuntuacion;
    int totalNumeros;
    vector<string> palabrasTildadas;
    vector<string> palabrasDiptongo;
    vector<string> palabrasHiato;
};

// Funcion para verificar si es vocal minuscula
bool esVocalMinuscula(char c) {
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

// Funcion para verificar si es vocal mayuscula
bool esVocalMayuscula(char c) {
    return (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U');
}

// Funcion para verificar si contiene vocal tildada
bool tieneVocalTildada(const string& palabra) {
    for (char c : palabra) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (uc == 225 || uc == 233 || uc == 237 || uc == 243 || uc == 250 ||
            uc == 193 || uc == 201 || uc == 205 || uc == 211 || uc == 218 ||
            uc == 252 || uc == 220 || uc == 246 || uc == 214) {
            return true;
        }
    }
    return false;
}

// Funcion para verificar si es vocal fuerte
bool esVocalFuerte(char c) {
    char lower = tolower(c);
    return (lower == 'a' || lower == 'e' || lower == 'o');
}

// Funcion para verificar si es vocal debil
bool esVocalDebil(char c) {
    char lower = tolower(c);
    return (lower == 'i' || lower == 'u');
}

// Funcion para verificar si es vocal
bool esVocal(char c) {
    return esVocalFuerte(c) || esVocalDebil(c);
}

// Funcion para detectar diptongo
bool tieneDiptongo(const string& palabra) {
    for (size_t i = 0; i < palabra.length() - 1; i++) {
        char c1 = tolower(palabra[i]);
        char c2 = tolower(palabra[i + 1]);
        
        // Vocal fuerte + vocal debil o viceversa
        if ((esVocalFuerte(c1) && esVocalDebil(c2)) || 
            (esVocalDebil(c1) && esVocalFuerte(c2))) {
            return true;
        }
        
        // Dos vocales debiles
        if (esVocalDebil(c1) && esVocalDebil(c2)) {
            return true;
        }
    }
    return false;
}

// Funcion para detectar hiato
bool tieneHiato(const string& palabra) {
    for (size_t i = 0; i < palabra.length() - 1; i++) {
        char c1 = tolower(palabra[i]);
        char c2 = tolower(palabra[i + 1]);
        
        // Dos vocales fuertes juntas
        if (esVocalFuerte(c1) && esVocalFuerte(c2)) {
            return true;
        }
    }
    return false;
}

// Funcion para verificar si es simbolo de puntuacion
bool esPuntuacion(char c) {
    return (c == '.' || c == ',' || c == ';' || c == ':' || 
            c == '!' || c == '?' || c == '-' || c == '(' || 
            c == ')' || c == '"' || c == '\'' || c == '[' || 
            c == ']' || c == '{' || c == '}');
}

// Funcion para analizar el texto
Resultados analizarTexto(const string& texto) {
    Resultados res = {0, 0, 0, 0, 0, 0, 0};
    
    istringstream stream(texto);
    string palabra;
    
    // Contar palabras y clasificarlas
    while (stream >> palabra) {
        res.totalPalabras++;
        
        if (tieneVocalTildada(palabra)) {
            res.palabrasTildadas.push_back(palabra);
        }
        
        if (tieneDiptongo(palabra)) {
            res.palabrasDiptongo.push_back(palabra);
        }
        
        if (tieneHiato(palabra)) {
            res.palabrasHiato.push_back(palabra);
        }
    }
    
    // Analizar caracter por caracter
    for (char c : texto) {
        if (c == ' ') {
            res.totalEspacios++;
        }
        
        if (c == '\n') {
            res.totalSaltos++;
        }
        
        if (esVocalMinuscula(c)) {
            res.vocalesMinusculas++;
        }
        
        if (esVocalMayuscula(c)) {
            res.vocalesMayusculas++;
        }
        
        if (esPuntuacion(c)) {
            res.simbolosPuntuacion++;
        }
        
        if (isdigit(c)) {
            res.totalNumeros++;
        }
    }
    
    return res;
}

// Funcion para mostrar resultados
void mostrarResultados(const Resultados& res) {
    cout << "\n========================================" << endl;
    cout << "       RESULTADOS DEL ANALISIS" << endl;
    cout << "========================================" << endl;
    
    cout << "\nCantidades:" << endl;
    cout << "  Total de palabras: " << res.totalPalabras << endl;
    cout << "  Total de espacios en blanco: " << res.totalEspacios << endl;
    cout << "  Total de saltos de linea: " << res.totalSaltos << endl;
    cout << "  Vocales minusculas (a,e,i,o,u): " << res.vocalesMinusculas << endl;
    cout << "  Vocales mayusculas (A,E,I,O,U): " << res.vocalesMayusculas << endl;
    cout << "  Simbolos de puntuacion: " << res.simbolosPuntuacion << endl;
    cout << "  Total de numeros: " << res.totalNumeros << endl;
    
    cout << "\n----------------------------------------" << endl;
    cout << "Palabras con vocales tildadas: " << res.palabrasTildadas.size() << endl;
    if (!res.palabrasTildadas.empty()) {
        cout << "  Listado: ";
        for (size_t i = 0; i < res.palabrasTildadas.size(); i++) {
            cout << res.palabrasTildadas[i];
            if (i < res.palabrasTildadas.size() - 1) cout << ", ";
        }
        cout << endl;
    }
    
    cout << "\nPalabras con diptongo: " << res.palabrasDiptongo.size() << endl;
    if (!res.palabrasDiptongo.empty()) {
        cout << "  Listado: ";
        for (size_t i = 0; i < res.palabrasDiptongo.size(); i++) {
            cout << res.palabrasDiptongo[i];
            if (i < res.palabrasDiptongo.size() - 1) cout << ", ";
        }
        cout << endl;
    }
    
    cout << "\nPalabras con hiato: " << res.palabrasHiato.size() << endl;
    if (!res.palabrasHiato.empty()) {
        cout << "  Listado: ";
        for (size_t i = 0; i < res.palabrasHiato.size(); i++) {
            cout << res.palabrasHiato[i];
            if (i < res.palabrasHiato.size() - 1) cout << ", ";
        }
        cout << endl;
    }
    
    cout << "========================================\n" << endl;
}

// Funcion para leer archivo
string leerArchivo(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        return "";
    }
    
    stringstream buffer;
    buffer << archivo.rdbuf();
    archivo.close();
    
    return buffer.str();
}

// Programa principal
int main() {
    int opcion;
    string texto;
    
    cout << "========================================" << endl;
    cout << "   ANALIZADOR DE TEXTO EN C++" << endl;
    cout << "========================================" << endl;
    
    do {
        cout << "\nMenu Principal:" << endl;
        cout << "1. Ingresar texto manualmente" << endl;
        cout << "2. Cargar texto desde archivo" << endl;
        cout << "3. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();
        
        if (opcion == 1) {
            cout << "\nIngrese el texto (termine con una linea vacia):" << endl;
            texto = "";
            string linea;
            while (getline(cin, linea) && !linea.empty()) {
                texto += linea + "\n";
            }
            
            if (!texto.empty()) {
                Resultados res = analizarTexto(texto);
                mostrarResultados(res);
            }
        }
        else if (opcion == 2) {
            string nombreArchivo;
            cout << "\nIngrese el nombre del archivo: ";
            getline(cin, nombreArchivo);
            
            texto = leerArchivo(nombreArchivo);
            
            if (texto.empty()) {
                cout << "Error: No se pudo leer el archivo." << endl;
            } else {
                Resultados res = analizarTexto(texto);
                mostrarResultados(res);
            }
        }
        else if (opcion == 3) {
            cout << "\nGracias por usar el analizador de texto!\n" << endl;
        }
        else {
            cout << "\nOpcion no valida." << endl;
        }
        
    } while (opcion != 3);
    
    return 0;
}