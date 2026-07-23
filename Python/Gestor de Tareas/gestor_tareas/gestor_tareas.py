import json
from pathlib import Path

ARCHIVO = Path("tareas.json")


class Tarea:
    def __init__(self, titulo, completada=False):
        self.titulo = titulo
        self.completada = completada

    def marcar(self):
        self.completada = True

    def to_dict(self):
        return {
            "titulo": self.titulo,
            "completada": self.completada
        }

    @staticmethod
    def from_dict(data):
        return Tarea(data["titulo"], data["completada"])


class GestorTareas:
    def __init__(self):
        self.tareas = []
        self.cargar()

    def agregar(self, titulo):
        self.tareas.append(Tarea(titulo))
        self.guardar()
        print("Tarea agregada.")

    def listar(self):
        if not self.tareas:
            print("No hay tareas.")
            return

        for i, tarea in enumerate(self.tareas, start=1):
            estado = "✓" if tarea.completada else "✗"
            print(f"{i}. [{estado}] {tarea.titulo}")

    def completar(self, indice):
        try:
            self.tareas[indice - 1].marcar()
            self.guardar()
            print("Tarea completada.")
        except IndexError:
            print("Índice inválido.")

    def eliminar(self, indice):
        try:
            eliminada = self.tareas.pop(indice - 1)
            self.guardar()
            print(f"Tarea eliminada: {eliminada.titulo}")
        except IndexError:
            print("Índice inválido.")

    def guardar(self):
        data = [t.to_dict() for t in self.tareas]
        with open(ARCHIVO, "w", encoding="utf-8") as f:
            json.dump(data, f, ensure_ascii=False, indent=4)

    def cargar(self):
        if ARCHIVO.exists():
            with open(ARCHIVO, "r", encoding="utf-8") as f:
                data = json.load(f)
                self.tareas = [Tarea.from_dict(t) for t in data]


def menu():
    gestor = GestorTareas()

    while True:
        print("\n--- GESTOR DE TAREAS ---")
        print("1. Agregar tarea")
        print("2. Listar tareas")
        print("3. Completar tarea")
        print("4. Eliminar tarea")
        print("5. Salir")

        opcion = input("Elige una opción: ")

        if opcion == "1":
            titulo = input("Título de la tarea: ")
            gestor.agregar(titulo)

        elif opcion == "2":
            gestor.listar()

        elif opcion == "3":
            gestor.listar()
            try:
                indice = int(input("Número de tarea a completar: "))
                gestor.completar(indice)
            except ValueError:
                print("Debes ingresar un número.")

        elif opcion == "4":
            gestor.listar()
            try:
                indice = int(input("Número de tarea a eliminar: "))
                gestor.eliminar(indice)
            except ValueError:
                print("Debes ingresar un número.")

        elif opcion == "5":
            print("¡Hasta luego!")
            break

        else:
            print("Opción no válida.")


if __name__ == "__main__":
    menu()