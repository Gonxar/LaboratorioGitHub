// Sistema de Gestión de Adopción de Mascotas
// JavaScript - Nivel Intermedio

class Mascota {
    constructor(id, nombre, especie, edad) {
        this.id = id;
        this.nombre = nombre;
        this.especie = especie;
        this.edad = edad;
        this.adoptada = false;
        this.adoptante = null;
    }

    mostrarInfo() {
        console.log(`
ID: ${this.id}
Nombre: ${this.nombre}
Especie: ${this.especie}
Edad: ${this.edad} años
Estado: ${this.adoptada ? "Adoptada" : "Disponible"}
`);
    }

    adoptar(persona) {
        if (!this.adoptada) {
            this.adoptada = true;
            this.adoptante = persona;
            console.log(`${this.nombre} fue adoptado por ${persona}`);
        } else {
            console.log("Esta mascota ya fue adoptada.");
        }
    }
}


class SistemaAdopcion {

    constructor() {
        this.mascotas = [];
    }


    registrarMascota(mascota) {
        this.mascotas.push(mascota);
        console.log(`Mascota ${mascota.nombre} registrada correctamente.`);
    }


    listarMascotas() {
        console.log("\n--- Lista de Mascotas ---");

        this.mascotas.forEach(mascota => {
            mascota.mostrarInfo();
        });
    }


    buscarMascota(nombre) {

        let resultado = this.mascotas.find(
            mascota => mascota.nombre.toLowerCase() === nombre.toLowerCase()
        );

        if (resultado) {
            resultado.mostrarInfo();
        } else {
            console.log("Mascota no encontrada.");
        }
    }


    adoptarMascota(id, persona) {

        let mascota = this.mascotas.find(
            mascota => mascota.id === id
        );

        if (mascota) {
            mascota.adoptar(persona);
        } else {
            console.log("No existe una mascota con ese ID.");
        }
    }
}


// Crear sistema

const refugio = new SistemaAdopcion();


// Registrar mascotas

refugio.registrarMascota(
    new Mascota(1, "Max", "Perro", 3)
);

refugio.registrarMascota(
    new Mascota(2, "Luna", "Gato", 2)
);

refugio.registrarMascota(
    new Mascota(3, "Rocky", "Perro", 5)
);


// Mostrar mascotas

refugio.listarMascotas();


// Buscar mascota

console.log("\nBuscando Luna:");
refugio.buscarMascota("Luna");


// Adoptar mascota

console.log("\nProceso de adopción:");
refugio.adoptarMascota(2, "Carlos");


// Ver cambios

refugio.listarMascotas();