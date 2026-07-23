#include "Juego.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

// Validación de parámetros de entrada
Juego::Juego(int numJugadores, int totalCeldas, int filasTablero, int carasDado)
    : carasDado(carasDado), turnoActual(0), juegoTerminado(false) {

    // Validar parámetros
    if (numJugadores < 2 || numJugadores > 4) {
        throw std::invalid_argument("El numero de jugadores debe estar entre 2 y 4.");
    }

    if (totalCeldas < 30) {
        throw std::invalid_argument("El tablero debe tener al menos 30 celdas.");
    }

    if (filasTablero < 5) {
        throw std::invalid_argument("El tablero debe tener al menos 5 filas.");
    }

    if (carasDado < 6 || carasDado > 10) {
        throw std::invalid_argument("El dado debe tener entre 6 y 10 caras.");
    }

    // Creación de jugadores con interacción de usuario
    for (int i = 0; i < numJugadores; ++i) {
        std::string nombre, nave;

        std::cout << "Ingrese el nombre del jugador " << i + 1 << ": ";
        std::getline(std::cin, nombre);

        std::cout << "Ingrese el nombre de la nave para " << nombre << ": ";
        std::getline(std::cin, nave);

        jugadores.emplace_back(nombre, nave);  // Ahora solo pasamos nombre y nave, añade nuevo jugador al vector
    }

    // Inicialización del tablero con unique_ptr
    tablero = std::make_unique<Tablero>(totalCeldas, filasTablero);

    // Configuración de semilla para números aleatorios
    srand(time(0));
}
//IMPLEMENTACIÓN DEL DESTRUCTOR
Juego::~Juego() {}     // Destructor vacío (unique_ptr se autogestiona)

//MÉTODOS PRIVADOS
// Simula el lanzamiento de un dado
int Juego::lanzarDado() const {
    return 1 + rand() % carasDado;    // Genera número entre 1 y carasDado
}
// Maneja eventos aleatorios que afectan a todos los jugadores
void Juego::manejarEventoAleatorio() {
    // 20% de probabilidad de evento aleatorio
    if (rand() % 100 < 20) {
        int evento = rand() % 3;   // Selecciona evento aleatorio

        switch (evento) {
        case 0: // Tormenta espacial - todos retroceden 2 celdas
            std::cout << "\n¡TORMENTA ESPACIAL! Todos los jugadores retroceden 2 celdas.\n";
            for (auto& jugador : jugadores) {
                int nuevaPos = jugador.getPosicion() - 2;
                if (nuevaPos < 1) nuevaPos = 1;
                jugador.setPosicion(nuevaPos);
            }
            break;

        case 1: // Viento a favor - todos avanzan 1 celda
            std::cout << "\n¡VIENTO A FAVOR! Todos los jugadores avanzan 1 celda.\n";
            for (auto& jugador : jugadores) {
                int nuevaPos = jugador.getPosicion() + 1;
                if (nuevaPos > tablero->getTotalCeldas()) {
                    nuevaPos = tablero->getTotalCeldas();
                }
                jugador.setPosicion(nuevaPos);
            }
            break;

        case 2: // Interferencia - siguiente turno todos lanzan dado -1
            std::cout << "\n¡INTERFERENCIA! En el siguiente turno todos lanzaran un dado con una cara menos.\n";
            // Esto se manejaría en el siguiente turno
            break;
        }
    }
}
//MÉTODOS PÚBLICOS
// Inicia el bucle principal del juego
void Juego::iniciarJuego() {
    std::cout << "\n¡COMIENZA LA CARRERA INTERGALACTICA!\n";
    std::cout << "Tablero de " << tablero->getTotalCeldas() << " celdas.\n";
    std::cout << "Dado de " << carasDado << " caras.\n\n";
    // Bucle del juego hasta que alguien gane
    while (!haTerminado()) {
        siguienteTurno();
    }
}
// Maneja la lógica de un turno completo
void Juego::siguienteTurno() {
    Jugador& jugadorActual = jugadores[turnoActual];
    // Verificar si el jugador pierde turno
    if (jugadorActual.debePerderTurno()) {
        std::cout << "\nTurno de " << jugadorActual.getNombre() << " (" << jugadorActual.getNave() << ")\n";
        std::cout << "¡Atrapado en un Campo de Asteroides! Pierde este turno.\n";
        jugadorActual.setPierdeTurno(false);
        tablero->imprimirTablero(jugadores);
        turnoActual = (turnoActual + 1) % jugadores.size();
        return;
    }
    // Mostrar información del turno
    std::cout << "\nTurno de " << jugadorActual.getNombre() << " (" << jugadorActual.getNave() << ")\n";
    std::cout << "Posicion actual: " << jugadorActual.getPosicion() << "\n";

    // Esperar entrada del usuario para continuar
    std::cout << "Presiona Enter para lanzar el dado...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // Lanzamiento del dado (o dados)
    int resultadoDado = lanzarDado();
    if (jugadorActual.debeLanzarDosDados()) {
        std::cout << "¡Reabastecimiento! Lanzas dos dados este turno.\n";
        int segundoDado = lanzarDado();
        resultadoDado += segundoDado;
        jugadorActual.setLanzaDosDados(false);
        std::cout << "Primer dado: " << resultadoDado - segundoDado << ", Segundo dado: " << segundoDado;
    }

    std::cout << "Resultado del dado: " << resultadoDado << "\n";
    // Calcular nueva posición
    int nuevaPosicion = jugadorActual.getPosicion() + resultadoDado;

    // Verificar si pasó la meta
    if (nuevaPosicion > tablero->getTotalCeldas()) {
        int exceso = nuevaPosicion - tablero->getTotalCeldas();
        nuevaPosicion = 1 + exceso; // Vuelve al inicio + el exceso
        std::cout << "¡Pasaste la meta! Vuelves a la celda " << nuevaPosicion << "\n";
    }

    // Verificar si llegó exactamente a la meta
    if (nuevaPosicion == tablero->getTotalCeldas()) {
        std::cout << "\n¡¡¡FELICIDADES " << jugadorActual.getNombre() << "!!!\n";
        std::cout << "¡Has llegado exactamente a la meta y ganaste la carrera intergalactica!\n";
        juegoTerminado = true;
        jugadorActual.setPosicion(nuevaPosicion);
        tablero->imprimirTablero(jugadores);
        return;
    }

    // Mover al jugador
    jugadorActual.setPosicion(nuevaPosicion);
    std::cout << "Nueva posicion: " << nuevaPosicion << "\n";

    // Verificar celda especial
    auto celda = tablero->getCelda(nuevaPosicion);
    if (celda && celda->getTipo() != "Normal") {
        std::cout << "¡Has caido en un " << celda->getTipo() << "!\n";

        int posicionEfecto = celda->efecto(nuevaPosicion);
        // Efectos especiales que no modifican posición
        if (celda->getTipo() == "Campo de Asteroides") {
            jugadorActual.setPierdeTurno(true);
            std::cout << "Quedas atrapado y pierdes el siguiente turno.\n";
        }
        else if (celda->getTipo() == "Reabastecimiento") {
            jugadorActual.setLanzaDosDados(true);
            std::cout << "En tu proximo turno lanzaras dos dados.\n";
        }
        else {     // Efectos que modifican posición
            jugadorActual.setPosicion(posicionEfecto);
            std::cout << "Te mueves a la celda " << posicionEfecto << "\n";
        }
    }

    // Mostrar tablero actualizado
    tablero->imprimirTablero(jugadores);

    // Manejar evento aleatorio entre turnos
    manejarEventoAleatorio();

    // Pasar al siguiente jugador
    turnoActual = (turnoActual + 1) % jugadores.size();
}
// Verifica si el juego ha terminado
bool Juego::haTerminado() const {
    return juegoTerminado;
}
// Muestra el estado actual de todos los jugadores
void Juego::mostrarEstadoJuego() const {
    std::cout << "\nEstado del Juego:\n";
    for (const auto& jugador : jugadores) {
        std::cout << jugador.getNombre() << " (" << jugador.getNave() << "): ";
        std::cout << "Posicion " << jugador.getPosicion();
        // Mostrar estados especiales
        if (jugador.debePerderTurno()) {
            std::cout << " (Pierde turno)";
        }
        if (jugador.debeLanzarDosDados()) {
            std::cout << " (Lanza dos dados)";
        }

        std::cout << "\n";
    }
}