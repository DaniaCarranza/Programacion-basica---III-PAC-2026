/*dame una propuesta de ejercicio para practicar vectores en C++ que sea similar a este ejemplo de programa de estudiantes y notas, teniendo en cuenta
quye la nota inicial es en base a 100 y que posterior se pondera a:
I parcial 25%
II parcial 35%
III parcial 40% 

y una observacion en cada uno 
si es mayor o igual a 65 - aprobado 
si es menor a 65 - reprobado

el porgrama deber pedir por estudiante:
Nombre del estudiante
numero de cuenta
edad
sexo
carrera
nota 1, nota 2, nota 3
observacion 1, observacion 2, observacion 3
*/

#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // Para dar formato a los decimales

using namespace std;

int main() {
    // Configurar la consola para mostrar tildes correctamente (opcional según el entorno)
    system("chcp 65017 > nul");

    int n;
    cout << "=== SISTEMA DE REGISTRO ACADEMICO CON VECTORES ===\n";
    cout << "Ingrese la cantidad de estudiantes a registrar: ";
    cin >> n;
    cin.ignore(); // Limpiar el buffer de entrada

    // Declaración de vectores para almacenar la información de los estudiantes
    vector<string> nombres(n);
    vector<string> cuentas(n);
    vector<int> edades(n);
    vector<char> sexos(n);
    vector<string> carreras(n);
    
    // Vectores para notas originales
    vector<double> nota1(n), nota2(n), nota3(n);
    
    // Vectores para notas ponderadas y nota final
    vector<double> pond1(n), pond2(n), pond3(n), notaFinal(n);
    
    // Vectores para las observaciones
    vector<string> obs1(n), obs2(n), obs3(n), obsFinal(n);

    cout << "\n--- INGRESO DE DATOS ---\n";
    for (int i = 0; i < n; i++) {
        cout << "\nEstudiante #" << (i + 1) << "\n";
        
        cout << "Nombre completo: ";
        getline(cin, nombres[i]);
        
        cout << "Numero de cuenta: ";
        getline(cin, cuentas[i]);
        
        cout << "Edad: ";
        cin >> edades[i];
        
        cout << "Sexo (M/F): ";
        cin >> sexos[i];
        cin.ignore(); // Limpiar buffer
        
        cout << "Carrera: ";
        getline(cin, carreras[i]);
        
        cout << "Nota del I Parcial (0-100): ";
        cin >> nota1[i];
        
        cout << "Nota del II Parcial (0-100): ";
        cin >> nota2[i];
        
        cout << "Nota del III Parcial (0-100): ";
        cin >> nota3[i];
        cin.ignore(); // Limpiar buffer para el siguiente nombre en la próxima iteración

        // --- CÁLCULOS Y REGLAS DE NEGOCIO ---
        // Ponderaciones (25%, 35%, 40%)
        pond1[i] = nota1[i] * 0.25;
        pond2[i] = nota2[i] * 0.35;
        pond3[i] = nota3[i] * 0.40;

        // Observaciones individuales por parcial (Aprobado >= 65, Reprobado < 65)
        obs1[i] = (nota1[i] >= 65.0) ? "Aprobado" : "Reprobado";
        obs2[i] = (nota2[i] >= 65.0) ? "Aprobado" : "Reprobado";
        obs3[i] = (nota3[i] >= 65.0) ? "Aprobado" : "Reprobado";

        // Nota final ponderada
        notaFinal[i] = pond1[i] + pond2[i] + pond3[i];

        // Observación final global
        obsFinal[i] = (notaFinal[i] >= 65.0) ? "Aprobado" : "Reprobado";
    }

    // --- REPORTE DE RESULTADOS ---
    cout << "\n\n==================================================\n";
    cout << "           REPORTE FINAL DE ESTUDIANTES           \n";
    cout << "==================================================\n";

    // Configuramos para mostrar siempre 2 decimales en los números flotantes
    cout << fixed << setprecision(2);

    for (int i = 0; i < n; i++) {
        cout << "\n--------------------------------------------------\n";
        cout << "Estudiante: " << nombres[i] << " (Cuenta: " << cuentas[i] << ")\n";
        cout << "Edad: " << edades[i] << " | Sexo: " << sexos[i] << " | Carrera: " << carreras[i] << "\n";
        cout << "--------------------------------------------------\n";
        
        cout << "  * Parcial I (25%):   Nota: " << nota1[i] << " -> Ponderacion: " << pond1[i] << " [" << obs1[i] << "]\n";
        cout << "  * Parcial II (35%):  Nota: " << nota2[i] << " -> Ponderacion: " << pond2[i] << " [" << obs2[i] << "]\n";
        cout << "  * Parcial III (40%): Nota: " << nota3[i] << " -> Ponderacion: " << pond3[i] << " [" << obs3[i] << "]\n";
        
        cout << "--------------------------------------------------\n";
        cout << "  ==> NOTA FINAL PONDERADA: " << notaFinal[i] << " | ESTADO: " << obsFinal[i] << "\n";
    }
    cout << "\n==================================================\n";

    return 0;
}