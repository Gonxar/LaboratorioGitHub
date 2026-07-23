#pragma once
#ifndef ADOPCION_H
#define ADOPCION_H

#include "Mascota.h"
#include "Persona.h"
#include <string>

// Clase que gestiona el proceso de adopción (une Mascota y Persona)
class Adopcion {
private:
    Mascota* mascota;       // Puntero a la mascota adoptada
    Persona* adoptante;    // Puntero al adoptante
    std::string fecha;    // Fecha de adopción (ej: "01/01/2023") 
    std::string estado;  // "iniciado", "en proceso", "finalizado", "anulado"

public:
    // Constructor: vincula mascota, adoptante y fecha
    Adopcion(Mascota* mascota, Persona* adoptante, std::string fecha);

    // Destructor: no libera mascota/adoptante (los maneja Refugio)
    ~Adopcion();

    // Getters
    Mascota* getMascota() const;          // Devuelve puntero a la mascota
    Persona* getAdoptante() const;       // Devuelve puntero al adoptante
    std::string getFecha() const;       // Devuelve la fecha
    std::string getEstado() const;     // Devuelve el estado

    // Setters
    void setEstado(std::string estado);   // Actualiza el estado

    // Muestra toda la información de la adopción
    void mostrarInformacion() const;
};

#endif