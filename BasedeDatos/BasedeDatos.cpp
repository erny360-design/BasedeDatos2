/*
 * Universidad Internacional San Isidro Labrador
 * Facultad de Ingenieria en Sistemas
 * Curso: ISB-08 Organizacion de Archivos y Estructuras de Datos
 * Proyecto: Gestor de Agenda de Contactos
 * Autor: Erny Armando Chavarria Mora (erny360@gmail.com)
 *
 * Descripcion: Sistema de consola que permite registrar, listar, buscar,
 * ordenar y eliminar contactos. Todas las estructuras de datos (arreglo
 * dinamico, lista enlazada, pila, cola y arbol binario de busqueda) estan
 * implementadas desde cero, sin usar vector, list, stack ni queue de la STL.
 *
 * Estructuras y su uso:
 *  - Arreglo dinamico  -> almacenamiento principal de contactos
 *  - Lista enlazada    -> registro de contactos eliminados (operacion de eliminacion)
 *  - Pila              -> historial de operaciones (ultima operacion primero)
 *  - Cola              -> contactos pendientes de agregar
 *  - Arbol binario BST -> recorrido ordenado de contactos (inorden)
 */

#include <iostream>
#include <string>

using namespace std;

/* ============================================================
   ESTRUCTURAS DE DATOS IMPLEMENTADAS DESDE CERO
   ============================================================ */

   // ---------- Estructura base de un contacto ----------
struct Contacto {
    string nombre;
    string telefono;
    string correo;
    Contacto() {}
    Contacto(string n, string t, string c) : nombre(n), telefono(t), correo(c) {}
};

// ---------- 1) Arreglo dinamico (almacenamiento principal) ----------
class ArregloDinamico {
private:
    Contacto* datos;   // arreglo en memoria dinamica
    int capacidad;     // espacio reservado
    int cantidad;      // elementos usados

    // Duplica la capacidad cuando se llena (crecimiento amortizado)
    void redimensionar(int nuevaCap) {
        Contacto* nuevo = new Contacto[nuevaCap];
        for (int i = 0; i < cantidad; i++) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
        capacidad = nuevaCap;
    }

public:
    ArregloDinamico() {
        capacidad = 2;
        cantidad = 0;
        datos = new Contacto[capacidad];
    }
    ~ArregloDinamico() { delete[] datos; }

    int tam() const { return cantidad; }
    Contacto& operator[](int i) { return datos[i]; }

    void agregar(const Contacto& c) {
        if (cantidad == capacidad) redimensionar(capacidad * 2);
        datos[cantidad++] = c;
    }

    // Elimina el elemento en la posicion i desplazando a la izquierda
    void eliminarEn(int i) {
        if (i < 0 || i >= cantidad) return;
        for (int j = i; j < cantidad - 1; j++) datos[j] = datos[j + 1];
        cantidad--;
    }
};

// ---------- 2) Lista enlazada (contactos eliminados) ----------
struct NodoLista {
    Contacto dato;
    NodoLista* sig;
};

class ListaEnlazada {
private:
    NodoLista* cabeza;

public:
    ListaEnlazada() : cabeza(NULL) {}
    ~ListaEnlazada() {
        while (cabeza != NULL) {
            NodoLista* tmp = cabeza;
            cabeza = cabeza->sig;
            delete tmp;
        }
    }
    bool vacia() const { return cabeza == NULL; }

    // Inserta al inicio: el contacto recien eliminado queda primero
    void insertarAlInicio(const Contacto& c) {
        NodoLista* nuevo = new NodoLista;
        nuevo->dato = c;
        nuevo->sig = cabeza;
        cabeza = nuevo;
    }

    void mostrar() const {
        NodoLista* actual = cabeza;
        int i = 1;
        while (actual != NULL) {
            cout << "  " << i << ". " << actual->dato.nombre
                << " | " << actual->dato.telefono
                << " | " << actual->dato.correo << "\n";
            actual = actual->sig;
            i++;
        }
    }
};

// ---------- 3) Pila (historial de operaciones) ----------
struct NodoPila {
    string operacion;  // "AGREGAR" o "ELIMINAR"
    string detalle;    // nombre del contacto afectado
    NodoPila* abajo;
};

class Pila {
private:
    NodoPila* tope;

public:
    Pila() : tope(NULL) {}
    ~Pila() {
        while (tope != NULL) {
            NodoPila* tmp = tope;
            tope = tope->abajo;
            delete tmp;
        }
    }
    bool vacia() const { return tope == NULL; }

    void push(const string& op, const string& det) {
        NodoPila* nuevo = new NodoPila;
        nuevo->operacion = op;
        nuevo->detalle = det;
        nuevo->abajo = tope;
        tope = nuevo;
    }

    // Recorre desde el tope: la ultima operacion aparece primero
    void mostrar() const {
        NodoPila* actual = tope;
        int i = 1;
        while (actual != NULL) {
            cout << "  " << i << ". [" << actual->operacion << "] "
                << actual->detalle << "\n";
            actual = actual->abajo;
            i++;
        }
    }
};

// ---------- 4) Cola (contactos pendientes de agregar) ----------
struct NodoCola {
    Contacto dato;
    NodoCola* sig;
};

class Cola {
private:
    NodoCola* frente;
    NodoCola* final_;

public:
    Cola() : frente(NULL), final_(NULL) {}
    ~Cola() {
        while (frente != NULL) {
            NodoCola* tmp = frente;
            frente = frente->sig;
            delete tmp;
        }
    }
    bool vacia() const { return frente == NULL; }

    void encolar(const Contacto& c) {
        NodoCola* nuevo = new NodoCola;
        nuevo->dato = c;
        nuevo->sig = NULL;
        if (vacia()) frente = final_ = nuevo;
        else { final_->sig = nuevo; final_ = nuevo; }
    }

    Contacto desencolar() {
        Contacto c = frente->dato;
        NodoCola* tmp = frente;
        frente = frente->sig;
        if (frente == NULL) final_ = NULL;
        delete tmp;
        return c;
    }

    void mostrar() const {
        NodoCola* actual = frente;
        int i = 1;
        while (actual != NULL) {
            cout << "  " << i << ". " << actual->dato.nombre
                << " | " << actual->dato.telefono
                << " | " << actual->dato.correo << "\n";
            actual = actual->sig;
            i++;
        }
    }
};

// ---------- 5) Arbol binario de busqueda (BST por nombre) ----------
struct NodoArbol {
    Contacto dato;
    NodoArbol* izq;
    NodoArbol* der;
};

class BST {
private:
    NodoArbol* raiz;

    NodoArbol* insertar(NodoArbol* nodo, const Contacto& c) {
        if (nodo == NULL) {
            NodoArbol* nuevo = new NodoArbol;
            nuevo->dato = c;
            nuevo->izq = nuevo->der = NULL;
            return nuevo;
        }
        if (c.nombre < nodo->dato.nombre)
            nodo->izq = insertar(nodo->izq, c);
        else
            nodo->der = insertar(nodo->der, c);
        return nodo;
    }

    // Recorrido inorden: contactos en orden alfabetico
    void inorden(NodoArbol* nodo) const {
        if (nodo == NULL) return;
        inorden(nodo->izq);
        cout << "  - " << nodo->dato.nombre
            << " | " << nodo->dato.telefono
            << " | " << nodo->dato.correo << "\n";
        inorden(nodo->der);
    }

    void destruir(NodoArbol* nodo) {
        if (nodo == NULL) return;
        destruir(nodo->izq);
        destruir(nodo->der);
        delete nodo;
    }

public:
    BST() : raiz(NULL) {}
    ~BST() { destruir(raiz); }

    void insertar(const Contacto& c) { raiz = insertar(raiz, c); }
    void mostrarInorden() const {
        if (raiz == NULL) cout << "  (El arbol esta vacio)\n";
        else inorden(raiz);
    }
};

/* ============================================================
   ALGORITMOS DE BUSQUEDA Y ORDENAMIENTO
   ============================================================ */

   // Busqueda secuencial por nombre: devuelve el indice o -1
int busquedaSecuencialNombre(ArregloDinamico& arr, const string& nombre) {
    for (int i = 0; i < arr.tam(); i++)
        if (arr[i].nombre == nombre) return i;
    return -1;
}

// Busqueda secuencial por telefono: devuelve el indice o -1
int busquedaSecuencialTelefono(ArregloDinamico& arr, const string& tel) {
    for (int i = 0; i < arr.tam(); i++)
        if (arr[i].telefono == tel) return i;
    return -1;
}

// Ordenamiento por insercion (por nombre) sobre el arreglo principal
void ordenarPorNombre(ArregloDinamico& arr) {
    for (int i = 1; i < arr.tam(); i++) {
        Contacto clave = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].nombre > clave.nombre) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = clave;
    }
}

// Ordenamiento por seleccion (por telefono) sobre el arreglo principal
void ordenarPorTelefono(ArregloDinamico& arr) {
    for (int i = 0; i < arr.tam() - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < arr.tam(); j++)
            if (arr[j].telefono < arr[minIdx].telefono) minIdx = j;
        if (minIdx != i) {
            Contacto tmp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = tmp;
        }
    }
}

// Busqueda binaria por nombre: REQUIERE el arreglo ordenado por nombre.
// Devuelve el indice en el arreglo ordenado o -1.
int busquedaBinariaNombre(ArregloDinamico& arr, const string& nombre) {
    int ini = 0, fin = arr.tam() - 1;
    while (ini <= fin) {
        int medio = (ini + fin) / 2;
        if (arr[medio].nombre == nombre) return medio;
        if (arr[medio].nombre < nombre) ini = medio + 1;
        else fin = medio - 1;
    }
    return -1;
}

/* ============================================================
   VALIDACIONES
   ============================================================ */

bool nombreValido(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        char ch = s[i];
        bool letra = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= -64 && ch <= -1) || ch == ' ' || ch == '\''; // acentos
        if (!letra) return false;
    }
    return true;
}

bool telefonoValido(const string& s) {
    if (s.size() < 8) return false;               // minimo 8 digitos
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

bool correoValido(const string& s) {
    size_t arroba = s.find('@');
    return arroba != string::npos && arroba > 0 && s.find('@', arroba + 1) == string::npos
        && s.size() - arroba - 1 >= 4; // dominio minimo (ej: a.com)
}

/* ============================================================
   PROGRAMA PRINCIPAL (MENU)
   ============================================================ */

Contacto leerContacto() {
    Contacto c;
    do {
        cout << "  Nombre: ";
        getline(cin, c.nombre);
        if (!nombreValido(c.nombre)) cout << "  [!] Nombre invalido (solo letras).\n";
    } while (!nombreValido(c.nombre));

    do {
        cout << "  Telefono (8+ digitos): ";
        getline(cin, c.telefono);
        if (!telefonoValido(c.telefono)) cout << "  [!] Telefono invalido (solo digitos, min 8).\n";
    } while (!telefonoValido(c.telefono));

    do {
        cout << "  Correo: ";
        getline(cin, c.correo);
        if (!correoValido(c.correo)) cout << "  [!] Correo invalido (debe contener un '@').\n";
    } while (!correoValido(c.correo));
    return c;
}

void listarContactos(ArregloDinamico& arr) {
    if (arr.tam() == 0) { cout << "\n  No hay contactos registrados.\n"; return; }
    cout << "\n  --- CONTACTOS (" << arr.tam() << ") ---\n";
    for (int i = 0; i < arr.tam(); i++)
        cout << "  " << (i + 1) << ". " << arr[i].nombre
        << " | " << arr[i].telefono
        << " | " << arr[i].correo << "\n";
}

int main() {
    ArregloDinamico agenda;   // almacenamiento principal
    ListaEnlazada eliminados; // lista enlazada de eliminados
    Pila historial;           // pila de operaciones
    Cola pendientes;          // cola de contactos pendientes

    int opcion = -1;
    while (opcion != 0) {
        cout << "\n==============================================\n";
        cout << "   GESTOR DE AGENDA DE CONTACTOS  (ISB-08)\n";
        cout << "   Autor: Erny Armando Chavarria Mora\n";
        cout << "==============================================\n";
        cout << " 1. Agregar contacto\n";
        cout << " 2. Listar contactos (con ordenamiento)\n";
        cout << " 3. Buscar contacto (secuencial / binaria)\n";
        cout << " 4. Eliminar contacto (lista enlazada)\n";
        cout << " 5. Historial de operaciones (pila)\n";
        cout << " 6. Contactos pendientes (cola)\n";
        cout << " 7. Arbol de contactos (BST, recorrido inorden)\n";
        cout << " 8. Contactos eliminados (lista enlazada)\n";
        cout << " 0. Salir\n";
        cout << " Opcion: ";
        cin >> opcion;
        cin.ignore(); // limpia el salto de linea pendiente
        if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); opcion = -1; continue; }

        if (opcion == 1) {
            cout << "\n  -- Agregar contacto --\n";
            Contacto c = leerContacto();
            agenda.agregar(c);
            historial.push("AGREGAR", c.nombre + " (" + c.telefono + ")");
            cout << "  [OK] Contacto agregado.\n";
        }
        else if (opcion == 2) {
            if (agenda.tam() == 0) { cout << "\n  No hay contactos registrados.\n"; continue; }
            int crit;
            cout << "\n  Ordenar por: 1) Sin ordenar  2) Nombre  3) Telefono : ";
            cin >> crit; cin.ignore();
            if (crit == 2) ordenarPorNombre(agenda);
            else if (crit == 3) ordenarPorTelefono(agenda);
            listarContactos(agenda);
        }
        else if (opcion == 3) {
            if (agenda.tam() == 0) { cout << "\n  No hay contactos registrados.\n"; continue; }
            int modo;
            cout << "\n  Busqueda: 1) Secuencial por nombre  2) Secuencial por telefono"
                << "  3) Binaria por nombre (ordena primero)\n  Opcion: ";
            cin >> modo; cin.ignore();
            string clave;
            int pos = -1;
            if (modo == 1 || modo == 3) {
                cout << "  Nombre a buscar: ";
                getline(cin, clave);
                if (modo == 1) pos = busquedaSecuencialNombre(agenda, clave);
                else {
                    ordenarPorNombre(agenda); // la binaria exige orden
                    pos = busquedaBinariaNombre(agenda, clave);
                }
            }
            else if (modo == 2) {
                cout << "  Telefono a buscar: ";
                getline(cin, clave);
                pos = busquedaSecuencialTelefono(agenda, clave);
            }
            else { cout << "  [!] Opcion invalida.\n"; continue; }

            if (pos >= 0)
                cout << "  [OK] Encontrado: " << agenda[pos].nombre << " | "
                << agenda[pos].telefono << " | " << agenda[pos].correo << "\n";
            else
                cout << "  [!] Contacto no encontrado.\n";
        }
        else if (opcion == 4) {
            if (agenda.tam() == 0) { cout << "\n  No hay contactos registrados.\n"; continue; }
            cout << "\n  Nombre a eliminar: ";
            string nombre;
            getline(cin, nombre);
            int pos = busquedaSecuencialNombre(agenda, nombre);
            if (pos < 0) { cout << "  [!] Contacto no encontrado.\n"; continue; }
            // La eliminacion se registra en la lista enlazada de eliminados
            eliminados.insertarAlInicio(agenda[pos]);
            agenda.eliminarEn(pos);
            historial.push("ELIMINAR", nombre);
            cout << "  [OK] Contacto eliminado y movido a la lista de eliminados.\n";
        }
        else if (opcion == 5) {
            cout << "\n  -- HISTORIAL (ultima operacion primero) --\n";
            if (historial.vacia()) cout << "  (Sin operaciones registradas)\n";
            else historial.mostrar();
        }
        else if (opcion == 6) {
            int op6;
            cout << "\n  1) Encolar contacto pendiente  2) Ver pendientes  3) Transferir todos a la agenda\n  Opcion: ";
            cin >> op6; cin.ignore();
            if (op6 == 1) {
                cout << "  -- Nuevo contacto pendiente --\n";
                pendientes.encolar(leerContacto());
                cout << "  [OK] Contacto encolado.\n";
            }
            else if (op6 == 2) {
                cout << "  -- PENDIENTES (orden de llegada) --\n";
                if (pendientes.vacia()) cout << "  (Cola vacia)\n";
                else pendientes.mostrar();
            }
            else if (op6 == 3) {
                if (pendientes.vacia()) { cout << "  (Cola vacia, nada que transferir)\n"; continue; }
                int n = 0;
                while (!pendientes.vacia()) {
                    Contacto c = pendientes.desencolar();
                    agenda.agregar(c);
                    historial.push("AGREGAR", c.nombre + " (desde cola)");
                    n++;
                }
                cout << "  [OK] " << n << " contacto(s) transferidos a la agenda.\n";
            }
            else cout << "  [!] Opcion invalida.\n";
        }
        else if (opcion == 7) {
            if (agenda.tam() == 0) { cout << "\n  No hay contactos registrados.\n"; continue; }
            // Se reconstruye el BST con los contactos actuales
            BST arbol;
            for (int i = 0; i < agenda.tam(); i++) arbol.insertar(agenda[i]);
            cout << "\n  -- ARBOL BINARIO DE BUSQUEDA (recorrido INORDEN = alfabetico) --\n";
            arbol.mostrarInorden();
        }
        else if (opcion == 8) {
            cout << "\n  -- CONTACTOS ELIMINADOS (lista enlazada) --\n";
            if (eliminados.vacia()) cout << "  (Ningun contacto eliminado)\n";
            else eliminados.mostrar();
        }
        else if (opcion != 0) {
            cout << "  [!] Opcion invalida.\n";
        }
    }
    cout << "\n  Hasta pronto.\n";
    return 0;
}
