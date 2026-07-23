//PROYECTO 1 DE PROGRAMACIÓN AVANZADA
//GONZALO ALEJANDRO MALDONADO ORREGO (1232520) y JOHAN EDUARDO ESCOBAR MANZANEROS (1309924)

#include <iostream>
#include <string>
#include <limits>                // Para limpiar el buffer de entrada
#include "Refugio.h"
#include "Perro.h"
#include "Gato.h"
#include "OtraMascota.h"
#include "Persona.h"

// Función para limpiar el buffer de entrada (evita problemas con cin)
static void limpiarBuffer() {
    std::cin.clear();     // Limpia errores de entrada
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');     // Descarta lo que haya en el buffer
}

// Muestra el menú principal
static void mostrarMenuPrincipal() {
    std::cout << "\n=== SISTEMA DE GESTION DE ADOPCION DE MASCOTAS ===\n";
    std::cout << "1. Agregar una nueva mascota\n";
    std::cout << "2. Eliminar una mascota existente\n";
    std::cout << "3. Ver una mascota\n";
    std::cout << "4. Mostrar todas las mascotas\n";
    std::cout << "5. Registrar adopcion\n";
    std::cout << "6. Ver un proceso de adopcion\n";
    std::cout << "7. Mostrar todas las adopciones\n";
    std::cout << "8. Salir\n";
    std::cout << "Seleccione una opcion: ";
}

// ====================================
// Funciones para cada opción del menú
// ====================================


// Opción 1: Agregar una nueva mascota
static void menuAgregarMascota(Refugio& refugio) {
    std::string nombre, raza, estadoSalud, tipo;
    int edad;
    bool vacunado, revisionVeterinaria;

    std::cout << "\n=== AGREGAR MASCOTA ===\n";
    // Solicitar datos generales
    std::cout << "Nombre: ";
    std::getline(std::cin, nombre);

    std::cout << "Edad: ";
    while (!(std::cin >> edad) || edad < 0) {            // Validar que la edad sea un número positivo
        std::cout << "Edad invalida. Ingrese un numero positivo: ";
        limpiarBuffer();
    }
    limpiarBuffer();     // Limpiar buffer después de leer un número

    std::cout << "Raza: ";
    std::getline(std::cin, raza);

    std::cout << "Estado de salud: ";
    std::getline(std::cin, estadoSalud);

    // Seleccionar tipo de mascota
    std::cout << "Tipo de mascota (1. Perro, 2. Gato, 3. Otro): ";
    int opcionTipo;
    while (!(std::cin >> opcionTipo) || opcionTipo < 1 || opcionTipo > 3) {         // Validar opción
        std::cout << "Opcion invalida. Ingrese 1, 2 o 3: ";
        limpiarBuffer();
    }
    limpiarBuffer();

    Mascota* nuevaMascota = nullptr;        // Puntero a la nueva mascota

    // Crear la mascota según el tipo seleccionado
    switch (opcionTipo) {
    case 1: // Perro
        std::cout << "¿Esta vacunado? (1. Si, 2. No): ";
        int opcionVacuna;
        while (!(std::cin >> opcionVacuna) || (opcionVacuna != 1 && opcionVacuna != 2)) {
            std::cout << "Opcion invalida. Ingrese 1 o 2: ";
            limpiarBuffer();
        }
        vacunado = (opcionVacuna == 1);
        limpiarBuffer();

        nuevaMascota = new Perro(nombre, edad, raza, estadoSalud, vacunado);   // Crear perro
        break;

    case 2: // Gato
        std::cout << "¿Esta vacunado? (1. Si, 2. No): ";
        while (!(std::cin >> opcionVacuna) || (opcionVacuna != 1 && opcionVacuna != 2)) {
            std::cout << "Opcion invalida. Ingrese 1 o 2: ";
            limpiarBuffer();
        }
        vacunado = (opcionVacuna == 1);
        limpiarBuffer();

        nuevaMascota = new Gato(nombre, edad, raza, estadoSalud, vacunado);     // Crear gato
        break;

    case 3: // Otra mascota
        std::cout << "Especifique el tipo de mascota (ej. Conejo, Hamster, etc.): ";
        std::getline(std::cin, tipo);

        std::cout << "¿Tiene revision veterinaria? (1. Si, 2. No): ";
        int opcionRevision;
        while (!(std::cin >> opcionRevision) || (opcionRevision != 1 && opcionRevision != 2)) {
            std::cout << "Opcion invalida. Ingrese 1 o 2: ";
            limpiarBuffer();
        }
        revisionVeterinaria = (opcionRevision == 1);
        limpiarBuffer();

        nuevaMascota = new OtraMascota(nombre, edad, raza, tipo, estadoSalud, revisionVeterinaria);   // Crear otra mascota
        break;
    }

    refugio.agregarMascota(nuevaMascota);    // Añadir al refugio
    std::cout << "Mascota agregada exitosamente!\n";
}

// Opción 2: Eliminar una mascota
static void menuEliminarMascota(Refugio& refugio) {
    std::cout << "\n=== ELIMINAR MASCOTA ===\n";
    if (refugio.cantidadMascotas() == 0) {          // Verificar si hay mascotas
        std::cout << "No hay mascotas registradas para eliminar.\n";
        return;
    }

    refugio.mostrarMascotas();   // Mostrar lista
    std::cout << "Ingrese el numero de la mascota a eliminar (0 para cancelar): ";
    int indice;
    while (!(std::cin >> indice) || indice < 0 || indice > refugio.cantidadMascotas()) {      // Validar índice
        std::cout << "Numero invalido. Ingrese un numero entre 0 y " << refugio.cantidadMascotas() << ": ";
        limpiarBuffer();
    }
    limpiarBuffer();

    if (indice == 0) {    // Cancelar
        std::cout << "Operacion cancelada.\n";
        return;
    }

    refugio.eliminarMascota(indice - 1);    // Eliminar (los índices empiezan en 0)
    std::cout << "Mascota eliminada exitosamente!\n";
}

// Opción 3: Ver una mascota específica
static void menuVerMascota(Refugio& refugio) {
    std::cout << "\n=== VER MASCOTA ===\n";
    if (refugio.cantidadMascotas() == 0) {        // Verificar si hay mascotas
        std::cout << "No hay mascotas registradas.\n";
        return;
    }

    refugio.mostrarMascotas();    // Mostrar lista
    std::cout << "Ingrese el numero de la mascota a ver (0 para cancelar): ";
    int indice;
    while (!(std::cin >> indice) || indice < 0 || indice > refugio.cantidadMascotas()) {   // Validar índice
        std::cout << "Numero invalido. Ingrese un numero entre 0 y " << refugio.cantidadMascotas() << ": ";
        limpiarBuffer();
    }
    limpiarBuffer();

    if (indice == 0) {  // Cancelar
        std::cout << "Operacion cancelada.\n";
        return;
    }

    Mascota* mascota = refugio.obtenerMascota(indice - 1);    // Obtener mascota

    // Submenú para la mascota seleccionada
    int opcion;
    do {
        std::cout << "\n=== MENU DE MASCOTA ===\n";
        std::cout << "1. Ver informacion de la mascota\n";
        std::cout << "2. Actualizar estado de salud\n";
        std::cout << "3. Volver al menu principal\n";
        std::cout << "Seleccione una opcion: ";

        while (!(std::cin >> opcion) || opcion < 1 || opcion > 3) {     // Validar opción
            std::cout << "Opcion invalida. Ingrese 1, 2 o 3: ";
            limpiarBuffer();
        }
        limpiarBuffer();

        switch (opcion) {
        case 1:   // Mostrar info
            mascota->mostrarInformacion();
            break;

        case 2: {   // Actualizar salud
            std::string nuevoEstado;
            std::cout << "Nuevo estado de salud: ";
            std::getline(std::cin, nuevoEstado);
            mascota->setEstadoSalud(nuevoEstado);    // Actualizar
            std::cout << "Estado de salud actualizado.\n";
            break;
        }

        case 3:  // Salir
            std::cout << "Volviendo al menu principal...\n";
            break;
        }
    } while (opcion != 3);  // Repetir hasta que elija "Volver"
}

// Opción 5: Registrar una adopción
static void menuRegistrarAdopcion(Refugio& refugio) {
    std::cout << "\n=== REGISTRAR ADOPCION ===\n";

    // Verificar si hay mascotas disponibles
    if (refugio.cantidadMascotas() == 0) {
        std::cout << "No hay mascotas registradas en el refugio.\n";
        return;
    }

    bool hayDisponibles = false;
    for (int i = 0; i < refugio.cantidadMascotas(); ++i) {
        if (refugio.obtenerMascota(i)->isDisponibleParaAdopcion()) {
            hayDisponibles = true;
            break;
        }
    }

    if (!hayDisponibles) {
        std::cout << "No hay mascotas disponibles para adopcion en este momento.\n";
        return;
    }

    // Mostrar mascotas disponibles
    std::cout << "Mascotas disponibles para adopcion:\n";
    refugio.mostrarMascotasDisponibles();

    // Seleccionar mascota
    std::cout << "Ingrese el numero de la mascota a adoptar (0 para cancelar): ";
    int indiceMascota;
    while (!(std::cin >> indiceMascota) || indiceMascota < 0 || indiceMascota > refugio.cantidadMascotas()) {
        std::cout << "Numero invalido. Ingrese un numero entre 0 y " << refugio.cantidadMascotas() << ": ";
        limpiarBuffer();
    }
    limpiarBuffer();

    if (indiceMascota == 0) {   // Cancelar
        std::cout << "Operacion cancelada.\n";
        return;
    }

    Mascota* mascota = refugio.obtenerMascota(indiceMascota - 1);
    if (!mascota->isDisponibleParaAdopcion()) {    // Verificar disponibilidad
        std::cout << "Esta mascota no esta disponible para adopcion.\n";
        return;
    }

    // Datos del adoptante
    std::string nombre, direccion, telefono, email, fecha;

    std::cout << "\n=== DATOS DEL ADOPTANTE ===\n";
    std::cout << "Nombre: ";
    std::getline(std::cin, nombre);

    std::cout << "Direccion: ";
    std::getline(std::cin, direccion);

    std::cout << "Telefono: ";
    std::getline(std::cin, telefono);

    std::cout << "Email: ";
    std::getline(std::cin, email);

    std::cout << "Fecha de adopcion (DD/MM/AAAA): ";
    std::getline(std::cin, fecha);

    // Crear adoptante y registro de adopción
    Persona* adoptante = new Persona(nombre, direccion, telefono, email);
    Adopcion* nuevaAdopcion = new Adopcion(mascota, adoptante, fecha);

    refugio.registrarAdopcion(nuevaAdopcion);    // Registrar en el refugio
    std::cout << "Adopcion registrada exitosamente!\n";
}

// Opción 6: Ver un proceso de adopción
static void menuVerAdopcion(Refugio& refugio) {
    std::cout << "\n=== VER PROCESO DE ADOPCION ===\n";
    if (refugio.cantidadAdopciones() == 0) {    // Verificar si hay adopciones
        std::cout << "No hay adopciones registradas.\n";
        return;
    }

    refugio.mostrarAdopciones();    // Mostrar lista
    std::cout << "Ingrese el numero de la adopcion a ver (0 para cancelar): ";
    int indice;
    while (!(std::cin >> indice) || indice < 0 || indice > refugio.cantidadAdopciones()) {    // Validar índice
        std::cout << "Numero invalido. Ingrese un numero entre 0 y " << refugio.cantidadAdopciones() << ": ";
        limpiarBuffer();
    }
    limpiarBuffer();

    if (indice == 0) {    // Cancelar
        std::cout << "Operacion cancelada.\n";
        return;
    }

    Adopcion* adopcion = refugio.obtenerAdopcion(indice - 1);    // Obtener adopción

    // Submenú para la adopción seleccionada
    int opcion;
    do {
        std::cout << "\n=== MENU DE ADOPCION ===\n";
        std::cout << "1. Ver informacion del proceso\n";
        std::cout << "2. Actualizar estado del proceso\n";
        std::cout << "3. Volver al menu principal\n";
        std::cout << "Seleccione una opcion: ";

        while (!(std::cin >> opcion) || opcion < 1 || opcion > 3) {     // Validar opción
            std::cout << "Opcion invalida. Ingrese 1, 2 o 3: ";
            limpiarBuffer();
        }
        limpiarBuffer();

        switch (opcion) {
        case 1:   // Mostrar info
            adopcion->mostrarInformacion();
            break;

        case 2: {   // Actualizar estado
            std::cout << "Estados disponibles:\n";
            std::cout << "1. Iniciado\n";
            std::cout << "2. En proceso\n";
            std::cout << "3. Finalizado\n";
            std::cout << "4. Anulado\n";
            std::cout << "Seleccione el nuevo estado: ";

            int estado;
            while (!(std::cin >> estado) || estado < 1 || estado > 4) {      // Validar estado
                std::cout << "Opcion invalida. Ingrese un numero entre 1 y 4: ";
                limpiarBuffer();
            }
            limpiarBuffer();

            std::string nuevoEstado;
            switch (estado) {
            case 1: nuevoEstado = "iniciado"; break;
            case 2: nuevoEstado = "en proceso"; break;
            case 3: nuevoEstado = "finalizado"; break;
            case 4: nuevoEstado = "anulado"; break;
            }

            adopcion->setEstado(nuevoEstado);    // Actualizar estado
            std::cout << "Estado actualizado a: " << nuevoEstado << "\n";

            // Si se anula la adopción, la mascota vuelve a estar disponible
            if (nuevoEstado == "anulado") {
                adopcion->getMascota()->setDisponibleParaAdopcion(true);
            }
            break;
        }

        case 3: // Salir
            std::cout << "Volviendo al menu principal...\n";
            break;
        }
    } while (opcion != 3);   // Repetir hasta que elija "Volver"
}


// Función principal
int main() {
    Refugio refugio;   // Instancia del refugio (gestión central)
    int opcion;

    do {
        mostrarMenuPrincipal();    // Mostrar menú

        // Leer opción y validar
        while (!(std::cin >> opcion) || opcion < 1 || opcion > 8) {
            std::cout << "Opcion invalida. Ingrese un nUmero entre 1 y 8: ";
            limpiarBuffer();
        }
        limpiarBuffer();

        // Ejecutar acción según la opción
        switch (opcion) {
        case 1:  // Agregar mascota
            menuAgregarMascota(refugio);
            break;

        case 2:  // Eliminar mascota
            menuEliminarMascota(refugio);
            break;

        case 3:   // Ver mascota
            menuVerMascota(refugio);
            break;

        case 4:    // Mostrar todas las mascotas
            std::cout << "\n=== LISTA DE MASCOTAS ===\n";
            refugio.mostrarMascotas();
            break;

        case 5:    // Registrar adopción
            menuRegistrarAdopcion(refugio);
            break;

        case 6:    // Ver adopción
            menuVerAdopcion(refugio);
            break;

        case 7:   // Mostrar todas las adopciones
            std::cout << "\n=== LISTA DE ADOPCIONES ===\n";
            refugio.mostrarAdopciones();
            break;

        case 8:   // Salir
            std::cout << "Saliendo del sistema...\n";
            break;
        }
    } while (opcion != 8);   // Repetir hasta que elija "Salir"

    return 0;
}
