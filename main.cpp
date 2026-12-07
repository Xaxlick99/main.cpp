#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Estructura para representar una tarea
struct Tarea {
    int id;
    string titulo;
    string descripcion;
    string fecha;
    int prioridad;      // 1 = Alta, 2 = Media, 3 = Baja
    bool completada;    // true = Completada, false = Pendiente
};

// Vector global para almacenar las tareas
vector<Tarea> listaTareas;
int siguienteId = 1; // Para generar IDs automáticamente

// Función para mostrar el menú principal
void mostrarMenu() {
    cout << "\n========================================\n";
    cout << "       REGISTRO DE TAREAS\n";
    cout << "========================================\n";
    cout << "1. Agregar nueva tarea\n";
    cout << "2. Ver todas las tareas\n";
    cout << "3. Marcar tarea como completada\n";
    cout << "4. Eliminar una tarea\n";
    cout << "5. Ver solo tareas pendientes\n";
    cout << "6. Salir\n";
    cout << "========================================\n";
    cout << "Seleccione una opcion: ";
}

// Función para agregar una nueva tarea
void agregarTarea() {
    Tarea nueva;
    nueva.id = siguienteId++;
    nueva.completada = false;

    cout << "\n--- AGREGAR NUEVA TAREA ---\n";
    cin.ignore(); // Limpiar el buffer

    cout << "Titulo: ";
    getline(cin, nueva.titulo);

    cout << "Descripcion: ";
    getline(cin, nueva.descripcion);

    cout << "Fecha limite (ejemplo: 15/12/2026): ";
    getline(cin, nueva.fecha);

    cout << "Prioridad (1 = Alta, 2 = Media, 3 = Baja): ";
    cin >> nueva.prioridad;

    // Validación simple de la prioridad
    if (nueva.prioridad < 1 || nueva.prioridad > 3) {
        cout << "Prioridad invalida. Se asignara Media por defecto.\n";
        nueva.prioridad = 2;
    }

    listaTareas.push_back(nueva);
    cout << "\n¡Tarea agregada exitosamente con ID: " << nueva.id << "!\n";
}

// Función para mostrar una tarea individual
void mostrarTarea(const Tarea& t) {
    cout << "----------------------------------------\n";
    cout << "ID: " << t.id << endl;
    cout << "Titulo: " << t.titulo << endl;
    cout << "Descripcion: " << t.descripcion << endl;
    cout << "Fecha limite: " << t.fecha << endl;
    
    cout << "Prioridad: ";
    if (t.prioridad == 1) cout << "Alta";
    else if (t.prioridad == 2) cout << "Media";
    else cout << "Baja";
    cout << endl;

    cout << "Estado: " << (t.completada ? "Completada" : "Pendiente") << endl;
}

// Función para ver todas las tareas
void verTodasLasTareas() {
    cout << "\n--- LISTA DE TODAS LAS TAREAS ---\n";

    if (listaTareas.empty()) {
        cout << "No hay tareas registradas.\n";
        return;
    }

    for (const Tarea& t : listaTareas) {
        mostrarTarea(t);
    }
}

// Función para marcar una tarea como completada
void marcarCompletada() {
    if (listaTareas.empty()) {
        cout << "\nNo hay tareas registradas.\n";
        return;
    }

    verTodasLasTareas();

    int id;
    cout << "\nIngrese el ID de la tarea que desea marcar como completada: ";
    cin >> id;

    bool encontrada = false;
    for (Tarea& t : listaTareas) {
        if (t.id == id) {
            t.completada = true;
            cout << "¡Tarea marcada como completada!\n";
            encontrada = true;
            break;
        }
    }

    if (!encontrada) {
        cout << "No se encontro ninguna tarea con ese ID.\n";
    }
}

// Función para eliminar una tarea
void eliminarTarea() {
    if (listaTareas.empty()) {
        cout << "\nNo hay tareas registradas.\n";
        return;
    }

    verTodasLasTareas();

    int id;
    cout << "\nIngrese el ID de la tarea que desea eliminar: ";
    cin >> id;

    for (int i = 0; i < listaTareas.size(); i++) {
        if (listaTareas[i].id == id) {
            listaTareas.erase(listaTareas.begin() + i);
            cout << "¡Tarea eliminada correctamente!\n";
            return;
        }
    }

    cout << "No se encontro ninguna tarea con ese ID.\n";
}

// Función para ver solo las tareas pendientes
void verPendientes() {
    cout << "\n--- TAREAS PENDIENTES ---\n";

    bool hayPendientes = false;

    for (const Tarea& t : listaTareas) {
        if (!t.completada) {
            mostrarTarea(t);
            hayPendientes = true;
        }
    }

    if (!hayPendientes) {
        cout << "No hay tareas pendientes.\n";
    }
}

// Función principal
int main() {
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;

        switch (opcion) {
            case 1:
                agregarTarea();
                break;
            case 2:
                verTodasLasTareas();
                break;
            case 3:
                marcarCompletada();
                break;
            case 4:
                eliminarTarea();
                break;
            case 5:
                verPendientes();
                break;
            case 6:
                cout << "\n¡Gracias por usar el Registro de Tareas!\n";
                break;
            default:
                cout << "\nOpcion no valida. Intente de nuevo.\n";
        }

    } while (opcion != 6);

    return 0;
}
