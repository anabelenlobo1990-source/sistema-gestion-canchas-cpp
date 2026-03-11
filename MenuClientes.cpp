#include <iostream>
#include "MenuClientes.h"
#include "Cliente.h"
#include "ArchivoCliente.h"
#include "Validaciones.h"


using namespace std;

void menuClientes() {
    int opc;

    do {
        system("cls");
        cout << "===== MENU CLIENTES =====\n";
        cout << "1) Agregar cliente\n";
        cout << "2) Listar clientes\n";
        cout << "3) Buscar cliente por ID\n";
        cout << "4) Modificar cliente\n";
        cout << "5) Eliminar cliente\n";
        cout << "0) Volver al menu principal\n";
        cout << "-----------------------------\n";
        cout << "Opcion: ";

        opc = leerEntero();

        switch (opc) {
        case 1: {
             system("cls");
            Cliente reg;

            if (reg.Cargar() == false) {
                cout << "\nERROR: No se pudo cargar el cliente. Intentelo nuevamente.\n";
                system("pause");
                break;
            }

            ArchivoCliente arch("clientes.dat");
            arch.Guardar(reg);

            cout << "\nCliente registrado exitosamente.\n";
            system("pause");
        }
            break;

        case 2: {
            system("cls");
            ArchivoCliente arch("clientes.dat");
            int cant = arch.CantidadRegistros();

            for (int i = 0; i < cant; i++) {
                Cliente reg = arch.Leer(i);
                if (!reg.getEliminado()) {
                    reg.Mostrar();
                }
            }
            system("pause");
        }
            break;

        case 3: {
            system("cls");
            int id;
            cout << "Ingrese ID a buscar: ";
             id=leerEntero();

            ArchivoCliente arch("clientes.dat");
            int indice = arch.Buscar(id);

            if (indice >= 0) {
                Cliente reg = arch.Leer(indice);
                reg.Mostrar();
            } else {
                cout << "No existe cliente con ese ID.\n";
            }
            system("pause");
        }
            break;

        case 4: {
            system("cls");
            int id;
            cout << "ID a modificar: ";
             id=leerEntero();

            ArchivoCliente arch("clientes.dat");
            int indice = arch.Buscar(id);

            if (indice >= 0) {
                Cliente reg = arch.Leer(indice);
                reg.Cargar();
                arch.ModificarRegistro(reg, indice);
                cout << "Cliente modificado.\n";
            } else {
                cout << "No existe cliente.\n";
            }
            system("pause");
        }
            break;

        case 5: {
            system("cls");
            int id;
            cout << "ID a eliminar: ";
             id=leerEntero();

            ArchivoCliente arch("clientes.dat");
            int indice = arch.Buscar(id);

            if (indice >= 0) {
                Cliente reg = arch.Leer(indice);
                reg.setEliminado(true);
                arch.ModificarRegistro(reg,indice);
                cout << "Cliente eliminado.\n";
            } else {
                cout << "No existe cliente.\n";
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
