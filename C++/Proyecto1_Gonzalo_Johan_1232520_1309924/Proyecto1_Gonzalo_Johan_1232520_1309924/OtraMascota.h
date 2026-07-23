#pragma once
#ifndef OTRAMASCOTA_H
#define OTRAMASCOTA_H

#include "Mascota.h"

// Clase derivada para mascotas que no son perros ni gatos (ej: conejos, pájaros)
class OtraMascota : public Mascota {
private:
    bool revisionVeterinaria;    // Atributo específico: si pasó revisión

public:
    // Constructor: incluye 'tipo' personalizado (ej: "Conejo") y 'revisionVeterinaria'
    OtraMascota(std::string nombre, int edad, std::string raza, std::string tipo, std::string estadoSalud, bool revisionVeterinaria);
    ~OtraMascota();

    // Getter/Setter específico
    bool hasRevisionVeterinaria() const;
    void setRevisionVeterinaria(bool revision);

    // Métodos override
    void mostrarInformacion() const override;
    std::string requisitosAdopcion() const override;
};

#endif