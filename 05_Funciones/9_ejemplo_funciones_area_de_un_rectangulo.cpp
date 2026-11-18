#include <iostream>

using namespace std;

// Función calcularAreaRectangulo que recibe la base y la altura y devuelve el área
int calcularAreaRectangulo(int base, int altura) {
    return base * altura;
}

int main() {
    int base, altura;
    
    // Solicitar al usuario la base y la altura
    cout << "Ingrese la base del rectangulo: ";
    cin >> base;
    cout << "Ingrese la altura del rectangulo: ";
    cin >> altura;
    
    // Llamar a la función y almacenar o mostrar el resultado
    int area = calcularAreaRectangulo(base, altura);
    
    cout << "El area del rectangulo es: " << area << endl;
    
    return 0;
}