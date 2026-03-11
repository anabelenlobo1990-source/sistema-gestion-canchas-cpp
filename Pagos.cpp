#include "Fecha.h"
#include "Pagos.h"
#include"Validaciones.h"
#include"ArchivoPagos.h"
#include"ArchivoReserva.h"
#include<iostream>
#include<cstring>

using namespace std;

 Pagos::Pagos() {
    _idPago=0;
    _idReserva = 0;
    strcpy(_formasDePago,"");
    _importe=0;
    _eliminado = false;
}

    //getters y setters


    void Pagos::setIdPago(int idPago){ _idPago = idPago;}
    void Pagos::setIdReserva(int idReserva){ _idReserva = idReserva;}
    void Pagos::setFechaPago(Fecha fechaPago){_fechaPago=fechaPago;}
    void Pagos::setFormasDePago(const char* formasDePago) {strcpy(_formasDePago, formasDePago);}
    void Pagos::setImporte(int importe){_importe=importe;}
    void Pagos::setEliminado(bool eliminado) {_eliminado = eliminado;}


    int Pagos::getIdPago() {return _idPago;}
    int Pagos::getIdReserva() {return _idReserva;}
    Fecha Pagos::getFechaPago() {return _fechaPago;}
    const char* Pagos::getFormasDePago() {return _formasDePago;}
    int Pagos::getImporte() {return _importe;}
    bool Pagos::getEliminado() {return _eliminado;}


    // metodos

bool Pagos::Cargar(){

    ArchivoPagos archPag("pagos.dat");
    ArchivoReserva archRes("reservas.dat");

    cout << "ID Pago: ";
    _idPago = leerEntero();
    while (_idPago < 1 || _idPago > 99999) {
        cout << "ID invalido. Ingrese un numero entre 1 y 99999: ";
        _idPago = leerEntero();
    }


    if (archPag.existeID(_idPago)) {
        cout << "ERROR: Ese ID de pago ya existe.\n";
        return false;
    }


    cout << "ID Reserva: ";
    _idReserva = leerEntero();

    while (_idReserva < 1 || _idReserva > 99999) {
        cout << "ID invalido. Ingrese un numero entre 1 y 99999: ";
        _idReserva = leerEntero();
    }


    if (!archRes.existeID(_idReserva)) {
        cout << "ERROR: No existe una reserva con ese ID.\n";
        return false;
    }

    int posRes = archRes.Buscar(_idReserva);
    Reserva r = archRes.Leer(posRes);

    if (r.getEliminado()) {
        cout << "ERROR: La reserva esta eliminada.\n";
        return false;
    }


    if (r.getEstado()[0] == 'C') {
        cout << "ERROR: La reserva esta CANCELADA. No se puede pagar.\n";
        return false;
    }

    if (r.getEstado()[0] == 'P') {
        cout << "ERROR: La reserva ya esta PAGADA.\n";
        return false;
    }


    cout << "Fecha de Pago:\n";
    if (!_fechaPago.cargar()) {
        cout << "Fecha invalida.\n";
        return false;
    }

    if (!esMayorOIgual(_fechaPago, r.getFechaReserva())) {
        cout << "ERROR: La fecha de pago no puede ser anterior a la reserva.\n";
        return false;
    }

    cout << "\nSeleccione forma de pago:\n";
    cout << "1. Efectivo\n";
    cout << "2. Transferencia\n";
    cout << "3. Mercado Pago\n";
    cout << "4. Tarjeta de Credito\n";
    cout << "5. Tarjeta de Debito\n";
    cout << "Opcion: ";

    int opcion = leerEntero();
    switch (opcion) {
        case 1: strcpy(_formasDePago, "Efectivo"); break;
        case 2: strcpy(_formasDePago, "Transferencia"); break;
        case 3: strcpy(_formasDePago, "Mercado Pago"); break;
        case 4: strcpy(_formasDePago, "Tarjeta Credito"); break;
        case 5: strcpy(_formasDePago, "Tarjeta Debito"); break;
        default:
            cout << "Opcion invalida. Se asigno 'Efectivo' por defecto.\n";
            strcpy(_formasDePago, "Efectivo");
            break;
    }


    cout << "Importe: ";
    cin >> _importe;

   if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "ERROR: Importe invalido.\n";
        return false;
    }


    if (_importe != r.getMonto()) {
        cout << "ERROR: El importe debe ser exactamente $" << r.getMonto() << endl;
        return false;
    }

    _eliminado = false;

    r.setEstado("PAGADO");
    archRes.ModificarRegistro(r, posRes);


    return true;
}

void Pagos::Mostrar(){

    cout << "-----------------------------\n";
    cout << "ID Pago : " << _idPago << endl;
    cout << "ID Reserva : " << _idReserva << endl;
    cout << "Fecha de pago: " << _fechaPago.toString() << endl;
    cout << "Formas de pago     : " << _formasDePago << endl; // VER ESTO
    cout << "Importe   : " << _importe << endl;
    cout << "Eliminado  : " << (_eliminado ? "SI" : "NO") << endl;
    cout << "-----------------------------\n";

}
