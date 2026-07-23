#include "CeldaEspecial.h"
//IMPLEMENTACIÓN CELDAESPECIAL
// Constructor de CeldaEspecial
// Parámetros:
// - pos: Posición en el tablero (delegado a Celda)
// - tipo: Tipo de celda especial (ej. "Agujero Negro")
// - simbolo: Símbolo visual para representación (ej. "AN")
CeldaEspecial::CeldaEspecial(int pos, const std::string& tipo, const std::string& simbolo)
    : Celda(pos), simbolo(simbolo) {       // Llama al constructor de Celda y inicializa el simbolo
    this->tipo = tipo;                    // Sobrescribe el tipo (originalmente "Normal" en Celda)
}
// Destructor (no necesita liberar recursos)
CeldaEspecial::~CeldaEspecial() {}
// Devuelve el símbolo de la celda especial
std::string CeldaEspecial::getSimbolo() const {
    return simbolo;      // Retorna el símbolo almacenado
}

// Implementación de AgujeroNegro
// Constructor específico para Agujero Negro
// Parámetros:
// - pos: Posición en el tablero
// - retroceso: Casillas que hará retroceder al jugador

AgujeroNegro::AgujeroNegro(int pos, int retroceso)
    : CeldaEspecial(pos, "Agujero Negro", "AN"), retroceso(retroceso) {   // Pasa tipo y símbolo fijos y inicializa atributo especifico
}
// Efecto: Hace retroceder al jugador
int AgujeroNegro::efecto(int posicionActual) const {
    return posicionActual - retroceso;      // Resta el retroceso a la posición
}

// Implementación de AgujeroGusano
// Constructor específico para Agujero de Gusano
AgujeroGusano::AgujeroGusano(int pos, int destino)
    : CeldaEspecial(pos, "Agujero de Gusano", "AG"), destino(destino) {    // Inicializa posición destino
}
// Efecto: Teletransporta al jugador a posición fija
int AgujeroGusano::efecto(int posicionActual) const {
    return destino;    // Ignora posición actual, devuelve posición destino
}

// Implementación de PortalVelocidad
PortalVelocidad::PortalVelocidad(int pos, int avance)
    : CeldaEspecial(pos, "Portal de Velocidad", "PV"), avance(avance) {  // Inicializa casillas a avanzar
}
// Efecto: Hace avanzar al jugador
int PortalVelocidad::efecto(int posicionActual) const {
    return posicionActual + avance;   // Suma el avance a la posición
}

// Implementación de CampoAsteroides
CampoAsteroides::CampoAsteroides(int pos)
    : CeldaEspecial(pos, "Campo de Asteroides", "CA") {  // No necesita atributos adicionales
}
// Efecto: La posición no cambia (pero el jugador pierde turno)
// Esta lógica se manejará en la clase Juego
int CampoAsteroides::efecto(int posicionActual) const {
    return posicionActual; // El efecto se maneja en el juego (pierde turno)
}

// Implementación de Reabastecimiento
Reabastecimiento::Reabastecimiento(int pos)
    : CeldaEspecial(pos, "Reabastecimiento", "RB") {   // No necesita atributos adicionales
}
// Efecto: La posición no cambia (pero el jugador lanza dos dados)
// Esta lógica se manejará en la clase Juego
int Reabastecimiento::efecto(int posicionActual) const {
    return posicionActual; // El efecto se maneja en el juego (lanza dos dados)
}