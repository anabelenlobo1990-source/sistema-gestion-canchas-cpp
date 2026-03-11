#include <iostream>
#include "Reportes.h"
#include"Validaciones.h"
using namespace std;

void menuReportes() {
    int opcion;

    do {
        system("cls");

        cout << "========== MENU DE REPORTES ==========\n";
        cout << "1) Cliente mas frecuente\n";
        cout << "2) Tiempo promedio de un alquiler\n";
        cout << "3) Reservas del dia actual\n";
        cout << "4) Metodo de pago mas utilizado\n";
        cout << "5) Recaudacion por dia\n";
        cout << "6) Recaudacion por mes\n";
        cout << "7) Clientes dado de alta mes actual\n";
        cout << "8) Cancha mas alquilada\n";
        cout << "0) Volver al menu principal\n";
        cout << "---------------------------------------\n";
        cout << "Ingrese una opcion: ";

        opcion = leerEntero();

        system("cls");

        switch (opcion) {
            case 1:
                reporteClienteMasFrecuente();
                break;

            case 2:
                tiempoPromedioDeUnAlquiler();
                break;

            case 3:
                reservasDiaActual();
                break;

            case 4:
                formaPagoMasUtilizada();
                break;

            case 5:
                recaudacionPorDia();
                break;

            case 6:
                recaudacionPorMes();
                break;

            case 7:
                clientesAltaPorMes();
                break;

            case 8:
                canchaMasAlquilada();
                break;

            case 0:
                cout << "Volviendo al menu principal...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
                break;
        }

        cout << endl;
        system("pause");

    } while (opcion != 0);
}
