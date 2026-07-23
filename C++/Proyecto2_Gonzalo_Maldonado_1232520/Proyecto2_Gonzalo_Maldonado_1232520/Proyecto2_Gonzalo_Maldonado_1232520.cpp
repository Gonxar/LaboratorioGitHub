#include "Juego.h"    // Clase principal del juego
#include <iostream>  // Para entrada/salida estándar
#include <limits>   // Para std::numeric_limits

// Función principal del programa
int main() {
    try {
        // Configuración inicial del juego
        int numJugadores, totalCeldas, filasTablero, carasDado;
        // Mostrar título del juego
        std::cout << "CARRERA INTERGALACTICA\n";
        std::cout << "======================\n\n";
        // CONFIGURACIÓN INICIAL
        // Solicitar número de jugadores (2-4)
        do {
            std::cout << "Ingrese el numero de jugadores (2-4): ";
            std::cin >> numJugadores;
            // Validar entrada
            if (std::cin.fail() || numJugadores < 2 || numJugadores > 4) {
                std::cin.clear();    // Limpiar flags de error
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Limpiar Buffer
                std::cout << "Por favor ingrese un numero entre 2 y 4.\n";
            }
            else {
                break;  // Salir del bucle si la entrada es válida
            }
        } while (true);

        // Solicitar número total de celdas (mínimo 30)
        do {
            std::cout << "Ingrese el numero total de celdas (minimo 30): ";
            std::cin >> totalCeldas;
            if (std::cin.fail() || totalCeldas < 30) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Por favor ingrese un numero mayor o igual a 30.\n";
            }
            else {
                break;
            }
        } while (true);

        // Solicitar número de filas del tablero (mínimo 5)
        do {
            std::cout << "Ingrese el numero de filas para el tablero (minimo 5): ";
            std::cin >> filasTablero;
            if (std::cin.fail() || filasTablero < 5) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Por favor ingrese un numero mayor o igual a 5.\n";
            }
            else {
                break;
            }
        } while (true);

        // Solicitar número de caras del dado (6-10)
        do {
            std::cout << "Ingrese el numero de caras del dado (6-10): ";
            std::cin >> carasDado;
            if (std::cin.fail() || carasDado < 6 || carasDado > 10) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Por favor ingrese un numero entre 6 y 10.\n";
            }
            else {
                break;
            }
        } while (true);

        // Limpiar el buffer de entrada
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // INICIO DEL JUEGO
        // Crear instancia del juego con los parámetros configurados
        Juego juego(numJugadores, totalCeldas, filasTablero, carasDado);
        // Iniciar el bucle principal del juego
        juego.iniciarJuego();

    }
    // Manejo de excepciones (errores)
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;   // Retornar código de error
    }

    return 0;    // Ejecución exitosa
}