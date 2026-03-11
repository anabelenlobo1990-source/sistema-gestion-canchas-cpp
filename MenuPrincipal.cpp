
#include <iostream>
#include"Validaciones.h"
using namespace std;

void menuClientes();
void menuCanchas();
void menuReservas();
void menuPagos();
void menuReportes();

void menuPrincipal() {

    int opcion;

    do {
        system("cls");

        cout << "=====================================\n";
        cout << "         SISTEMA DE CANCHAS\n";
        cout << "=====================================\n";
        cout << "1) Clientes\n";
        cout << "2) Canchas\n";
        cout << "3) Reservas\n";
        cout << "4) Pagos\n";
        cout << "5) Reportes\n";
        cout << "0) Salir\n";
        cout << "-------------------------------------\n";
        cout << "Ingrese una opcion: ";

        opcion = leerEntero();
        while (opcion < 0 || opcion > 5) {

            cout << "Opción invalida. Ingrese entre 0 y 5: ";
            opcion = leerEntero();
        }

        system("cls");

        switch(opcion) {

            case 1:
                menuClientes();
                break;

            case 2:
                menuCanchas();
                break;

            case 3:
                menuReservas();
                break;

            case 4:
                menuPagos();
                break;

            case 5:
                menuReportes();
                break;

            case 0:
                cout << "Saliendo del sistema...\n";
                break;

            default:
                cout << "Opcion invalida. Intente nuevamente.\n";
                system("pause");
        }

    } while(opcion != 0);
}
