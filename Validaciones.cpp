#include "Validaciones.h"
#include "Fecha.h"
#include "ArchivoReserva.h"
#include <iostream>
#include <cstring>
using namespace std;


// VALIDAR SI LA ENTRADA ES ENTERA
//--------------------------------------------
bool validarEntero() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(9999, '\n');
        return false;
    }
    return true;
}

// LEER UN ENTERO VALIDADO EN UN RANGO
//--------------------------------------------

int leerEntero() {
    int valor;

    while(true){

        cin >> valor;

        if(cin.fail()){     // si hubo error (letra en vez de número)
            cin.clear();    // limpia el error
            cin.ignore(1000, '\n'); // descarta lo que quedó
            cout << "Valor invalido. Ingrese un numero entero: ";
        }
        else{
            cin.ignore(1000, '\n'); // limpia el enter
            return valor;           // OK → devuelvo el número
        }
    }
}


// VALIDAR CADENA NO VACIA
//--------------------------------------------
bool validarCadenaVacia(const char* cad) {
    return strlen(cad) > 0;
}



// VALIDAR EMAIL (FORMATO MINIMO)
//--------------------------------------------
bool validarEmail(const char* email) {
    const char* arroba = strchr(email, '@');
    if (arroba == nullptr) return false;

    const char* punto = strrchr(email, '.');
    if (punto == nullptr) return false;

    return punto > arroba;
}




// VALIDAR FECHA
//--------------------------------------------
bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

bool validarFecha(int dia, int mes, int anio) {
    if (anio < 2000 || anio > 2100) return false;
    if (mes < 1 || mes > 12) return false;

    int diasMes[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (esBisiesto(anio)) diasMes[1] = 29;

    if (dia < 1 || dia > diasMes[mes - 1]) return false;
    return true;
}

// CONFIRMACIONES (S/N)
//--------------------------------------------  VER MAS ADELANTE
/*bool confirmarAccion(const char* mensaje) {
    char opcion;
    cout << mensaje << " (S/N): ";
    cin >> opcion;
    opcion = toupper(opcion);
    return opcion == 'S';
}*/

//---------------------------------------------------------------
bool validarDni(const char* dni){
    int cont = 0;

    while(dni[cont] != '\0'){
        int n = dni[cont] - '0';
        if(n < 0 || n > 9){
            return false;
        }
        cont++;
    }
    return true;
}

//--------------------------------------------------------------------


bool validarSinNumeros(const char *cad){
    int i = 0;
    while(cad[i] != '\0'){
        if (cad[i] >= '0' && cad[i] <= '9'){
            return false;
        }
        i++;
    }
    return true;
}

//-----------------------------------------------------------------------
bool esMayorOIgual(const Fecha &f1, const Fecha &f2) {
    if (f1.getAnio() > f2.getAnio()) return true;
    if (f1.getAnio() < f2.getAnio()) return false;

    if (f1.getMes() > f2.getMes()) return true;
    if (f1.getMes() < f2.getMes()) return false;

    if (f1.getDia() >= f2.getDia()) return true;

    return false;
}

//---------------------------------------------------------------------------
bool fechasIguales(const Fecha& f1, const Fecha& f2) {
    return f1.getDia() == f2.getDia() &&
           f1.getMes() == f2.getMes() &&
           f1.getAnio() == f2.getAnio();
}


//----------------------------------------------------------------------------
bool reservaDisponible(int idCancha,const Fecha& fecha,int horaInicio,int duracionMin) {

    ArchivoReserva arch("reservas.dat");


    return !arch.haySuperposicion(idCancha, fecha, horaInicio, duracionMin);
}

//----------------------------------------------------------------------------

