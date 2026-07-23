#pragma once
#ifndef REFUGIO_H
#define REFUGIO_H

#include "Mascota.h"
#include "Adopcion.h"
#include <vector>       // Para arreglos dinámicos

// Clase principal que gestiona mascotas y adopciones
class Refugio {
private:
    std::vector<Mascota*> mascotas;        // Lista de mascotas en el refugio
    std::vector<Adopcion*> adopciones;     // Lista de adopciones registradas

public:
    Refugio();    // Constructor
    ~Refugio();   // Destructor (libera memoria)

    // Métodos para mascotas
    void agregarMascota(Mascota* mascota);         // Añade una mascota
    void eliminarMascota(int indice);             // Elimina por índice
    void mostrarMascotas() const;                 // Muestra todas
    void mostrarMascotasDisponibles() const;     // Solo disponibles
    Mascota* obtenerMascota(int indice);        // Getter por índice
    int cantidadMascotas() const;              // Total de mascotas

    // Métodos para adopciones
    void registrarAdopcion(Adopcion* adopcion);    // Registra una adopción
    void mostrarAdopciones() const;                // Muestra todas
    Adopcion* obtenerAdopcion(int indice);         // Getter por índice
    int cantidadAdopciones() const;                // Total de adopciones
};

#endif