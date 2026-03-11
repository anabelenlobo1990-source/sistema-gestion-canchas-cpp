#include "Fecha.h"
#include "Cliente.h"
#include"Validaciones.h"
#include"ArchivoCliente.h"
#include<iostream>
#include<cstring>

using namespace std;

    Cliente::Cliente() {
    _idCliente = 0;
    strcpy(_dni, "");
    strcpy(_nombre, "");
    strcpy(_apellido, "");
    strcpy(_telefono, "");
    strcpy(_email, "");
    _eliminado = false;
}


    //getters y setters

    void Cliente::setIdCliente(int idCliente){ _idCliente = idCliente;}
    void Cliente::setDni(const char* dni) {strcpy(_dni, dni);}
    void Cliente::setNombre(const char* nombre) {strcpy(_nombre, nombre);}
    void Cliente::setApellido(const char* apellido) {strcpy(_apellido, apellido);}
    void Cliente::setTelefono(const char* telefono) {strcpy(_telefono, telefono);}
    void Cliente::setEmail(const char* email) {strcpy(_email, email);}
    void Cliente::setFechaAlta(Fecha fechaAlta){_fechaAlta=fechaAlta;}
    void Cliente::setEliminado(bool eliminado) {_eliminado = eliminado;}


    int Cliente::getIdCliente() {return _idCliente;}

    const char* Cliente::getDni() {return _dni;}

    const char* Cliente::getNombre() {return _nombre;}

    const char* Cliente::getApellido() {return _apellido;}

    const char* Cliente::getTelefono() {return _telefono;}

    const char* Cliente::getEmail() {return _email;}

    Fecha Cliente::getFechaAlta(){return _fechaAlta;}

    bool Cliente::getEliminado() {return _eliminado;}


    // metodos

bool Cliente::Cargar() {

    ArchivoCliente archCli("clientes.dat");

    // ======= ID CLIENTE =======
    cout << "ID Cliente: ";
    _idCliente = leerEntero();

    while (_idCliente < 1 || _idCliente > 99999) {
        cout << "ID invalido. Ingrese un numero entre 1 y 99999: ";
        _idCliente = leerEntero();
    }

    while (archCli.existeID(_idCliente)) {
        cout << "ERROR: Ese ID ya existe. Ingrese otro: ";
        _idCliente = leerEntero();

        while (_idCliente < 1 || _idCliente > 99999) {
            cout << "ID invalido. Ingrese un numero entre 1 y 99999: ";
            _idCliente = leerEntero();
        }
    }
    //======= DNI =======
    cout << "DNI: ";
    cin.getline(_dni, 11);

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Demasiados caracteres para DNI. Max 10.\n";
        return false;
    }

    if (!validarDni(_dni)) {
        cout << "DNI invalido. Debe contener SOLO numeros y tener 8 a 10 digitos.\n";
        return false;
    }


    // ======= NOMBRE =======
    cout << "Nombre: ";
    cin.getline(_nombre, sizeof(_nombre));

    if(!validarCadenaVacia(_nombre) || !validarSinNumeros(_nombre)){
        cout << "El NOMBRE no puede estar vacio ni contener numeros.\n";
        return false;
    }


    // ======= APELLIDO =======
    cout << "Apellido: ";
    cin.getline(_apellido, sizeof(_apellido));

   if(!validarCadenaVacia(_apellido) || !validarSinNumeros(_apellido)){
        cout << "El APELLIDO no puede estar vacio ni contener numeros.\n";
        return false;
}

    // ======= TELEFONO =======
    cout << "Telefono: ";
    cin.getline(_telefono, sizeof(_telefono));

    if (!validarCadenaVacia(_telefono)) {
        cout << "El TELEFONO no puede quedar vacio.\n";
        return false;
    }


    // ======= EMAIL =======
    cout << "Email: ";
    cin.getline(_email, sizeof(_email));

    if (!validarEmail(_email)) {
        cout << "Email invalido.\n";
        return false;
    }

    // ======= FECHA ALTA =======

    _fechaAlta = Fecha().hoy();

    // ======= ESTADO =======
    _eliminado = false;

    return true;
}

void Cliente::Mostrar(){

    cout << "-----------------------------\n";
    cout << "ID Cliente : " << _idCliente << endl;
    cout << "DNI        : " << _dni << endl;
    cout << "Nombre     : " << _nombre << endl;
    cout << "Apellido   : " << _apellido << endl;
    cout << "Telefono   : " << _telefono << endl;
    cout << "Email      : " << _email << endl;
    cout << "Fecha de alta: " << _fechaAlta.toString() << endl;
    cout << "Eliminado  : " << (_eliminado ? "SI" : "NO") << endl;
    cout << "-----------------------------\n";

}
