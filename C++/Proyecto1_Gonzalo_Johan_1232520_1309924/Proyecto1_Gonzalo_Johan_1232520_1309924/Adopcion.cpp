#include "Adopcion.h"
#include <iostream>

// Constructor: inicializa mascota, adoptante y fecha (estado="iniciado" por defecto)
Adopcion::Adopcion(Mascota* mascota, Persona* adoptante, std::string fecha)
    : mascota(mascota), adoptante(adoptante), fecha(fecha), estado("iniciado") {
}

// Destructor: no libera mascota/adoptante (Refugio los gestiona)
Adopcion::~Adopcion() {
    
}

// Getters
Mascota* Adopcion::getMascota() const { return mascota; }
Persona* Adopcion::getAdoptante() const { return adoptante; }
std::string Adopcion::getFecha() const { return fecha; }
std::string Adopcion::getEstado() const { return estado; }

// Setters
void Adopcion::setEstado(std::string estado) { this->estado = estado; }

// Muestra información completa de la adopción
void Adopcion::mostrarInformacion() const {
    std::cout << "=== Informacion de Adopcion ===\n";
    std::cout << "Fecha: " << fecha << "\n";          
    std::cout << "Estado: " << estado << "\n";

    std::cout << "\n=== Informacion del Adoptante ===\n";
    adoptante->mostrarInformacion();        // Llama al método de Persona

    std::cout << "\n=== Informacion de la Mascota ===\n";
    mascota->mostrarInformacion();         // Polimorfismo: llama al método correcto
}