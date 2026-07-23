#include "Tablero.h"
#include "CeldaEspecial.h"
#include <iostream>
#include <iomanip>   // Para std::setw
#include <cstdlib>   // Para rand()
#include <ctime>    // Para time()
#include <algorithm>  // Para random_shuffle

// IMPLEMENTACIÓN DEL CONSTRUCTOR
Tablero::Tablero(int totalCeldas, int filas) : totalCeldas(totalCeldas), filas(filas) {
    // Validación de filas (mínimo 1)
    if (filas <= 0) {
        this->filas = 5; // Valor por defecto si no es válido
    }
    // Cálculo de columnas necesarias (redondeo hacia arriba)
    columnas = (totalCeldas + filas - 1) / filas; // Calcula columnas necesarias

    // Asegurarse de que hay suficientes columnas
    if (totalCeldas < filas * columnas) {
        columnas = (totalCeldas + filas - 1) / filas;
    }
    // Redimensionar matriz de celdas
    celdas.resize(filas, std::vector<std::shared_ptr<Celda>>(columnas));
    // Inicializar el tablero con celdas
    inicializarTablero();
}
// IMPLEMENTACIÓN DEL DESTRUCTOR
Tablero::~Tablero() {}  // Los shared_ptr se liberan automáticamente
// MÉTODO DE INICIALIZACIÓN
void Tablero::inicializarTablero() {
    srand(time(0));    // Semilla para números aleatorios

    // Primero creamos todas las celdas normales
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            int pos = i * columnas + j;   // Posición 1-based       
            if (pos < totalCeldas) {
                celdas[i][j] = std::make_shared<Celda>(pos + 1);  // Celda normal
            }
        }
    }

    // Calculamos el número máximo de celdas especiales (25% del total)
    int maxEspeciales = totalCeldas * 0.25;
    int especialesColocadas = 0;

    // Vector de posiciones disponibles para celdas especiales (excluyendo inicio y fin)
    std::vector<int> posicionesDisponibles;
    for (int i = 2; i <= totalCeldas - 1; ++i) {
        posicionesDisponibles.push_back(i);
    }
    std::random_shuffle(posicionesDisponibles.begin(), posicionesDisponibles.end());

    // Colocar al menos una de cada tipo especial
    if (totalCeldas >= 6) { // Necesitamos al menos 6 celdas para colocar todas las especiales
        // Agujero Negro (retrocede jugador)
        int posAN = posicionesDisponibles.back();
        posicionesDisponibles.pop_back();
        int filaAN = (posAN - 1) / columnas;
        int colAN = (posAN - 1) % columnas;
        celdas[filaAN][colAN] = std::make_shared<AgujeroNegro>(posAN, 3 + rand() % 3); // Retrocede 3-5 celdas
        especialesColocadas++;

        // Agujero de Gusano (teletransporte - necesita par)
        if (posicionesDisponibles.size() >= 2) {
            int posAG1 = posicionesDisponibles.back();
            posicionesDisponibles.pop_back();
            int posAG2 = posicionesDisponibles.back();
            posicionesDisponibles.pop_back();
            
            int filaAG1 = (posAG1 - 1) / columnas;
            int colAG1 = (posAG1 - 1) % columnas;
            int filaAG2 = (posAG2 - 1) / columnas;
            int colAG2 = (posAG2 - 1) % columnas;
            // Crear par de agujeros conectados
            celdas[filaAG1][colAG1] = std::make_shared<AgujeroGusano>(posAG1, posAG2);
            celdas[filaAG2][colAG2] = std::make_shared<AgujeroGusano>(posAG2, posAG1);
            especialesColocadas += 2;
        }

        // Portal de Velocidad (avance rápido)
        int posPV = posicionesDisponibles.back();
        posicionesDisponibles.pop_back();
        int filaPV = (posPV - 1) / columnas;
        int colPV = (posPV - 1) % columnas;
        celdas[filaPV][colPV] = std::make_shared<PortalVelocidad>(posPV, 5 + rand() % 6); // Avanza 5-10 celdas
        especialesColocadas++;

        // Campo de Asteroides (pierde turno)
        int posCA = posicionesDisponibles.back();
        posicionesDisponibles.pop_back();
        int filaCA = (posCA - 1) / columnas;
        int colCA = (posCA - 1) % columnas;
        celdas[filaCA][colCA] = std::make_shared<CampoAsteroides>(posCA);
        especialesColocadas++;

        // Reabastecimiento (lanza dos dados)
        int posRB = posicionesDisponibles.back();
        posicionesDisponibles.pop_back();
        int filaRB = (posRB - 1) / columnas;
        int colRB = (posRB - 1) % columnas;
        celdas[filaRB][colRB] = std::make_shared<Reabastecimiento>(posRB);
        especialesColocadas++;
    }

    // Colocar el resto de celdas especiales hasta alcanzar el 25%
    while (especialesColocadas < maxEspeciales && !posicionesDisponibles.empty()) {
        int pos = posicionesDisponibles.back();
        posicionesDisponibles.pop_back();
        int fila = (pos - 1) / columnas;
        int col = (pos - 1) % columnas;
        // Elegir tipo de celda especial aleatoriamente
        int tipo = rand() % 5;
        switch (tipo) {
        case 0:  // Agujero Negro
            celdas[fila][col] = std::make_shared<AgujeroNegro>(pos, 2 + rand() % 4);
            break;
        case 1:    
            // Para agujeros de gusano, necesitamos pares
            if (!posicionesDisponibles.empty()) {
                int pos2 = posicionesDisponibles.back();
                posicionesDisponibles.pop_back();
                int fila2 = (pos2 - 1) / columnas;
                int col2 = (pos2 - 1) % columnas;
                celdas[fila][col] = std::make_shared<AgujeroGusano>(pos, pos2);
                celdas[fila2][col2] = std::make_shared<AgujeroGusano>(pos2, pos);
                especialesColocadas += 2;
            }
            break;
        case 2:  // Portal de Velocidad
            celdas[fila][col] = std::make_shared<PortalVelocidad>(pos, 4 + rand() % 7);
            break;
        case 3:  // Campo de Asteroides
            celdas[fila][col] = std::make_shared<CampoAsteroides>(pos);
            break;
        case 4:   // Reabastecimiento
            celdas[fila][col] = std::make_shared<Reabastecimiento>(pos);
            break;
        }
        especialesColocadas++;
    }
}
// MÉTODOS DE ACCESO
// Obtiene una celda por su posición (1-based)
std::shared_ptr<Celda> Tablero::getCelda(int posicion) const {
    if (posicion < 1 || posicion > totalCeldas) {
        return nullptr;  // Posición inválida
    }
    // Convertir posición a coordenadas de matriz
    int fila = (posicion - 1) / columnas;
    int col = (posicion - 1) % columnas;

    return celdas[fila][col];
}
// Devuelve el número total de celdas
int Tablero::getTotalCeldas() const {
    return totalCeldas;
}
// MÉTODO DE VISUALIZACIÓN
void Tablero::imprimirTablero(const std::vector<Jugador>& jugadores) const {
    // Primero determinamos qué jugadores están en cada celda
    std::vector<std::vector<std::string>> contenidoCeldas(filas, std::vector<std::string>(columnas));

    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            int pos = i * columnas + j + 1;
            if (pos > totalCeldas) {
                contenidoCeldas[i][j] = "   ";    // Celda vacía
                continue;
            }

            // Obtener símbolo de la celda
            std::string simboloCelda = celdas[i][j]->getSimbolo();

            // Verificar si hay jugadores en esta celda
            std::string jugadoresEnCelda;
            for (const auto& jugador : jugadores) {
                if (jugador.getPosicion() == pos) {
                    jugadoresEnCelda += jugador.getSimbolo();   // Símbolo del jugador
                }
            }

            // Combinar símbolo de celda y jugadores
            if (!jugadoresEnCelda.empty()) {
                if (simboloCelda != " ") {
                    contenidoCeldas[i][j] = simboloCelda + jugadoresEnCelda;
                }
                else {
                    contenidoCeldas[i][j] = jugadoresEnCelda;
                }
            }
            else {
                contenidoCeldas[i][j] = simboloCelda;
            }

            // Asegurarse de que tenga al menos 2 caracteres
            if (contenidoCeldas[i][j].length() < 2) {
                contenidoCeldas[i][j] = " " + contenidoCeldas[i][j]; 
            }

            // Añadir número de celda
            contenidoCeldas[i][j] = std::to_string(pos) + ":" + contenidoCeldas[i][j];
        }
    }

    // Imprimir el tablero
    std::cout << "\nTablero Actual:\n";
    for (int i = 0; i < filas; ++i) {
        // Imprimir fila superior del borde
        for (int j = 0; j < columnas; ++j) {
            std::cout << "+--------";
        }
        std::cout << "+\n";

        // Imprimir contenido de la celda
        for (int j = 0; j < columnas; ++j) {
            std::cout << "| " << std::setw(6) << std::left << contenidoCeldas[i][j] << " ";
        }
        std::cout << "|\n";
    }

    // Imprimir última fila del borde
    for (int j = 0; j < columnas; ++j) {
        std::cout << "+--------";
    }
    std::cout << "+\n";

    // Leyenda
    std::cout << "\nLeyenda:\n";
    std::cout << "AN: Agujero Negro, AG: Agujero de Gusano, PV: Portal de Velocidad\n";
    std::cout << "CA: Campo de Asteroides, RB: Reabastecimiento\n";
    std::cout << "Jugadores: Primera letra del nombre de cada jugador\n\n";
}
// Devuelve el número de filas
int Tablero::getFilas() const {
    return filas;
}
// Devuelve el número de columnas
int Tablero::getColumnas() const {
    return columnas;
}