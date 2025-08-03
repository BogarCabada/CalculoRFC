//Cálculo de RFC en lenguaje C++
//Elaborado por Bogar Cabada
//Fecha 01 de Agosto de 2025

#include <iostream>
#include <string>
#include <vector>
#include <cctype> // Para funciones como toupper
#include <algorithm> // Para std::transform

using namespace std;

// Banco de palabras NO permitidas
const vector<string> palabrasprohibidas = {
    "PENE", "POPO", "PUTO", "CACA", "KAKA", "LOCO"
};

// Verifica y modifica las palabras NO permitidas
string corregirRFC(string rfc) {
    // Tomamos solo las primeras 4 letras para la comparación
    string primerasCuatro = rfc.substr(0, 4); 
    for (const string& palabra : palabrasprohibidas) {
        if (primerasCuatro == palabra) {
            // Reemplaza la ultima letra y regresa el RFC completo
            primerasCuatro.back() = 'X';
            return primerasCuatro + rfc.substr(4);
        }
    }
    return rfc;
}

// Función para obtener la primera vocal interna de una cadena
char obtenerPrimeraVocalInterna(const string& str) {
    // Buscamos desde el segundo caracter
    for (size_t i = 1; i < str.length(); i++) {
        char c = str[i];
        if (string("AEIOU").find(c) != string::npos) {
            return c;
        }
    }
    return 'X';
}

// Función para limpiar una cadena y convertirla a mayúsculas
string limpiarYMayusculas(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

// Función principal para calcular el rfc
string calcularRFC(const string& nombre, const string& apellidoPaterno, const string& apellidoMaterno, const string& fechaNacimiento) {
    // Se declaran y limpian las variables
    string nom = limpiarYMayusculas(nombre);
    string ap_paterno = limpiarYMayusculas(apellidoPaterno);
    string ap_materno = limpiarYMayusculas(apellidoMaterno);

    // Se construye el rfc en una sola línea de manera más directa
    string rfc = "";
    rfc += ap_paterno[0];
    rfc += obtenerPrimeraVocalInterna(ap_paterno);
    rfc += (ap_materno.empty() || ap_materno == "X") ? 'X' : ap_materno[0];
    rfc += nom[0];

    // Se corrige el RFC si es necesario
    rfc = corregirRFC(rfc);

    // Se extrae y añade la fecha de nacimiento
    rfc += fechaNacimiento.substr(2, 2); // Año
    rfc += fechaNacimiento.substr(5, 2); // Mes
    rfc += fechaNacimiento.substr(8, 2); // Día

    return rfc;
}

int main() {
    // Envia a consola los datos que requiere para solicitar nombre, apellido y fecha de nacimiento
    string nombre, apellidoPaterno, apellidoMaterno, fechaNacimiento;

    cout << "Introduce tu nombre: ";
    getline(cin, nombre);

    cout << "Introduce tu apellido paterno: ";
    getline(cin, apellidoPaterno);

    cout << "Introduce tu apellido materno (Si no cuenta con apellido materno, presione Enter): ";
    getline(cin, apellidoMaterno);

    cout << "Introduce la fecha de nacimiento en el siguiente formato (YYYY-MM-DD): ";
    getline(cin, fechaNacimiento);

    string rfc = calcularRFC(nombre, apellidoPaterno, apellidoMaterno, fechaNacimiento);
    cout << "RFC: " << rfc << endl;

    return 0;
}