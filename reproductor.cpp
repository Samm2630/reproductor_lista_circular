#include <iostream>
#include <string>
#include <conio.h>
#include <iomanip>
#include <sstream>
#include <regex>
using namespace std;
// info de la cancion
struct song {
    string autor;
    string nombre;
    string album;
    string duracion; // mm:ss
    string fechaLanzamiento; // YYYY-MM-DD
};

struct Nodo {
    song cancion;
    Nodo* siguiente;
    
    Nodo(song c) : cancion(c), siguiente(nullptr) {}
};

class ReproductorMusica {
private:
    Nodo* inicio;
    Nodo* actual;
    int cantidad;
    
public:
    ReproductorMusica() : inicio(nullptr), actual(nullptr), cantidad(0) {}
    
    ~ReproductorMusica() {
        limpiar();
    }
    void limpiar() {
        if (inicio == nullptr) return;
        
        Nodo* temp = inicio->siguiente;
        while (temp != inicio) {
            Nodo* eliminar = temp;
            temp = temp->siguiente;
            delete eliminar;
        }
        delete inicio;
        inicio = nullptr;
        actual = nullptr;
        cantidad = 0;
    }
    // Validar formato (mm:ss)
    bool validarDuracion(const string& duracion) {
        regex patron("^([0-9]{1,3}):([0-5][0-9])$");
        if (!regex_match(duracion, patron)) {
            return false;
        }
        return true;
    }
    // Validar formato (YYYY-MM-DD)
    bool validarFecha(const string& fecha) {
        regex patron("^(19|20)\\d{2}-(0[1-9]|1[0-2])-(0[1-9]|[12]\\d|3[01])$");
        if (!regex_match(fecha, patron)) {
            return false;
        }
        return true;
    }
    // Obtener entrada
    string obtenerEntrada(const string& mensaje) {
        string entrada;
        while (true) {
            cout << mensaje;
            getline(cin, entrada);
            
            // Remover espacios
            if (!entrada.empty() && entrada.find_first_not_of(" \t") != string::npos) {
                // al inicio
                entrada = entrada.substr(entrada.find_first_not_of(" \t"));
                // al final
                entrada = entrada.substr(0, entrada.find_last_not_of(" \t") + 1);
                return entrada;
            }
            cout << "Error: El campo no puede estar vacío. Intenta de nuevo.\n";
        }
    }
    
    void agregarCancion() {
        cout << "\n-----------------------------------------\n";
        cout << "      AGREGAR NUEVA CANCION\n";
        cout << "-----------------------------------------\n";
        song nuevaCancion;
        nuevaCancion.autor = obtenerEntrada("Autor: ");
        nuevaCancion.nombre = obtenerEntrada("Nombre de la canción: ");
        nuevaCancion.album = obtenerEntrada("Album: ");
        // Validar duracion
        while (true) {
            nuevaCancion.duracion = obtenerEntrada("Duracion (mm:ss): ");
            if (validarDuracion(nuevaCancion.duracion)) {
                break;
            }
            cout << "Error: Formato de duracion invalido. Usa el formato mm:ss\n";
        }
        // Validar fecha
        while (true) {
            nuevaCancion.fechaLanzamiento = obtenerEntrada("Fecha de lanzamiento (YYYY-MM-DD): ");
            if (validarFecha(nuevaCancion.fechaLanzamiento)) {
                break;
            }
            cout << "Error: Formato de fecha invalido. Usa el formato YYYY-MM-DD\n";
        }
        Nodo* nuevoNodo = new Nodo(nuevaCancion);
        if (inicio == nullptr) {
            // primera canción
            inicio = nuevoNodo;
            inicio->siguiente = inicio;
            actual = inicio;
        } else {
            // agregar al final
            Nodo* temp = inicio;
            while (temp->siguiente != inicio) {
                temp = temp->siguiente;
            }
            temp->siguiente = nuevoNodo;
            nuevoNodo->siguiente = inicio;
        }
        cantidad++;
        cout << "\n Cancion agregada exitosamente!\n";
        cout << "Presiona ENTER para continuar...\n";
        cin.ignore();
    }
    
    void mostrarCancionActual() {
        if (actual == nullptr) {
            cout << "\n No hay canciones disponibles \n";
            return;
        }
        cout << "\n-----------------------------------------\n";
        cout << "        INFORMACION DE LA CANCION        \n";
        cout << "-----------------------------------------\n";
        cout << "Cancion " << obtenerPosicionActual() << " de " << cantidad << "\n\n";
        cout << "  Nombre: " << actual->cancion.nombre << "\n";
        cout << "  Autor: " << actual->cancion.autor << "\n";
        cout << "  Album: " << actual->cancion.album << "\n";
        cout << "  Duracion: " << actual->cancion.duracion << "\n";
        cout << "  Fecha de lanzamiento: " << actual->cancion.fechaLanzamiento << "\n";
        cout << "-----------------------------------------\n";
    }
    int obtenerPosicionActual() {
        if (actual == nullptr || inicio == nullptr) return 0;
        int posicion = 1;
        Nodo* temp = inicio;
        while (temp != actual) {
            temp = temp->siguiente;
            posicion++;
        }
        return posicion;
    }

    void navegarReproductor() {
        if (inicio == nullptr) {
            cout << "\n No hay canciones disponibles \n";
            cout << "Presiona ENTER para continuar...\n";
            cin.ignore();
            return;
        }
        actual = inicio;
        while (true) {
            system("cls");
            cout << "\n-----------------------------------------\n";
            cout << "        REPRODUCTOR DE MUSICA\n";
            cout << "-----------------------------------------\n";
            mostrarCancionActual();
            cout << "\nControles:\n";
            cout << "  → (Flecha Derecha): Siguiente cancion\n";
            cout << "  ← (Flecha Izquierda): Cancion anterior\n";
            cout << "  Q o ESC: Volver al menu principal\n";
            cout << "\nPresiona una tecla...\n";
            int tecla = _getch();
            if (tecla == 'Q' || tecla == 'q' || tecla == 27) {
                break;
            }
            if (tecla == 224 || tecla == 0) { // Código de tecla especial
                int especial = _getch();
                if (especial == 77) { // Flecha derecha
                    actual = actual->siguiente;
                } else if (especial == 75) { // Flecha izquierda
                    actual = actual->siguiente; // Apunta al siguiente
                    if (actual->siguiente == inicio) {
                        actual = inicio;
                    } else {
                        // Ir al anterior
                        Nodo* temp = inicio;
                        while (temp->siguiente != actual) {
                            temp = temp->siguiente;
                        }
                        actual = temp;
                    }
                }
            }
        }
    }
    
    void mostrarListaCompleta() {
        system("cls");
        cout << "\n-----------------------------------------------------------------\n";
        cout << "                    LISTA COMPLETA DE CANCIONES\n";
        cout << "-----------------------------------------------------------------\n";
        if (inicio == nullptr) {
            cout << " No hay datos disponibles\n";
            cout << "\nPresiona ENTER para continuar...\n";
            cin.ignore();
            return;
        }
        Nodo* temp = inicio;
        int numero = 1;
        do {
            cout << "[" << numero << "] " << temp->cancion.nombre 
                << " - " << temp->cancion.autor 
                << " (" << temp->cancion.duracion << ")\n";
            temp = temp->siguiente;
            numero++;
        } while (temp != inicio);
        cout << "\n";
        cout << "------------------------------------------------------------------\n";
        cout << "             REPRESENTACION GRAFICA (LISTA CIRCULAR)              \n";
        cout << "------------------------------------------------------------------\n\n";
        cout << "                              ";
        temp = inicio;
        numero = 1;
        do {
            if (numero > 1) cout << " -> ";
            cout << "[" << numero << "]";
            temp = temp->siguiente;
            numero++;
        } while (temp != inicio);
        cout << "\n                              ";
        cout << " \\                        /\n";
        cout << "                              ";
        cout << "  \\______________________/\n";
        cout << "                    (regresa al primer elemento)\n";
        cout << "\nPresiona ENTER para continuar...\n";
        cin.ignore();
    }
    bool estaVacia() {
        return inicio == nullptr;
    }
    int getCantidad() {
        return cantidad;
    }
};

void mostrarMenuPrincipal() {
    cout << "\n-----------------------------------------\n";
    cout << "       REPRODUCTOR DE MUSICA            \n";
    cout << "          LISTA CIRCULAR                \n";
    cout << "-----------------------------------------\n\n";
    cout << "1. Agregar cancion\n";
    cout << "2. Reproducir (navegar con flechas)\n";
    cout << "3. Ver lista completa\n";
    cout << "4. Salir\n";
    cout << "\nSelecciona una opcion: ";
}

int main() {
    ReproductorMusica reproductor;
    int opcion;
    while (true) {
        system("cls");
        mostrarMenuPrincipal();
        cin >> opcion;
        cin.ignore();
        switch (opcion) {
            case 1:
                reproductor.agregarCancion();
                break;
            case 2:
                reproductor.navegarReproductor();
                break;
            case 3:
                reproductor.mostrarListaCompleta();
                break;
            case 4:
                cout << "\nCerrando reproductor de musica....\n";
                return 0;
            default:
                cout << "\nOpcion invalida. Intenta de nuevo.\n";
                cout << "Presiona ENTER para continuar...\n";
                cin.ignore();
        }
    }
    return 0;
}