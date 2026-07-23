#pragma once
#ifndef GATO_H
#define GATO_H

#include "Mascota.h"

// Clase derivada para gatos (hereda de Mascota)
class Gato : public Mascota {
private:
    bool vacunado;    // Atributo específico: si el gato está vacunado

public:
    // Constructor: llama al constructor base de Mascota y añade 'vacunado'
    Gato(std::string nombre, int edad, std::string raza, std::string estadoSalud, bool vacunado);

    // Destructor
    ~Gato();

    // Getter/Setter específico
    bool isVacunado() const;
    void setVacunado(bool vacunado);

    // Métodos override (obligatorios por Mascota)
    void mostrarInformacion() const override;              // Muestra info del gato
    std::string requisitosAdopcion() const override;       // Reglas de adopción
};

#endif