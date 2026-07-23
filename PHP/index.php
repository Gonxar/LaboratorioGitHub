<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Tabla Periódica</title>
    <link rel="stylesheet" href="estilos.css">
</head>
<body>

<h1>Tabla Periódica (Ejemplo)</h1>

<?php
$elementos = [
    ["H","Hidrógeno",1,"No metal"],
    ["He","Helio",2,"Gas noble"],
    ["Li","Litio",3,"Metal alcalino"],
    ["Be","Berilio",4,"Alcalinotérreo"],
    ["B","Boro",5,"Metaloide"],
    ["C","Carbono",6,"No metal"],
    ["N","Nitrógeno",7,"No metal"],
    ["O","Oxígeno",8,"No metal"],
    ["F","Flúor",9,"Halógeno"],
    ["Ne","Neón",10,"Gas noble"],
    ["Na","Sodio",11,"Metal alcalino"],
    ["Mg","Magnesio",12,"Alcalinotérreo"],
    ["Al","Aluminio",13,"Metal"],
    ["Si","Silicio",14,"Metaloide"],
    ["P","Fósforo",15,"No metal"],
    ["S","Azufre",16,"No metal"],
    ["Cl","Cloro",17,"Halógeno"],
    ["Ar","Argón",18,"Gas noble"]
];
?>

<table>
    <tr>
        <th>Número</th>
        <th>Símbolo</th>
        <th>Nombre</th>
        <th>Clasificación</th>
    </tr>

    <?php
    foreach($elementos as $e){
        echo "<tr>";
        echo "<td>$e[2]</td>";
        echo "<td>$e[0]</td>";
        echo "<td>$e[1]</td>";
        echo "<td>$e[3]</td>";
        echo "</tr>";
    }
    ?>
</table>

</body>
</html>