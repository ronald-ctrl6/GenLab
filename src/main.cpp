#include "conversorTemp.h"
#include <iostream>
#include <iomanip>      // Para dar formato al output


using namespace std;

int main(){

    cout << "\n========================\n";
    cout << "       LABORATORIO        \n";
    cout << "========================\n\n";

    cout << "Bienvenido al laboratorio de practicas\n";
    cout << "Seleccione una opción del menú\n" << endl;

    int opcion = 1;
    while (opcion != 0){
        cout << "MENU DE OPCIONES\n" << endl;

        cout << "1. Conversor de bases con vista de bits\n";
        cout << "2. Manipulador de bits\n";
        cout << "3. Cifrador (César y XOR)\n";
        cout << "4. Calculadora estadística\n";
        cout << "5. Visor exadecimal y checksum\n";
        cout << "6. Primos y Fibonacci con tiempos\n\n";
        cout << "7. Conversor de Temperatura\n";
        cout << "8. Juego de naves\n";
        cout << "0. Salir\n";
        cout << "¿Qué desea hacer? (0-7): " << endl;

        cin >> opcion;

        switch (opcion) {
            case 0:
                opcion = 0;
                cout << "\n========================\n";
                cout << "       VUELVA PRONTO\n";
                cout << "========================\n\n";
                break;
            case 1: 
                // Llamar a la funcion de conversion de bases        
                break; 
            case 2:
                // Llamar a la funcion manipuladora de bits
                break;
            case 3:
                // Llamar a la funcion cifradora
                break;
            case 4:
                // Llamar a la funcion de Calculadora estadística
                break;
            case 5:
                // Llamar a la funcion de Visor exadecimal y checksum
                break;
            case 6:
                // Llamar a la funcion de primos y Fibonacci con tiempos
                break;
            case 7:
                conversorTemp();
                break;
            case 8:
                // naves();
                break;
            default:
                cout << "OPCION INVÁLIDA" << endl;
        }
    }

    return 0;
}
