#include "Refugio.h"
#include <iostream>

// Constructor: inicializa vectores vacíos
Refugio::Refugio() {}

// Destructor: libera memoria de mascotas y adopciones
Refugio::~Refugio() {
    // Liberar mascotas
    for (auto mascota : mascotas) {
        delete mascota;
    }

    // Liberar adopciones
    for (auto adopcion : adopciones) {
        delete adopcion;    // Llama al destructor de Adopcion
    }
}

// Métodos para mascotas

// Agrega una mascota al vector
void Refugio::agregarMascota(Mascota* mascota) {
    mascotas.push_back(mascota);
}

// Elimina una mascota por índice (y libera memoria)
void Refugio::eliminarMascota(int indice) {
    if (indice >= 0 && indice < mascotas.size()) {
        delete mascotas[indice];                         // Libera memoria
        mascotas.erase(mascotas.begin() + indice);       // Elimina del vector
    }
}

// Muestra todas las mascotas (con polimorfismo)
void Refugio::mostrarMascotas() const {
    if (mascotas.empty()) {
        std::cout << "No hay mascotas registradas en el refugio.\n";
        return;
    }

    for (size_t i = 0; i < mascotas.size(); ++i) {
        std::cout << "=== Mascota #" << i + 1 << " ===\n";
        mascotas[i]->mostrarInformacion();
        std::cout << "Requisitos de adopcion: " << mascotas[i]->requisitosAdopcion() << "\n\n";
    }
}

// Muestra solo mascotas disponibles para adopción
void Refugio::mostrarMascotasDisponibles() const {
    bool hayDisponibles = false;

    for (size_t i = 0; i < mascotas.size(); ++i) {
        if (mascotas[i]->isDisponibleParaAdopcion()) {
            hayDisponibles = true;
            std::cout << "=== Mascota #" << i + 1 << " ===\n";
            mascotas[i]->mostrarInformacion();
            std::cout << "Requisitos de adopcion: " << mascotas[i]->requisitosAdopcion() << "\n\n";
        }
    }

    if (!hayDisponibles) {
        std::cout << "No hay mascotas disponibles para adopcion en este momento.\n";
    }
}

// Getter de mascota por índice (devuelve nullptr si no existe)
Mascota* Refugio::obtenerMascota(int indice) {
    if (indice >= 0 && indice < mascotas.size()) {
        return mascotas[indice];
    }
    return nullptr;
}

// Devuelve el número total de mascotas
int Refugio::cantidadMascotas() const {
    return mascotas.size();
}

// Métodos para adopciones

// Registra una adopción y marca la mascota como no disponible
void Refugio::registrarAdopcion(Adopcion* adopcion) {
    adopcion->getMascota()->setDisponibleParaAdopcion(false);      // Actualiza estado
    adopciones.push_back(adopcion);                                // Añade al vector
}

// Muestra todas las adopciones
void Refugio::mostrarAdopciones() const {
    if (adopciones.empty()) {
        std::cout << "No hay adopciones registradas.\n";
        return;
    }

    for (size_t i = 0; i < adopciones.size(); ++i) {
        std::cout << "=== Adopcion #" << i + 1 << " ===\n";
        adopciones[i]->mostrarInformacion();
        std::cout << "\n";
    }
}

// Getter de adopción por índice (devuelve nullptr si no existe)
Adopcion* Refugio::obtenerAdopcion(int indice) {
    if (indice >= 0 && indice < adopciones.size()) {
        return adopciones[indice];
    }
    return nullptr;
}

// Devuelve el número total de adopciones
int Refugio::cantidadAdopciones() const {
    return adopciones.size();
}