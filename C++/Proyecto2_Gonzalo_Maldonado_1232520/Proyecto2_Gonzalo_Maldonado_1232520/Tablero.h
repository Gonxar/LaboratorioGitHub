#pragma once
#ifndef TABLERO_H
#define TABLERO_H

#include <vector>    // Para usar std::vector
#include <memory>    // Para smart pointers (std::shared_ptr)
#include "Celda.h"   // Clase base Celda
#include "Jugador.h"   // Clase Jugador
// Clase que representa el tablero de juego
class Tablero {
private:
    // Atributos privados
    int filas;               // Número de filas para representación gráfica
    int columnas;            // Número de columnas (calculado automáticamente)
    int totalCeldas;        // Número total de celdas en el tablero
    // Matriz bidimensional de celdas (usando shared_ptr para manejo automático de memoria)
    std::vector<std::vector<std::shared_ptr<Celda>>> celdas;

public:
    // Constructor
    // Parámetros:
    // - totalCeldas: Número total de casillas en el tablero
    // - filas: Cantidad de filas para la representación visual
    Tablero(int totalCeldas, int filas);
    // Destructor
    ~Tablero();
    // Métodos públicos:
    // Inicializa el tablero creando las celdas y asignando sus posiciones
    void inicializarTablero();
    // Obtiene una celda específica por su posición
    // Parámetros:
    // - posicion: Número de celda (0-based)
    // Retorna: shared_ptr a la Celda solicitada
    std::shared_ptr<Celda> getCelda(int posicion) const;
    // Obtiene el número total de celdas
    int getTotalCeldas() const;
    // Imprime el tablero en consola mostrando las posiciones de los jugadores
    // Parámetros:
    // - jugadores: Vector con los jugadores actuales
    void imprimirTablero(const std::vector<Jugador>& jugadores) const;
    // Obtiene el número de filas del tablero
    int getFilas() const;
    // Obtiene el número de columnas del tablero (calculado automáticamente)
    int getColumnas() const;
};

#endif // TABLERO_H