#include "OtraMascota.h"
#include <iostream>

// Constructor: inicializa Mascota con tipo personalizado y revisión veterinaria
OtraMascota::OtraMascota(std::string nombre, int edad, std::string raza, std::string tipo,
    std::string estadoSalud, bool revisionVeterinaria)
    : Mascota(nombre, edad, raza, tipo, estadoSalud), revisionVeterinaria(revisionVeterinaria) {
}

// Destructor
OtraMascota::~OtraMascota() {}

// Getter: devuelve si tiene revisión veterinaria
bool OtraMascota::hasRevisionVeterinaria() const { return revisionVeterinaria; }

// Setter: actualiza el estado de revisión
void OtraMascota::setRevisionVeterinaria(bool revision) { this->revisionVeterinaria = revision; }

// Muestra información de la mascota (override)
void OtraMascota::mostrarInformacion() const {
    std::cout << "Tipo: " << getTipo() << "\n";          // Tipo personalizado (ej: "Conejo")
    std::cout << "Nombre: " << getNombre() << "\n";
    std::cout << "Edad: " << getEdad() << " anios\n";
    std::cout << "Raza: " << getRaza() << "\n";
    std::cout << "Estado de salud: " << getEstadoSalud() << "\n";
    std::cout << "Revision veterinaria: " << (revisionVeterinaria ? "Completada" : "Pendiente") << "\n";
    std::cout << "Disponible para adopcion: " << (isDisponibleParaAdopcion() ? "Si" : "No") << "\n";
}

// Devuelve requisitos específicos para otras mascotas
std::string OtraMascota::requisitosAdopcion() const {
    return "Revision veterinaria previa obligatoria para " + getTipo();
}