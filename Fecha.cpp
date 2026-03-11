#include <iostream>
#include <ctime>
#include "Fecha.h"
#include"Validaciones.h"

using namespace std;

Fecha::Fecha(){
    _dia=0;
    _mes=0;
    _anio=0;
}

Fecha::Fecha(int dia, int mes, int anio){

    _dia=dia;
    _mes=mes;
    _anio=anio;
}

int Fecha::getDia()const {return _dia;}
int Fecha::getMes()const {return _mes;}
int Fecha::getAnio()const {return _anio;}

void Fecha::setDia(int dia){_dia=dia;}
void Fecha::setMes(int mes){_mes=mes;}
void Fecha::setAnio(int anio){_anio=anio;}

bool Fecha::cargar() {
    int d, m, a;

    cout << "  Dia: ";
    d = leerEntero();

    cout << "  Mes: ";
    m = leerEntero();

    cout << "  Anio: ";
    a = leerEntero();


    if (!validarFecha(d, m, a)) {
        cout << "\nFecha invalida.\n";
        return false;
    }

    _dia = d;
    _mes = m;
    _anio = a;

    return true;
}

void Fecha::mostrar() {

    cout << _dia << "/" << _mes << "/" << _anio;
}

std::string Fecha::toString(){

    return std::to_string(_dia)+ "/" + std::to_string(_mes)+ "/" + std::to_string(_anio);
}

Fecha Fecha::hoy() {
    time_t t = time(nullptr);
    tm *fecha = localtime(&t);

    Fecha f;
    f.setDia(fecha->tm_mday);
    f.setMes(fecha->tm_mon + 1);
    f.setAnio(fecha->tm_year + 1900);

    return f;
}
