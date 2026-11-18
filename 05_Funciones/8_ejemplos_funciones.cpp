#include <iostream>

using namespace std;

// Función esPar que recibe un número entero y devuelve true si es par, false si es impar
bool esPar(int numero) {
    return (numero % 2 == 0);
}

int main() {
    int num;
    
    // Solicitar al usuario que ingrese un número
    cout << "Ingrese un numero entero: ";
    cin >> num;
    
    // Llamar a la función esPar y mostrar el resultado en consola
    if (esPar(num)) {
        cout << "El numero " << num << " es par." << endl;
    } else {
        cout << "El numero " << num << " es impar." << endl;
    }
    
    return 0;
}