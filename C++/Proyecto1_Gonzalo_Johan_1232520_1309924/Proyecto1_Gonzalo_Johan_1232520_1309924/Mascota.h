#pragma once
#ifndef MASCOTA_H  // Guarda para evitar inclusiones múltiples
#define MASCOTA_H  

#include <string>

// Clase abstracta base para todas las mascotas
class Mascota {
protected:
    // Atributos protegidos (accesibles por clases hijas)
    std::string nombre;
    int edad;
    std::string raza;
    std::string tipo;   // Ej: "Perro", "Gato", "Conejo"                 
    std::string estadoSalud;   // Ej: "Saludable", "En tratamiento"
    bool disponibleParaAdopcion; // True si está disponible

public:
    // Constructor
    Mascota(std::string nombre, int edad, std::string raza, std::string tipo, std::string estadoSalud);

    // Destructor virtual (para liberar memoria correctamente)
    virtual ~Mascota();

    // Getters
    std::string getNombre() const;
    int getEdad() const;
    std::string getRaza() const;
    std::string getTipo() const;
    std::string getEstadoSalud() const;
    bool isDisponibleParaAdopcion() const;

    // Setters
    void setNombre(std::string nombre);
    void setEdad(int edad);
    void setRaza(std::string raza);
    void setEstadoSalud(std::string estadoSalud);
    void setDisponibleParaAdopcion(bool disponible);

    // Métodos virtuales puros (obligatorios para clases hijas)
    virtual void mostrarInformacion() const = 0;            // Muestra datos de la mascota
    virtual std::string requisitosAdopcion() const = 0;     // Reglas específicas de adopción
};

#endif