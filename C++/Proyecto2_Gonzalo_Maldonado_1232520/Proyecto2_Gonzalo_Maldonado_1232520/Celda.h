#pragma once
#ifndef CELDA_H      // Directiva del preprocesador para verificar si CELDA_H no está definido
#define CELDA_H      // Si no está definido, lo define para evitar múltiples inclusiones

#include <string>    // Incluye la biblioteca de strings de C++

// Definición de la clase base Celda
class Celda {
protected:
    // Miembros protegidos (accesibles por clases derivadas)
    int posicion;              // Almacena la posición de la celda en el tablero
    std::string tipo;          // Almacena el tipo de celda (ej. "normal", "especial", "serpiente") 

public:
    // Constructor que toma la posición como parámetro
    Celda(int pos);
    // Destructor virtual (permite polimorfismo en la herencia)
    virtual ~Celda();
    // Método virtual puro (debe ser implementado por clases derivadas)
    // Calcula el efecto de la celda sobre la posición actual del jugador
    virtual int efecto(int posicionActual) const;
    // Método virtual para obtener el tipo de celda
    virtual std::string getTipo() const;
    // Método virtual para obtener el símbolo representativo de la celda
    virtual std::string getSimbolo() const;
    // Método para obtener la posición de la celda (no virtual)
    int getPosicion() const;
};

#endif // CELDA_H