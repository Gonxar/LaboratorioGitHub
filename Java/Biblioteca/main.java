import java.util.ArrayList;
import java.util.Scanner;

class Libro {
    private String titulo;
    private String autor;
    private boolean disponible;

    public Libro(String titulo, String autor) {
        this.titulo = titulo;
        this.autor = autor;
        this.disponible = true;
    }

    public String getTitulo() {
        return titulo;
    }

    public boolean estaDisponible() {
        return disponible;
    }

    public void prestar() {
        if (disponible) {
            disponible = false;
            System.out.println("Libro prestado correctamente.");
        } else {
            System.out.println("El libro no está disponible.");
        }
    }

    public void devolver() {
        disponible = true;
        System.out.println("Libro devuelto correctamente.");
    }

    public void mostrarInfo() {
        System.out.println(
            "Título: " + titulo +
            " | Autor: " + autor +
            " | Estado: " + (disponible ? "Disponible" : "Prestado")
        );
    }
}


class Biblioteca {
    private ArrayList<Libro> libros;

    public Biblioteca() {
        libros = new ArrayList<>();
    }

    public void agregarLibro(Libro libro) {
        libros.add(libro);
    }

    public void mostrarLibros() {
        if (libros.isEmpty()) {
            System.out.println("No hay libros registrados.");
        } else {
            for (Libro libro : libros) {
                libro.mostrarInfo();
            }
        }
    }

    public void buscarLibro(String titulo) {
        for (Libro libro : libros) {
            if (libro.getTitulo().equalsIgnoreCase(titulo)) {
                libro.mostrarInfo();
                return;
            }
        }

        System.out.println("Libro no encontrado.");
    }

    public Libro obtenerLibro(String titulo) {
        for (Libro libro : libros) {
            if (libro.getTitulo().equalsIgnoreCase(titulo)) {
                return libro;
            }
        }
        return null;
    }
}


class Main {

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);
        Biblioteca biblioteca = new Biblioteca();

        biblioteca.agregarLibro(new Libro("Don Quijote", "Miguel de Cervantes"));
        biblioteca.agregarLibro(new Libro("1984", "George Orwell"));
        biblioteca.agregarLibro(new Libro("El Hobbit", "J.R.R Tolkien"));

        int opcion;

        do {
            System.out.println("\n===== BIBLIOTECA =====");
            System.out.println("1. Mostrar libros");
            System.out.println("2. Buscar libro");
            System.out.println("3. Prestar libro");
            System.out.println("4. Devolver libro");
            System.out.println("5. Salir");
            System.out.print("Seleccione: ");

            opcion = sc.nextInt();
            sc.nextLine();

            switch(opcion) {

                case 1:
                    biblioteca.mostrarLibros();
                    break;

                case 2:
                    System.out.print("Ingrese título: ");
                    String tituloBuscar = sc.nextLine();
                    biblioteca.buscarLibro(tituloBuscar);
                    break;

                case 3:
                    System.out.print("Libro a prestar: ");
                    String tituloPrestar = sc.nextLine();

                    Libro libroP = biblioteca.obtenerLibro(tituloPrestar);

                    if(libroP != null)
                        libroP.prestar();
                    else
                        System.out.println("No existe ese libro.");

                    break;

                case 4:
                    System.out.print("Libro a devolver: ");
                    String tituloDevolver = sc.nextLine();

                    Libro libroD = biblioteca.obtenerLibro(tituloDevolver);

                    if(libroD != null)
                        libroD.devolver();
                    else
                        System.out.println("No existe ese libro.");

                    break;

                case 5:
                    System.out.println("Programa finalizado.");
                    break;

                default:
                    System.out.println("Opción inválida.");
            }

        } while(opcion != 5);


        sc.close();
    }
}