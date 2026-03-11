#include "Fecha.h"
#include "Reserva.h"
#include"Validaciones.h"
#include "ArchivoReserva.h"
#include "ArchivoCliente.h"
#include "ArchivoCancha.h"
#include<iostream>
#include<cstring>

using namespace std;

    Reserva::Reserva() {
    _idReserva=0;
    _idCliente = 0;
    _idCancha=0;
    _horaInicio=0;
    _duracionMin=0;
    //_fechaReserva;
    _monto=0;
    strcpy(_estado,"");
    _eliminado = false;
}

    //getters y setters


    void Reserva::setIdReserva(int idReserva){ _idReserva = idReserva;}
    void Reserva::setIdCliente(int idCliente){ _idCliente = idCliente;}
    void Reserva::setIdCancha(int idCancha){ _idCancha = idCancha;}
    void Reserva::setFechaReserva(Fecha fechaReserva){_fechaReserva=fechaReserva;}
    void Reserva::setHoraInicio(int horaInicio){_horaInicio=horaInicio;}
    void Reserva::setDuracionMin(int duracionMin){_duracionMin=duracionMin;}
    void Reserva::setMonto(int monto){_monto=monto;}
    void Reserva::setEstado(const char* estado) {strcpy(_estado, estado);}
    void Reserva::setEliminado(bool eliminado) {_eliminado = eliminado;}


    int Reserva::getIdReserva() {return _idReserva;}
    int Reserva::getIdCliente() {return _idCliente;}
    int Reserva::getIdCancha() {return _idCancha;}
    Fecha Reserva::getFechaReserva() {return _fechaReserva;}
    int Reserva::getHoraInicio() {return _horaInicio;}
    int Reserva::getDuracionMin(){return _duracionMin;}
    int Reserva::getMonto() {return _monto;}
    const char* Reserva::getEstado() {return _estado;}
    bool Reserva::getEliminado() {return _eliminado;}


    // metodos

bool Reserva::Cargar() {

    ArchivoReserva archRes("reservas.dat");
    ArchivoCliente archCli("clientes.dat");
    ArchivoCancha archCan("canchas.dat");

    cout << "ID Reserva: ";
    _idReserva = leerEntero();

    while (_idReserva < 1 || _idReserva > 99999 || archRes.existeID(_idReserva)) {

        if (archRes.existeID(_idReserva)) {
            cout << "ERROR: Ese ID de reserva ya existe.\n";
        }
        else {
            cout << "ID invalido. Debe estar entre 1 y 99999.\n";
        }

        cout << "Ingrese nuevamente ID Reserva: ";
        _idReserva = leerEntero();
    }

    cout << "ID Cliente: ";
    _idCliente = leerEntero();

    while (_idCliente < 1 || _idCliente > 99999) {
        cout << "ID invalido. Ingrese un numero entre 1 y 99999: ";
        _idCliente = leerEntero();
    }

    if (!archCli.existeID(_idCliente)) {
        cout << "ERROR: Ese cliente NO existe.\n";
        return false;
    }

    cout << "ID Cancha: ";
    _idCancha = leerEntero();

    while (_idCancha < 1 || _idCancha > 99999) {
        cout << "ID invalido. Ingrese un numero entre 1 y 99999: ";
        _idCancha = leerEntero();
    }

    if (!archCan.existeID(_idCancha)) {
        cout << "ERROR: Esa cancha NO existe.\n";
        return false;
    }

    cout << "Fecha de la reserva:\n";
    if (!_fechaReserva.cargar()) {
        cout << "Fecha invalida.\n";
        return false;
    }
    Fecha hoy = Fecha().hoy();
    if (!esMayorOIgual(_fechaReserva, hoy)) {
    cout << "ERROR: La reserva debe ser desde hoy en adelante.\n";
    return false;
}

    cout << "Hora de inicio (9 a 23): ";
    cin >> _horaInicio;

    while (cin.fail() || _horaInicio < 9 || _horaInicio > 23) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Hora invalida. Solo se permiten horas de 9 a 23. Ingrese nuevamente: ";
        cin >> _horaInicio;
}

    cin.ignore(1000, '\n');

    cout << "Duracion minutos (30, 60, 90, 120): ";
    cin >> _duracionMin;

    while (cin.fail() || (_duracionMin != 30 && _duracionMin != 60 && _duracionMin != 90 && _duracionMin != 120)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Duracion invalida. Solo se permiten 30, 60, 90 o 120 minutos. Ingrese nuevamente: ";
        cin >> _duracionMin;
    }

    if (!reservaDisponible(_idCancha, _fechaReserva, _horaInicio, _duracionMin)) {
        cout << "ERROR: La cancha ya esta reservada en ese horario.\n";
        return false;
    }

    int posCancha = archCan.Buscar(_idCancha);
    if (posCancha < 0) {
        cout << "ERROR: No se pudo obtener la cancha.\n";
        return false;
    }

    Cancha c = archCan.Leer(posCancha);


    int precioHora = c.getPrecioHora();
    _monto = (precioHora * _duracionMin) / 60;


    cout << "Monto calculado automaticamente: $" << _monto << endl;

    cin.ignore(1000, '\n');


    strcpy(_estado, "ACTIVA");

    _eliminado = false;

    return true;
}

void Reserva::Mostrar(){

    cout << "-----------------------------\n";
    cout << "ID Reserva : " << _idReserva << endl;
    cout << "ID Cliente : " << _idCliente << endl;
    cout << "ID Cancha : " << _idCancha << endl;
    cout << "Fecha de la reserva: " << _fechaReserva.toString() << endl;
    cout << "Hora inicio    : " << _horaInicio << endl;
    cout << "Duracion minutos  : " << _duracionMin << endl;
    cout << "Monto   : " << _monto << endl;
    cout << "Estado      : " << _estado << endl;
    cout << "Eliminado  : " << (_eliminado ? "SI" : "NO") << endl;
    cout << "-----------------------------\n";

}

void Reserva::Cancelar() {
    strcpy(_estado, "CANCELADA");
    _eliminado = true;
}
