function sumar() {
    // Obtener los valores de los cuadros de texto
    let numero1 = Number(document.getElementById("numero1").value);
    let numero2 = Number(document.getElementById("numero2").value);

    // Sumar los números
    let resultado = numero1 + numero2;

    // Mostrar el resultado
    document.getElementById("resultado").textContent = "Resultado: " + resultado;
}