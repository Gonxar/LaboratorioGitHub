let mascotas = [];
let contador = 1;


class Mascota {

    constructor(nombre, especie, edad){
        this.id = contador++;
        this.nombre = nombre;
        this.especie = especie;
        this.edad = edad;
        this.estado = "Disponible";
    }


    adoptar(){
        this.estado = "Adoptada";
    }
}



function registrarMascota(){

    let nombre = document.getElementById("nombre").value;
    let especie = document.getElementById("especie").value;
    let edad = document.getElementById("edad").value;


    let nuevaMascota = new Mascota(
        nombre,
        especie,
        edad
    );


    mascotas.push(nuevaMascota);

    mostrarMascotas();
}



function mostrarMascotas(){

    let tabla = document.getElementById("listaMascotas");

    tabla.innerHTML="";


    mascotas.forEach(mascota=>{

        tabla.innerHTML += `

        <tr>

        <td>${mascota.id}</td>
        <td>${mascota.nombre}</td>
        <td>${mascota.especie}</td>
        <td>${mascota.edad}</td>
        <td>${mascota.estado}</td>

        <td>
        <button onclick="adoptar(${mascota.id})">
        Adoptar
        </button>
        </td>

        </tr>

        `;

    });

}



function adoptar(id){

    let mascota = mascotas.find(
        m => m.id === id
    );


    if(mascota){

        mascota.adoptar();

        mostrarMascotas();

    }

}