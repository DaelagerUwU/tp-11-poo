#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Alumno {
private:
    string nombre;
    int edad;
    double nota1, nota2, nota3;
    string estado;   // aprobado / desaprobado

public:
    // Constructor
    Alumno(string nombre, int edad, double nota1, double nota2, double nota3)
        : nombre(nombre), edad(edad), nota1(nota1), nota2(nota2), nota3(nota3)
    {
        actualizarEstado();
    }

    // Getters
    string getNombre() const { return nombre; }
    int getEdad() const { return edad; }
    double getNota1() const { return nota1; }
    double getNota2() const { return nota2; }
    double getNota3() const { return nota3; }
    string getEstado() const { return estado; }

    // Promedio del alumno
    double calcularPromedio() const {
        return (nota1 + nota2 + nota3) / 3.0;
    }

    // Método que decide si aprueba o no
    void actualizarEstado() {
        if (calcularPromedio() >= 7)
            estado = "Aprobado";
        else
            estado = "Desaprobado";
    }

    // Nota más alta
    double notaMaxima() const {
        return max(nota1, max(nota2, nota3));
    }

    // Nota más baja
    double notaMinima() const {
        return min(nota1, min(nota2, nota3));
    }
};

// Buscar alumno por nombre (devuelve índice o -1)
int buscarAlumno(const vector<Alumno>& alumnos, const string& nombreBuscado) {
    for (int i = 0; i < alumnos.size(); i++) {
        if (alumnos[i].getNombre() == nombreBuscado)
            return i;
    }
    return -1;
}

int main() {

    vector<Alumno> alumnos;
    int numAlumnos;

    cout << "Ingrese el numero de alumnos: ";
    cin >> numAlumnos;

    for (int i = 0; i < numAlumnos; i++) {
        string nombre;
        int edad;
        double nota1, nota2, nota3;

        cout << "\nIngrese el nombre del alumno: ";
        cin >> nombre;
        cout << "Ingrese la edad: ";
        cin >> edad;
        cout << "Ingrese nota 1: ";
        cin >> nota1;
        cout << "Ingrese nota 2: ";
        cin >> nota2;
        cout << "Ingrese nota 3: ";
        cin >> nota3;

        alumnos.emplace_back(nombre, edad, nota1, nota2, nota3);
    }

    // Mostrar datos
    cout << "\n===== Datos de los alumnos =====\n";
    double sumaPromedios = 0;

    for (const auto& alumno : alumnos) {
        cout << "\nNombre: " << alumno.getNombre() << endl;
        cout << "Edad: " << alumno.getEdad() << endl;
        cout << "Notas: " << alumno.getNota1() << ", "
             << alumno.getNota2() << ", "
             << alumno.getNota3() << endl;

        cout << "Promedio: " << alumno.calcularPromedio() << endl;
        cout << "Estado: " << alumno.getEstado() << endl;

        cout << "Nota mas alta: " << alumno.notaMaxima() << endl;
        cout << "Nota mas baja: " << alumno.notaMinima() << endl;

        sumaPromedios += alumno.calcularPromedio();
    }

    // Promedio general de todos
    cout << "\nPromedio general del curso: "
         << (sumaPromedios / alumnos.size()) << endl;

    // Buscar alumno por nombre
    string buscado;
    cout << "\nIngrese un nombre para buscar: ";
    cin >> buscado;

    int pos = buscarAlumno(alumnos, buscado);

    if (pos != -1) {
        cout << "\nAlumno encontrado:" << endl;
        cout << "Nombre: " << alumnos[pos].getNombre() << endl;
        cout << "Promedio: " << alumnos[pos].calcularPromedio() << endl;
        cout << "Estado: " << alumnos[pos].getEstado() << endl;
    } else {
        cout << "\nEl alumno no existe en la lista." << endl;
    }

    return 0;
}
