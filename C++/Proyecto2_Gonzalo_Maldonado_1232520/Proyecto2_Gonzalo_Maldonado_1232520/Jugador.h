#pragma once
#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>       // Para usar std::string
// Clase que representa a un jugador en el juego
class Jugador {
private:
    // Atributos privados (encapsulamiento)
    std::string nombre;    // Nombre del jugador
    std::string nave;      // Tipo de nave asociada
    int posicion;          // Posición actual en el tablero (0-based)
    bool pierdeTurno;      // Flag para perder turno (efecto de alguna celda)
    bool lanzaDosDados;    // Flag para lanzamiento doble (efecto de alguna celda)
    char simbolo;        // Símbolo único para representación visual (generado automaticamente)

public:
    // Constructor
    // Parámetros:
    // - nombre: Identificador del jugador
    // - nave: Tipo de nave espacial asociada
    Jugador(const std::string& nombre, const std::string& nave);
    // Métodos de movimiento y posición
    void mover(int cantidad);        // Mueve al jugador 'cantidad' casillas
    void setPosicion(int nuevaPosicion);       // Establece posición directamente (para efectos especiales)
    int getPosicion() const;                // Obtiene posición actual
    // Getters de atributos básicos
    std::string getNombre() const;         // Devuelve el nombre del jugador
    std::string getNave() const;           // Devuelve el tipo de nave
    char getSimbolo() const;              // Devuelve el símbolo representativo
    // Métodos para efectos especiales
    bool debePerderTurno() const;            // Indica si el jugador pierde el turno
    void setPierdeTurno(bool valor);         // Activa/desactiva perder turno
    bool debeLanzarDosDados() const;         // Indica si debe lanzar dos dados 
    void setLanzaDosDados(bool valor);       // Activa/desactiva lanzamiento doble
};

#endif // JUGADOR_H