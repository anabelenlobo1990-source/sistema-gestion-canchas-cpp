#include <iostream>
#include "menuReservas.h"
#include "ArchivoReserva.h"
#include "Reserva.h"
#include"Validaciones.h"

using namespace std;

void menuReservas() {
    ArchivoReserva archivo("reservas.dat");
    int opcion;


    do {
        system("cls");
        cout << "----------------------------------\n";
        cout << "          MENU DE RESERVAS\n";
        cout << "----------------------------------\n";
        cout << "1. Crear reserva\n";
        cout << "2. Listar reservas\n";
        cout << "3. Buscar reserva por ID\n";
        cout << "4. Modificar reserva\n";
        cout << "5. Eliminar reserva\n";
        cout << "0. Volver al menu principal\n";
        cout << "----------------------------------\n";
        cout << "Opcion: ";

        opcion = leerEntero();

        switch(opcion){

        case 1: {
            system("cls");
            Reserva reg;

            if (reg.Cargar() == false) {     // Si falló la carga, NO guardamos
                cout << "\nERROR: No se pudo cargar la reserva. Intentelo nuevamente.\n";
                system("pause");
                break;
            }

            ArchivoReserva arch("reservas.dat");
            if (arch.Guardar(reg)) {
                cout << "\nReserva registrada exitosamente.\n";
            }
            else {
                cout << "\nERROR al guardar la reserva.\n";
            }

            system("pause");
        }
            break;


        case 2: {
            system("cls");
            int cant = archivo.CantidadRegistros();
            for(int i = 0; i < cant; i++){
                Reserva r = archivo.Leer(i);
                r.Mostrar();
            }
            system("pause");
        }
            break;

        case 3: {
            system("cls");
            int id;
            cout << "Ingrese ID de la reserva: ";
             id=leerEntero();

            int pos = archivo.Buscar(id);
            if(pos >= 0){
                Reserva r = archivo.Leer(pos);
                r.Mostrar();
            } else {
                cout << "No existe reserva con ese ID\n";
            }
            system("pause");
        }
            break;

        case 4: {
            system("cls");
            int id;
            cout << "ID de la reserva a modificar: ";
             id=leerEntero();

            int pos = archivo.Buscar(id);
            if(pos >= 0){
                Reserva r = archivo.Leer(pos);

                int nuevoCliente, nuevaCancha;


                cout << "Nuevo ID cliente: ";
                 nuevoCliente=leerEntero();
                r.setIdCliente(nuevoCliente);

                cout << "Nuevo ID cancha: ";
                 nuevaCancha=leerEntero();
                r.setIdCancha(nuevaCancha);


                archivo.ModificarRegistro(r, pos);
                cout << "Reserva modificada!\n";
            } else {
                cout << "Reserva no encontrada.\n";
            }
            system("pause");
        }
            break;

        case 5: {
            system("cls");
            int id;
            cout << "ID a cancelar: ";
            id = leerEntero();

            int pos = archivo.Buscar(id);
            if (pos >= 0) {
                Reserva r = archivo.Leer(pos);   // leo la reserva
                r.Cancelar();                    // llamo al método
                archivo.ModificarRegistro(r, pos); //guardo cambios

                cout << "Reserva cancelada correctamente!\n";
            }
            else {
                cout << "Reserva no encontrada.\n";
            }
            system("pause");
        }
            break;
        }

    } while(opcion != 0);
}
