#include "Perro.h"
#include <iostream>

// Constructor: Inicializa Mascota con tipo "Perro" y añade vacunado
Perro::Perro(std::string nombre, int edad, std::string raza, std::string estadoSalud, bool vacunado)
    : Mascota(nombre, edad, raza, "Perro", estadoSalud), vacunado(vacunado) {
}

// Destructor
Perro::~Perro() {}

// Getter/Setter
bool Perro::isVacunado() const { return vacunado; }
void Perro::setVacunado(bool vacunado) { this->vacunado = vacunado; }

// Muestra información específica de Perro + información base de Mascota
void Perro::mostrarInformacion() const {
    std::cout << "Tipo: Perro\n";
    std::cout << "Nombre: " << getNombre() << "\n";        // Llama a getNombre() de Mascota
    std::cout << "Edad: " << getEdad() << " anios\n";
    std::cout << "Raza: " << getRaza() << "\n";
    std::cout << "Estado de salud: " << getEstadoSalud() << "\n";
    std::cout << "Vacunado: " << (vacunado ? "Si" : "No") << "\n";    // Operador ternario
    std::cout << "Disponible para adopcion: " << (isDisponibleParaAdopcion() ? "Si" : "No") << "\n";
}

// Regla específica para adoptar un perro
std::string Perro::requisitosAdopcion() const {
    return "Vacunacion obligatoria para perros";
}