#include <iostream>
#include <iomanip>      // Para dar formato al output
#include "conversorTemp.h"

using namespace std;

// Contantes para formulas
const double PUNTO_CONGELAMIENTO_C = 0.0;  // Punto de congelamiento del agua en Celsius
const double PUNTO_CONGELAMIENTO_F = 32.0; // Punto de congelamiento del agua en Fahrenheit
const double CERO_ABSOLUTO_C = -273.15;    // Cero absoluto en Celsius
const double FACTOR_F_HACIA_C = 5.0 / 9.0; // Factor de conversion de F a C
const double FACTOR_C_HACIA_F = 9.0 / 5.0; // Factor de conversion de C a F

// Funcion para convertir Celsius a Fahrenheit
double celsiusAFahrenheit(double celsius)
{
    try
    {
        if (celsius < CERO_ABSOLUTO_C)
        {
            throw runtime_error("¡Error: Temperatura menor al cero absoluto");
        }

        return celsius * FACTOR_C_HACIA_F;
    }
    catch (...)
    {
        cout << "Ocurrió una excepción inesperada" << endl;
    }
}

// Funcion para convertir Fahrenheit a Celsius
double fahrenheitACelsius(double fahrenheit)
{
    try
    {
        if (fahrenheit < CERO_ABSOLUTO_C * FACTOR_C_HACIA_F)
        {
            throw runtime_error("¡Error: Temperatura menor al cero absoluto");
        }

        return fahrenheit * FACTOR_F_HACIA_C;
    }
    catch (...)
    {
        cout << "Ocurrió una excepción inesperada" << endl;
    }
}

// Funcion para convertir Celsius a Kelvin
double celsiusAKelvin(double celsius)
{
    try
    {
        if (celsius < CERO_ABSOLUTO_C)
        {
            throw runtime_error("¡Error: Temperatura menor al cero absoluto");
        }
        return celsius - (CERO_ABSOLUTO_C);
    }
    catch (...)
    {
        cout << "Ocurrió una excepción inesperada" << endl;
    }
}

// Funcion para convertir Kelvin a Celsius
double kelvinACelsius(double kelvin)
{
    try
    {
        if (kelvin < 0)
        {
            throw runtime_error("¡Error: Kelvin no puede ser negativo");
        }
        return kelvin + (CERO_ABSOLUTO_C);
    }
    catch (...)
    {
        cout << "Ocurrió una excepción inesperada" << endl;
    }
    
}

// Funcion para convetir Fahrenheit a Kelvin
double fahrenheitAKelvin(double fahrenheit)
{
    double celsius = fahrenheitACelsius(fahrenheit);
    return celsiusAKelvin(celsius);
}

// Funcion para convertir Kelvin a Fahrenheit
double kelvinAFahrenheit(double kelvin)
{
    double celsius = kelvinACelsius(kelvin);
    return celsiusAFahrenheit(celsius);
}

// Despliegue de datos de temperatura
void datosTemperatura(double celsius){
    cout << "\nUn dato interesante sobre esta temperatura: " << endl;
    if (celsius < CERO_ABSOLUTO_C) {
        cout << "La temperatura es menor a 0. ¡Eso es imposible!" << endl;
    }
    else if (celsius == CERO_ABSOLUTO_C) {
        cout << "Este es el cero absoluto ¡La temperatura más baja del posible del universo!" << endl;
    }
    else if (celsius < PUNTO_CONGELAMIENTO_C) {
        cout << "Es menor al punto de congelamiento del agua." << endl;
    }
    else if (celsius == PUNTO_CONGELAMIENTO_C) {
        cout << "Este es el punto de congelamiento del agua a una presión estándar." << endl;
    }
    else if (celsius < 20.0) {
        cout << "Es una temperatura fría." << endl;
    }
    else if (celsius <= 25) {
        cout << "Es una temperatura adecuada para una habitación." << endl;
    }
    else if (celsius <= 40.0) {
        cout << "Es una temperatura calurosa." << endl;
    }
    else if (celsius <= 100.0) {
        cout << "¡Es una temperatura muy alta!" << endl;
    }
    else if (celsius == 100.0) {
        cout << "Es el punto de ebullisión del agua." << endl;
    }
    else {
        cout << "El valor está por encima del punto de ebullisión del agua." << endl;
    }
}

void conversorTemp()
{
    // Desplegar el encabezado del programa
    cout << "\n==============================================" << endl;
    cout << "           CONVERZOR DE TEMPERATURA           " << endl;
    cout << "==============================================" << endl;
    cout << "Convierte la temperatura entre: " << endl;
    cout << "Celsius, Fahrenheit y Kelvin" << endl
         << endl;

    // ===================
    // Cuerpo del programa
    // ===================

    bool ejecucion = true;

    while (ejecucion)
    {
        // Despliegue de un menú de opciones
        cout << "\n     Menu     \n"
             << endl;
        cout << "1. Celsius a Fahrenheit" << endl;
        cout << "2. Fahrenheit a Celsius" << endl;
        cout << "3. Celsius a Kelvin" << endl;
        cout << "4. Kelvin a Celsius" << endl;
        cout << "5. Fahrenheit a Kelvin" << endl;
        cout << "6. Kelvin a Fahrenheit" << endl;
        cout << "7. Salir" << endl;
        cout << "\nQue desea hacer? (1-7): ";

        // Variable de elección del usuario
        int opcion;
        cin >> opcion;

        // Variable de ingreso de temperatura y resultado
        double inputTemp;
        double resultado;

        // Opciones de seleccion del usuario
        switch (opcion)
        {
        case 1: // Celsius a Fahrenheit
            cout << "Ingresa la temperatura en Celsius: ";
            cin >> inputTemp;
            resultado = celsiusAFahrenheit(inputTemp);
            cout << fixed << setprecision(2);
            cout << inputTemp << " °C = " << resultado << " °F" << endl;

            datosTemperatura(inputTemp);

            break;

        case 2: // Fahrenheit a Celius
            cout << "Ingresa la temperatura en Fahrenheit: ";
            cin >> inputTemp;
            resultado = fahrenheitACelsius(inputTemp);
            cout << fixed << setprecision(2);
            cout << inputTemp << " °F = " << resultado << " °C" << endl;

            datosTemperatura(resultado);

            break;

        case 3: // Celsius a Kelvin
            cout << "Ingresa la temperatura en Celsius: ";
            cin >> inputTemp;
            resultado = celsiusAKelvin(inputTemp);
            cout << fixed << setprecision(2);
            cout << inputTemp << " °C = " << resultado << " K" << endl;

            datosTemperatura(inputTemp);

            break;

        case 4: // Kelvin a Celsius
            cout << "Ingresa la temperatura en Kelvin: ";
            cin >> inputTemp;
            resultado = kelvinACelsius(inputTemp);
            cout << fixed << setprecision(2);
            cout << inputTemp << " K = " << resultado << " °C" << endl;

            datosTemperatura(resultado);

            break;

        case 5: // Fahrenheit a Kelvin
            cout << "Ingresa la temperatura en Fahrenheit: ";
            cin >> inputTemp;
            resultado = fahrenheitAKelvin(inputTemp);
            cout << fixed << setprecision(2);
            cout << inputTemp << " °F = " << resultado << " K" << endl;

            datosTemperatura(fahrenheitACelsius(inputTemp));

            break;

        case 6: // Kelvin a Fahrenheit
            cout << "Ingresa la temperatura en Kelvin: ";
            cin >> inputTemp;
            resultado = kelvinAFahrenheit(inputTemp);
            cout << fixed << setprecision(2);
            cout << inputTemp << " K = " << resultado << " °F" << endl;

            datosTemperatura(fahrenheitACelsius(resultado));

            break;

        case 7: // Salir
            ejecucion = false;
            cout << " Gracias por usar el converzor. ¡Vuelva pronto!" << endl;
            break;

        default:
            cout << "Opcion inválida. Por favor, selecciona un número del 1 al 7." << endl;
            break;
        }
    }
}