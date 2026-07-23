#include "Persona.h"
#include <iostream>

// Constructor: inicializa todos los datos del adoptante
Persona::Persona(std::string nombre, std::string direccion, std::string telefono, std::string email)
    : nombre(nombre), direccion(direccion), telefono(telefono), email(email) {
}

// Destructor: no hay recursos dinámicos que liberar
Persona::~Persona() {}

// Getters
std::string Persona::getNombre() const { return nombre; }
std::string Persona::getDireccion() const { return direccion; }
std::string Persona::getTelefono() const { return telefono; }
std::string Persona::getEmail() const { return email; }

// Setters
void Persona::setNombre(std::string nombre) { this->nombre = nombre; }
void Persona::setDireccion(std::string direccion) { this->direccion = direccion; }
void Persona::setTelefono(std::string telefono) { this->telefono = telefono; }
void Persona::setEmail(std::string email) { this->email = email; }

// Muestra la información de la persona en consola
void Persona::mostrarInformacion() const {
    std::cout << "Nombre: " << nombre << "\n";
    std::cout << "Direccion: " << direccion << "\n";
    std::cout << "Telefono: " << telefono << "\n";
    std::cout << "Email: " << email << "\n";
}