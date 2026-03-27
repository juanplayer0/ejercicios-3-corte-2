#include <iostream>
#include <string>
#include <cmath>
using namespace std;

int main() {
    string mensaje;
    cout << "Ingrese el mensaje a codificar: ";
    getline(cin, mensaje);

    // normalizar: quitar espacios, puntuacion y convertir a minusculas
    string normalizado = "";
    for (int i = 0; i < mensaje.length(); i++) {
        if (mensaje[i] >= 'a' && mensaje[i] <= 'z') {
            normalizado = normalizado + mensaje[i];
        }
        if (mensaje[i] >= 'A' && mensaje[i] <= 'Z') {
            normalizado = normalizado + (char)(mensaje[i] + 32);
        }
    }

    cout << "Texto normalizado: " << normalizado << endl;

    int longitud = normalizado.length();

    // calcular filas y columnas
    int columnas = (int)ceil(sqrt(longitud));
    int filas = (int)ceil((double)longitud / columnas);

    cout << "Filas: " << filas << ", Columnas: " << columnas << endl;

    // rellenar el rectangulo con espacios
    string rectangulo = normalizado;
    int espaciosNecesarios = filas * columnas - longitud;
    for (int i = 0; i < espaciosNecesarios; i++) {
        rectangulo = rectangulo + " ";
    }

    // leer por columnas
    string codificado = "";
    for (int col = 0; col < columnas; col++) {
        for (int fila = 0; fila < filas; fila++) {
            codificado = codificado + rectangulo[fila * columnas + col];
        }
        if (col < columnas - 1) {
            codificado = codificado + " ";
        }
    }

    cout << "Mensaje codificado: " << codificado << endl;

    return 0;
}