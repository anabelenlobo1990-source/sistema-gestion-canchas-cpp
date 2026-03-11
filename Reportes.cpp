#include "Reportes.h"
#include "Reserva.h"
#include "Cliente.h"
#include "Fecha.h"
#include "Pagos.h"
#include "ArchivoReserva.h"
#include "ArchivoCancha.h"
#include "ArchivoCliente.h"
#include "ArchivoPagos.h"
#include "Validaciones.h"
#include<ctime>
#include <iostream>
#include <cstring>

using namespace std;


int contarReservasDeCliente(int idCliente) {

    ArchivoReserva archRes("reservas.dat");

    int cantidad = archRes.CantidadRegistros();
    Reserva registro;

    int contador = 0;

    for (int i = 0; i < cantidad; i++) {
        registro = archRes.Leer(i);

        if (!registro.getEliminado() && registro.getIdCliente() == idCliente) {
            contador++;
        }
    }
    return contador;
}

//---------------------------------------------------------------------------------------------------------


void reporteClienteMasFrecuente() {

    ArchivoCliente archCli("clientes.dat");

    Cliente cli;
    Cliente clienteMasFrecuente;
    int maxReservas = 0;

    int totalClientes = archCli.CantidadRegistros();

    for (int i = 0; i < totalClientes; i++) {

        cli = archCli.Leer(i);

        if (!cli.getEliminado()) {

            int cant = contarReservasDeCliente(cli.getIdCliente());

            if (cant > maxReservas) {
                maxReservas = cant;
                clienteMasFrecuente = cli;
            }
        }
    }

    cout << "-----------------------------------\n";
    cout << "CLIENTE MAS FRECUENTE:\n";
    clienteMasFrecuente.Mostrar();
    cout << "Reservas realizadas: " << maxReservas << endl;
    cout << "-----------------------------------\n";
}


//---------------------------------------------------------------------------------------------------------

void tiempoPromedioDeUnAlquiler(){

    ArchivoReserva archRes("reservas.dat");

    int cantidad = archRes.CantidadRegistros();



    int acuTiempo=0;
    int cont=0;

    for(int i=0; i <cantidad; i++){

        Reserva registro = archRes.Leer(i);

        if ( !registro.getEliminado() ) {

            acuTiempo += registro.getDuracionMin();
            cont++;
        }
    }

    if (cont == 0) {

        cout << "No hay reservas para calcular el promedio.\n";

        return;
   }

   float promedio=(float)acuTiempo/cont;


    cout << "PROMEDIO DE UN ALQUILER:\n";
    cout << "-----------------------------------\n";

   cout <<"Es: " << promedio << " minutos.\n";

   cout << "-----------------------------------\n";

}


//---------------------------------------------------------------------------------------------------------

 Fecha fechaActual() {
        time_t t = time(nullptr);
        tm* tiempoLocal = localtime(&t);

        Fecha hoy;

        hoy.setDia(tiempoLocal->tm_mday);
        hoy.setMes(tiempoLocal->tm_mon + 1); // tm_mon va de 0 a 11
        hoy.setAnio(tiempoLocal->tm_year + 1900); // tm_year desde 1900
        return hoy;
    }

//---------------------------------------------------------------------------------------------------------
void reservasDiaActual(){

    ArchivoReserva archRes("reservas.dat");


    int cantidad = archRes.CantidadRegistros();



    Fecha hoy = Fecha().hoy();

    int cantidadHoy = 0;

    for(int i=0; i <cantidad; i++){

        Reserva registro = archRes.Leer(i);
        Fecha f = registro.getFechaReserva();

        if ((!registro.getEliminado()) && (f.getDia() == hoy.getDia()) && (f.getMes() == hoy.getMes()) && (f.getAnio() == hoy.getAnio())) {

            cantidadHoy++;
        }
    }

    Reserva* reservasHoy = new Reserva[cantidadHoy];

    int indice = 0;

    for (int i = 0; i < cantidad; i++) {

        Reserva registro = archRes.Leer(i);
        Fecha f = registro.getFechaReserva();

        if (!registro.getEliminado() &&
            f.getDia() == hoy.getDia() &&
            f.getMes() == hoy.getMes() &&
            f.getAnio() == hoy.getAnio()) {

            reservasHoy[indice] = registro;
            indice++;
        }
    }



    // Mostrar reservas de hoy
    cout << "=== RESERVAS DEL DIA ===\n";
    for (int i = 0; i < cantidadHoy; i++) {
        reservasHoy[i].Mostrar();
    }

    delete[] reservasHoy;
}


//---------------------------------------------------------------------------------------------------------

void formaPagoMasUtilizada(){

    ArchivoPagos archPag("pagos.dat");

    int cantidad = archPag.CantidadRegistros();

    int formasPago[5]={};
    const char* nombresPago[5] = {
        "Efectivo",
        "Transferencia",
        "Mercado Pago",
        "Tarjeta Credito",
        "Tarjeta Debito"
    };
    int FormaPagoMayor=1;
    int MasUtilizado=0;



    for(int i=0; i <cantidad; i++){

        Pagos registro = archPag.Leer(i);


        if (!registro.getEliminado()) {
            const char* metodo = registro.getFormasDePago();

            for (int j = 0; j < 5; j++) {
                if (strcmp(metodo, nombresPago[j]) == 0) {
                    formasPago[j]++;
                }
            }

        }
    }
    for(int i=0; i<5; i++){

        if(formasPago[i]>MasUtilizado){

            MasUtilizado= formasPago[i];
            FormaPagoMayor=i+1;
        }
    }

    cout << "=== METODO DE PAGO MAS UTILIZADO: ===\n";
    cout << "-----------------------------------\n";

   cout <<"Es: " << nombresPago[FormaPagoMayor-1] << ".\n";

   cout << "-----------------------------------\n";
}

//---------------------------------------------------------------------------------------------------------

void recaudacionPorDia() {

    ArchivoPagos archPag("pagos.dat");
    int cantidad = archPag.CantidadRegistros();

    if (cantidad == 0) {
        cout << "No hay pagos registrados.\n";
        return;
    }

    Fecha fechaBuscada;
    cout << "Ingrese la fecha a consultar:\n";
    if (!fechaBuscada.cargar()) {
        cout << "Fecha invalida.\n";
        return;
    }

    float total = 0;

    for (int i = 0; i < cantidad; i++) {
        Pagos p = archPag.Leer(i);

        if (p.getEliminado() == false) {

            if (fechasIguales(p.getFechaPago(), fechaBuscada)) {
                total += p.getImporte();
            }

        }
    }

    cout << "\nRecaudacion total del dia ";
    fechaBuscada.mostrar();
    cout << ": $" << total << endl;
}

//-------------------------------------------------------------------------------------------------

void recaudacionPorMes() {

    ArchivoPagos archPag("pagos.dat");
    int cantidad = archPag.CantidadRegistros();

    if (cantidad == 0) {
        cout << "No hay pagos registrados.\n";
        return;
    }

    int mes, anio;

    cout << "Ingrese mes (1-12): ";
    mes = leerEntero();
    if (mes < 1 || mes > 12) {
        cout << "Mes invalido.\n";
        return;
    }

    cout << "Ingrese anio: ";
    anio = leerEntero();

    float total = 0;

    for (int i = 0; i < cantidad; i++) {
        Pagos p = archPag.Leer(i);

        if (p.getEliminado() == false) {

            Fecha f = p.getFechaPago();

            if (f.getMes() == mes && f.getAnio() == anio) {
                total += p.getImporte();
            }

        }
    }

    cout << "\nRecaudacion total del mes " << mes << "/" << anio;
    cout << ": $" << total << endl;
}


//---------------------------------------------------------------------------------------------------------

void clientesAltaPorMes() {

    ArchivoCliente archCli("clientes.dat");
    int cantidad = archCli.CantidadRegistros();

    if (cantidad == 0) {
        cout << "No hay clientes cargados.\n";
        return;
    }

    int mes, anio;

    cout << "Ingrese mes (1-12): ";
    mes = leerEntero();
    if (mes < 1 || mes > 12) {
        cout << "Mes invalido.\n";
        return;
    }

    cout << "Ingrese anio: ";
    anio = leerEntero();

    bool hay = false;

    cout << "\n=== CLIENTES DADOS DE ALTA EN " << mes << "/" << anio << " ===\n";

    for (int i = 0; i < cantidad; i++) {

        Cliente c = archCli.Leer(i);

        if (!c.getEliminado()) {

            Fecha f = c.getFechaAlta();

            if (f.getMes() == mes && f.getAnio() == anio) {
                c.Mostrar();
                hay = true;
            }
        }
    }

    if (!hay) {
        cout << "No hubo clientes dados de alta en ese periodo.\n";
    }
}

//----------------------------------------------------------------------------------------------
  void canchaMasAlquilada() {

    ArchivoReserva archRes("reservas.dat");
    ArchivoCancha archCan("canchas.dat");

    int cantReservas = archRes.CantidadRegistros();
    int cantCanchas = archCan.CantidadRegistros();

    if (cantReservas == 0 || cantCanchas == 0) {
        cout << "No hay datos suficientes para generar el reporte.\n";
        return;
    }

    int* contador = new int[cantCanchas]{};

    // Contar reservas por cancha
    for (int i = 0; i < cantReservas; i++) {

        Reserva r = archRes.Leer(i);

        if (!r.getEliminado() && r.getEstado()[0] != 'C') {

            int posCancha = archCan.Buscar(r.getIdCancha());
            if (posCancha >= 0) {
                contador[posCancha]++;
            }
        }
    }

    // Buscar la cancha más alquilada (SIN variable max)
    int posMax = -1;

    for (int i = 0; i < cantCanchas; i++) {

        if (posMax == -1 || contador[i] > contador[posMax]) {
            posMax = i;
        }
    }

    if (posMax == -1 || contador[posMax] == 0) {
        cout << "No hay reservas validas.\n";
        delete[] contador;
        return;
    }

    Cancha c = archCan.Leer(posMax);

    cout << "=== CANCHA MAS ALQUILADA ===\n";
    cout << "ID Cancha: " << c.getIdCancha() << endl;
    cout << "Cantidad de reservas: " << contador[posMax] << endl;
    cout << "Precio por hora: $" << c.getPrecioHora() << endl;
    cout << "===========================\n";

    delete[] contador;
}
