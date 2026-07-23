#include "Gato.h"
#include <iostream>

// Constructor: inicializa Mascota con tipo "Gato" y el atributo vacunado
Gato::Gato(std::string nombre, int edad, std::string raza, std::string estadoSalud, bool vacunado)
    : Mascota(nombre, edad, raza, "Gato", estadoSalud), vacunado(vacunado) {
}

// Destructor: no necesita liberar recursos adicionales aquí
Gato::~Gato() {}

// Getter: devuelve si el gato está vacunado
bool Gato::isVacunado() const { return vacunado; }

// Setter: actualiza el estado de vacunación
void Gato::setVacunado(bool vacunado) { this->vacunado = vacunado; }

// Muestra toda la información del gato (override de Mascota)
void Gato::mostrarInformacion() const {
    std::cout << "Tipo: Gato\n";
    std::cout << "Nombre: " << getNombre() << "\n";            // Heredado de Mascota
    std::cout << "Edad: " << getEdad() << " anios\n";
    std::cout << "Raza: " << getRaza() << "\n";
    std::cout << "Estado de salud: " << getEstadoSalud() << "\n";
    std::cout << "Vacunado: " << (vacunado ? "Si" : "No") << "\n";       // Operador ternario
    std::cout << "Disponible para adopcion: " << (isDisponibleParaAdopcion() ? "Si" : "No") << "\n";
}

// Devuelve los requisitos específicos para adoptar un gato
std::string Gato::requisitosAdopcion() const {
    return "Vacunacion opcional para gatos";
}