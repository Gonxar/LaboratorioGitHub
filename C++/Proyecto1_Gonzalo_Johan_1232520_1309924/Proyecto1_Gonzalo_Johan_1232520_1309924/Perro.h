#pragma once
#ifndef PERRO_H
#define PERRO_H

#include "Mascota.h"

// Clase derivada para perros
class Perro : public Mascota {
private:
    bool vacunado;   // Atributo específico de Perro

public:
    // Constructor: Llama al constructor de Mascota y añade 'vacunado'
    Perro(std::string nombre, int edad, std::string raza, std::string estadoSalud, bool vacunado);
    // Destructor
    ~Perro();

    // Getter/Setter específico
    bool isVacunado() const;
    void setVacunado(bool vacunado);

    // Implementación de métodos virtuales
    void mostrarInformacion() const override;  // Override indica que sobrescribe el método
    std::string requisitosAdopcion() const override;
};

#endif