#pragma once
#ifndef JUEGO_H
#define JUEGO_H

#include <vector>     // Para usar std::vector
#include <memory>     // Para smart pointers (std::unique_ptr)
#include "Jugador.h"  // Clase Jugador
#include "Tablero.h"  // Clase Tablero

// Clase principal que controla la lógica del juego
class Juego {
private:
    // Miembros privados (encapsulamiento)
    std::vector<Jugador> jugadores;      // Lista de jugadores participantes
    std::unique_ptr<Tablero> tablero;    // Puntero inteligente al tablero (gestión automática de memoria)
    int carasDado;                       // Número de caras del dado (ej. 6 para dado estándar)  
    int turnoActual;                    // Índice del jugador cuyo turno es actual
    bool juegoTerminado;                // Flag para controlar el estado del juego
    // Métodos privados (solo accesibles desde dentro de la clase)
    int lanzarDado() const;                // Simula el lanzamiento del dado
    void manejarEventoAleatorio();         // Gestiona eventos aleatorios durante el juego

public:
    // Constructor principal
    // Parámetros:
    // - numJugadores: Cantidad de jugadores
    // - totalCeldas: Número total de celdas en el tablero
    // - filasTablero: Filas para representación visual
    // - carasDado: Caras del dado (6 por defecto)
    Juego(int numJugadores, int totalCeldas, int filasTablero, int carasDado);
    // Destructor
    ~Juego();
    // Métodos públicos (interfaz del juego)
    void iniciarJuego();        // Inicializa y comienza el juego
    void siguienteTurno();      // Avanza al siguiente turno de juego
    bool haTerminado() const;   // Verifica si el juego ha concluido
    void mostrarEstadoJuego() const;     // Muestra el estado actual del juego
};

#endif // JUEGO_H