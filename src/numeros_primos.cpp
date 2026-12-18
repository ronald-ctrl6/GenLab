// Programa para validar números primeros

// Solicitar un número entero prositivo y determinar si el número es
// primo o compuesto
// Hacer que el programa se repita hasta que el usuario ingrese un número negativo

#include <cstdio>
#include <iostream>

int main(void){
    
    int n=1;

    while (n>0){
        std::cout << "Ingrese un numero mayor a 0 (menor o igual a 0 para salir):";
        std::cin >> n;

        if (n <= 0) {
            break;
        }

        if (n == 1) {
            std::cout << "El numero 1 no se considera primo ni compuesto.\n\n";
            continue; // Salta al siguiente ciclo del while
        }

        bool esPrimo = true;

        for(int i=2; i*i<=n; i++){
            if(n%i == 0){
                esPrimo = false;
                break;
            }
        }

        if (esPrimo) {
            std::cout << "El numero " << n << " es primo.\n\n";
        } else {
            std::cout << "El numero " << n << " es compuesto.\n\n";
        }

    }
    std::cout << "Adios" << std::endl;
    return 0;
}