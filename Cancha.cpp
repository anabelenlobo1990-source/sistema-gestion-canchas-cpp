#include "Cancha.h"
#include"Validaciones.h"
#include "ArchivoCancha.h"
#include<iostream>
#include<cstring>

using namespace std;

    Cancha::Cancha() {
    _idCancha = 0;
    strcpy(_nombre, "");
    strcpy(_deporte, "");
    _precioHora=0;
    strcpy(_estado, "");
    _eliminado = false;
}



//getters y setters

    void Cancha::setIdCancha(int idCancha){ _idCancha = idCancha;}
    void Cancha::setNombre(const char* nombre) {strcpy(_nombre, nombre);}
    void Cancha::setDeporte(const char* deporte) {strcpy(_deporte, deporte);}
    void Cancha::setPrecioHora(int precioHora) {_precioHora= precioHora;}
    void Cancha::setEstado(const char* estado) {strcpy(_estado, estado);}
    void Cancha::setEliminado(bool eliminado) {_eliminado = eliminado;}


    int Cancha::getIdCancha() {return _idCancha;}

    const char* Cancha::getNombre() {return _nombre;}

    const char* Cancha::getDeporte() {return _deporte;}

    int Cancha::getPrecioHora() {return _precioHora;}

    const char* Cancha::getEstado() {return _estado;}

    bool Cancha::getEliminado() {return _eliminado;}


      // metodos

bool Cancha::Cargar() {

    ArchivoCancha arch("canchas.dat");

    cout << "ID Cancha: ";
    _idCancha = leerEntero();

    while (_idCancha < 1 || _idCancha > 99999) {
        cout << "ID invalido. Ingrese entre 1 y 99999: ";
        _idCancha = leerEntero();
    }

    if (arch.existeID(_idCancha)) {
        cout << "ERROR: Ese ID ya existe.\n";
        return false;
    }

    cout << "Nombre: ";
    cin.getline(_nombre, sizeof(_nombre));

    if (!validarCadenaVacia(_nombre) || !validarSinNumeros(_nombre)) {
        cout << "El NOMBRE no puede estar vacio ni contener numeros.\n";
        return false;
    }


    cout << "Deporte: ";
    cin.getline(_deporte, sizeof(_deporte));


    cout << "Precio de la hora: ";
    cin >> _precioHora;
    while (cin.fail() || _precioHora < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Precio invalido. Ingrese un numero mayor a 0: ";
        cin >> _precioHora;
    }

    cin.ignore(1000, '\n');

    cout << "Estado (Disponible/Ocupado): ";
    cin.getline(_estado, sizeof(_estado));

    if (!validarCadenaVacia(_estado)) {
        cout << "El ESTADO no puede quedar vacio.\n";
        return false;
    }

    _eliminado = false;
    return true;
}

void Cancha::Mostrar(){

    cout << "-----------------------------\n";
    cout << "ID Cancha : " << _idCancha << endl;
    cout << "Nombre     : " << _nombre << endl;
    cout << "Deporte   : " << _deporte << endl;
    cout << "Precio de la hora   : " << _precioHora << endl;
    cout << "Estado: (Disponible/Ocupado):" << _estado << endl;
    cout << "Eliminado  : " << (_eliminado ? "SI" : "NO") << endl;
    cout << "-----------------------------\n";

}

