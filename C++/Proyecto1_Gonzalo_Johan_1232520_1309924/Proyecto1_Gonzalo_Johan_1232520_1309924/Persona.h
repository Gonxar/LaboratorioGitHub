#pragma once
#ifndef PERSONA_H
#define PERSONA_H

#include <string>

// Clase para almacenar datos del adoptante
class Persona {
private:
    std::string nombre;
    std::string direccion;
    std::string telefono;
    std::string email;

public:
    // Constructor: inicializa todos los atributos
    Persona(std::string nombre, std::string direccion, std::string telefono, std::string email);
    ~Persona();

    // Getters
    std::string getNombre() const;
    std::string getDireccion() const;
    std::string getTelefono() const;
    std::string getEmail() const;

    // Setters
    void setNombre(std::string nombre);
    void setDireccion(std::string direccion);
    void setTelefono(std::string telefono);
    void setEmail(std::string email);

    // Muestra la información de la persona
    void mostrarInformacion() const;
};

#endif