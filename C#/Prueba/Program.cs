using System;
using System.Collections.Generic;

class Estudiante
{
    public string Nombre { get; set; }
    public int Edad { get; set; }
    public double Nota { get; set; }

    public Estudiante(string nombre, int edad, double nota)
    {
        Nombre = nombre;
        Edad = edad;
        Nota = nota;
    }

    public void Mostrar()
    {
        Console.WriteLine($"Nombre: {Nombre}");
        Console.WriteLine($"Edad: {Edad}");
        Console.WriteLine($"Nota: {Nota:F2}");

        if (Nota >= 61)
            Console.WriteLine("Estado: Aprobado");
        else
            Console.WriteLine("Estado: Reprobado");

        Console.WriteLine("----------------------------");
    }
}

class Program
{
    static List<Estudiante> estudiantes = new List<Estudiante>();

    static void Main()
    {
        int opcion;

        do
        {
            Console.Clear();
            Console.WriteLine("===== SISTEMA DE ESTUDIANTES =====");
            Console.WriteLine("1. Agregar estudiante");
            Console.WriteLine("2. Mostrar estudiantes");
            Console.WriteLine("3. Buscar estudiante");
            Console.WriteLine("4. Promedio de notas");
            Console.WriteLine("5. Salir");
            Console.Write("Seleccione una opción: ");

            int.TryParse(Console.ReadLine(), out opcion);

            switch (opcion)
            {
                case 1:
                    AgregarEstudiante();
                    break;
                case 2:
                    MostrarEstudiantes();
                    break;
                case 3:
                    BuscarEstudiante();
                    break;
                case 4:
                    PromedioNotas();
                    break;
                case 5:
                    Console.WriteLine("Saliendo...");
                    break;
                default:
                    Console.WriteLine("Opción inválida.");
                    break;
            }

            if (opcion != 5)
            {
                Console.WriteLine("\nPresione una tecla para continuar...");
                Console.ReadKey();
            }

        } while (opcion != 5);
    }

    static void AgregarEstudiante()
    {
        Console.Write("Nombre: ");
        string nombre = Console.ReadLine();

        Console.Write("Edad: ");
        int edad = int.Parse(Console.ReadLine());

        Console.Write("Nota: ");
        double nota = double.Parse(Console.ReadLine());

        estudiantes.Add(new Estudiante(nombre, edad, nota));

        Console.WriteLine("Estudiante agregado correctamente.");
    }

    static void MostrarEstudiantes()
    {
        if (estudiantes.Count == 0)
        {
            Console.WriteLine("No hay estudiantes registrados.");
            return;
        }

        foreach (var estudiante in estudiantes)
        {
            estudiante.Mostrar();
        }
    }

    static void BuscarEstudiante()
    {
        Console.Write("Ingrese el nombre: ");
        string buscar = Console.ReadLine();

        bool encontrado = false;

        foreach (var estudiante in estudiantes)
        {
            if (estudiante.Nombre.ToLower() == buscar.ToLower())
            {
                estudiante.Mostrar();
                encontrado = true;
            }
        }

        if (!encontrado)
            Console.WriteLine("Estudiante no encontrado.");
    }

    static void PromedioNotas()
    {
        if (estudiantes.Count == 0)
        {
            Console.WriteLine("No hay datos.");
            return;
        }

        double suma = 0;

        foreach (var estudiante in estudiantes)
        {
            suma += estudiante.Nota;
        }

        double promedio = suma / estudiantes.Count;

        Console.WriteLine($"Promedio general: {promedio:F2}");
    }
}
