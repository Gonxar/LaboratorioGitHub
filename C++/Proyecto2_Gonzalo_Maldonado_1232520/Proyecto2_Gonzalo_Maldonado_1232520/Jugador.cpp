#include "Jugador.h"

//IMPLEMENTACIÓN DEL CONSTRUCTOR
// Constructor de Jugador
// Parámetros:
// - nombre: Nombre del jugador (referencia constante para evitar duplicado)
// - nave: Tipo de nave del jugador

Jugador::Jugador(const std::string& nombre, const std::string& nave) 
    : nombre(nombre), nave(nave), posicion(0), pierdeTurno(false), lanzaDosDados(false) {  // Inicializa nombre // Inicializa nave // Empieza en posición 0 (inicio del tablero) // Inicialmente no pierde turno // Inicialmente no lanza dos dados   
    // Generación automática del símbolo del jugador:
    // Generar símbolo como la primera letra del nombre en mayúscula
    if (!nombre.empty()) {
        simbolo = toupper(nombre[0]);   // toupper convierte a mayúscula
    }
    else {
        simbolo = '?';  // Valor por defecto si no hay nombre
    }
}
//MÉTODOS DE MOVIMIENTO Y POSICIÓN
// Mueve al jugador una cantidad relativa de casillas
// Parámetros:
// - cantidad: Número de casillas a avanzar (puede ser negativo para retroceder)
void Jugador::mover(int cantidad) {
    posicion += cantidad;    // Modificación relativa de la posición
}
// Establece la posición absoluta del jugador
// (Usado para efectos especiales como teletransporte)
void Jugador::setPosicion(int nuevaPosicion) {
    posicion = nuevaPosicion;  // Asignación absoluta
}
// Obtiene la posición actual del jugador
int Jugador::getPosicion() const {
    return posicion; // Devuelve duplicado del valor
}
//MÉTODOS DE ACCESO (GETTERS)
// Devuelve el nombre del jugador
std::string Jugador::getNombre() const {
    return nombre; // Devuelve duplicado del string
}
// Devuelve el tipo de nave del jugador
std::string Jugador::getNave() const {
    return nave;   // Devuelve copia del string
}
// Devuelve el símbolo representativo del jugador
char Jugador::getSimbolo() const {
    return simbolo; // Devuelve duplicado del char
}
//MÉTODOS PARA EFECTOS ESPECIALES
// Indica si el jugador debe perder su turno
bool Jugador::debePerderTurno() const {
    return pierdeTurno; // Devuelve estado actual
}
// Establece si el jugador pierde turno
// (Usado por efectos como Campo de Asteroides)
void Jugador::setPierdeTurno(bool valor) {
    pierdeTurno = valor;  // Asigna nuevo valor
}
// Indica si el jugador debe lanzar dos dados
bool Jugador::debeLanzarDosDados() const {
    return lanzaDosDados;   // Devuelve estado actual
}
// Establece si el jugador lanza dos dados
// (Usado por efectos como Reabastecimiento)
void Jugador::setLanzaDosDados(bool valor) {
    lanzaDosDados = valor;  // Asigna nuevo valor
}         