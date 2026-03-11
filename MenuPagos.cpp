#include <iostream>
#include "MenuPagos.h"
#include "Pagos.h"
#include "ArchivoPagos.h"
#include"Validaciones.h"

using namespace std;

void menuPagos() {
    int opc;

    do {
        system("cls");
        cout << "===== MENU PAGOS =====\n";
        cout << "1) Registrar pago\n";
        cout << "2) Listar pagos\n";
        cout << "3) Buscar pago por ID\n";
        cout << "4) Modificar pago\n";
        cout << "5) Eliminar pago\n";
        cout << "0) Volver\n";
        cout << "-----------------------------\n";
        cout << "Opcion: ";

        opc = leerEntero();

        switch (opc) {

        // ----------------------------------------------------------
        case 1: {
            system("cls");
            Pagos reg;

            if (reg.Cargar() == false) {
                cout << "\nERROR: No se pudo cargar el pago. Intentelo nuevamente.\n";
                system("pause");
                break;
            }

            ArchivoPagos arch("pagos.dat");
            arch.Guardar(reg);

            cout << "\nPago registrado exitosamente.\n";
            system("pause");
        }
        break;

        // ----------------------------------------------------------
        case 2: {
            system("cls");
            ArchivoPagos arch("pagos.dat");
            int cant = arch.CantidadRegistros();

            for (int i = 0; i < cant; i++) {
                Pagos reg = arch.Leer(i);
                if (!reg.getEliminado()) {
                    reg.Mostrar();
                }
            }
            system("pause");
        }
        break;

        // ----------------------------------------------------------
        case 3: {
            system("cls");
            int id;
            cout << "ID del pago a buscar: ";
             id=leerEntero();

            ArchivoPagos arch("pagos.dat");
            int pos = arch.Buscar(id);

            if (pos >= 0) {
                Pagos reg = arch.Leer(pos);
                reg.Mostrar();
            } else {
                cout << "No se encontro ese pago.\n";
            }

            system("pause");
        }
        break;

        // ----------------------------------------------------------
        case 4: {
            system("cls");
            int id;
            cout << "ID del pago a modificar: ";
             id=leerEntero();

            ArchivoPagos arch("pagos.dat");
            int pos = arch.Buscar(id);

            if (pos >= 0) {
                Pagos reg = arch.Leer(pos);

                cout << "\n--- Datos actuales ---\n";
                reg.Mostrar();

                cout << "\n--- Ingrese los nuevos datos ---\n";
                reg.Cargar();

                arch.ModificarRegistro(reg, pos);

                cout << "Pago modificado.\n";
            } else {
                cout << "No existe ese pago.\n";
            }

            system("pause");
        }
        break;

        // ----------------------------------------------------------
        case 5: {
            system("cls");
            int id;
            cout << "ID del pago a eliminar: ";
             id=leerEntero();

            ArchivoPagos arch("pagos.dat");
            int pos = arch.Buscar(id);

            if (pos >= 0) {
                Pagos reg = arch.Leer(pos);
                reg.setEliminado(true);

                arch.ModificarRegistro(reg, pos);

                cout << "Pago eliminado correctamente.\n";
            } else {
                cout << "No existe ese pago.\n";
            }

            system("pause");
        }
        break;

        case 0:
            break;

        default:
            cout << "Opcion incorrecta.\n";
            system("pause");
        }

    } while (opc != 0);
}
