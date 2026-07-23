#include "Celda.h"       // Incluye el archivo de cabecera de la clase
// Implementación del constructor
// Parámetros:
// - pos: posición de la celda en el tablero
Celda::Celda(int pos) : posicion(pos), tipo("Normal") {} // Inicializa posicion y todas las celdas base son tipo "Normal"
// Implementación del destructor
// (Vacío porque no hay recursos dinámicos que liberar)
Celda::~Celda() {}
// Implementación del efecto de la celda
// Parámetros:
// - posicionActual: posición actual del jugador
// Retorna:
// - La misma posición (celda normal no tiene efecto)
int Celda::efecto(int posicionActual) const {
    return posicionActual; // Comportamiento base: no modifica la posición
}
// Implementación de getTipo()
// Retorna:
// - El tipo de celda ("Normal" para celdas base)
std::string Celda::getTipo() const {
    return tipo;       // Devuelve el string almacenado en el atributo 'tipo'
}
// Implementación de getSimbolo()
// Retorna:
// - Un espacio en blanco como representación visual por defecto
std::string Celda::getSimbolo() const {
    return " ";     // Las celdas normales no tienen símbolo especial
}
// Implementación de getPosicion()
// Retorna:
// - La posición de esta celda en el tablero
int Celda::getPosicion() const {
    return posicion;       // Devuelve el valor del atributo 'posicion'
}