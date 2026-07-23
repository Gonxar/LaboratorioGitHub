#include "Mascota.h"
#include <iostream>

// Constructor: Inicializa los atributos
Mascota::Mascota(std::string nombre, int edad, std::string raza, std::string tipo, std::string estadoSalud)
    : nombre(nombre), edad(edad), raza(raza), tipo(tipo), estadoSalud(estadoSalud), disponibleParaAdopcion(true) {
} // Por defecto, disponible

// Destructor: Vacío (pero necesario para polimorfismo)
Mascota::~Mascota() {}

// Getters
std::string Mascota::getNombre() const { return nombre; }
int Mascota::getEdad() const { return edad; }
std::string Mascota::getRaza() const { return raza; }
std::string Mascota::getTipo() const { return tipo; }
std::string Mascota::getEstadoSalud() const { return estadoSalud; }
bool Mascota::isDisponibleParaAdopcion() const { return disponibleParaAdopcion; }

// Setters
void Mascota::setNombre(std::string nombre) { this->nombre = nombre; }
void Mascota::setEdad(int edad) { this->edad = edad; }
void Mascota::setRaza(std::string raza) { this->raza = raza; }
void Mascota::setEstadoSalud(std::string estadoSalud) { this->estadoSalud = estadoSalud; }
void Mascota::setDisponibleParaAdopcion(bool disponible) { this->disponibleParaAdopcion = disponible; }