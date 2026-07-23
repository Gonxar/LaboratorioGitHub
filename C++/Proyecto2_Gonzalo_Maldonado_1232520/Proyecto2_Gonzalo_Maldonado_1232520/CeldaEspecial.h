#pragma once
#ifndef CELDA_ESPECIAL_H
#define CELDA_ESPECIAL_H

#include "Celda.h"       // Incluye la clase base Celda
#include <string>        // Biblioteca para manejo de strings

// Clase derivada de Celda para celdas con comportamientos especiales
class CeldaEspecial : public Celda {
protected:
    std::string simbolo;    // Símbolo visual que representa la celda especial

public:
    // Constructor con parámetros:
    // pos = posición en el tablero
    // tipo = tipo de celda especial
    // simbolo = representación visual
    CeldaEspecial(int pos, const std::string& tipo, const std::string& simbolo);
    // Destructor virtual (para polimorfismo)
    virtual ~CeldaEspecial();
    // Sobrescribe el método getSimbolo() de la clase base
    std::string getSimbolo() const override;
};
// Clases derivadas de CeldaEspecial (implementan efectos concretos)
// Celda que hace retroceder al jugador
class AgujeroNegro : public CeldaEspecial {
private:
    int retroceso;    // Cantidad de casillas a retroceder

public:
    // Constructor específico
    AgujeroNegro(int pos, int retroceso);
    // Implementa el efecto de retroceso
    int efecto(int posicionActual) const override;
};
// Celda que teletransporta al jugador
class AgujeroGusano : public CeldaEspecial {
private:
    int destino;    // Posición de teletransporte

public:
    // Constructor específico
    AgujeroGusano(int pos, int destino);
    // Implementa el efecto de teletransporte
    int efecto(int posicionActual) const override;
};
// Celda que hace avanzar al jugador
class PortalVelocidad : public CeldaEspecial {
private:
    int avance;    // Cantidad de casillas a avanzar

public:
    // Constructor específico
    PortalVelocidad(int pos, int avance);
    // Implementa el efecto de avance rápido
    int efecto(int posicionActual) const override;
};
// Celda que probablemente penaliza al jugador
class CampoAsteroides : public CeldaEspecial {
public:
    // Constructor
    CampoAsteroides(int pos);
    // Implementa el efecto específico (probable penalización)
    int efecto(int posicionActual) const override;
};
// Celda que probablemente beneficia al jugador
class Reabastecimiento : public CeldaEspecial {
public:
    // Constructor
    Reabastecimiento(int pos);
    // Implementa el efecto beneficioso
    int efecto(int posicionActual) const override;
};

#endif // CELDA_ESPECIAL_H