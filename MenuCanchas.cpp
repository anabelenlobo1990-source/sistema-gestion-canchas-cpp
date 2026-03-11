#include <iostream>
#include "MenuCanchas.h"
#include "Cancha.h"
#include "ArchivoCancha.h"
#include"Validaciones.h"

using namespace std;

void menuCanchas() {
    int opc;

    do {
        system("cls");
        cout << "===== MENU CANCHAS =====\n";
        cout << "1) Agregar cancha\n";
        cout << "2) Listar canchas\n";
        cout << "3) Buscar cancha por ID\n";
        cout << "4) Modificar cancha\n";
        cout << "5) Eliminar cancha\n";
        cout << "0) Volver al menu principal\n";
        cout << "-----------------------------\n";
        cout << "Opcion: ";

        opc = leerEntero();

        switch (opc) {

        case 1: {
            system("cls");
            Cancha reg;

            if (reg.Cargar() == false) {
                cout << "\nERROR: No se pudo cargar la cancha. Intentelo nuevamente.\n";
                system("pause");
                break;   // NO guardamos nada
            }

            ArchivoCancha arch("canchas.dat");
            arch.Guardar(reg);

            cout << "\nCancha registrada exitosamente.\n";
            system("pause");
        }
        break;

        case 2: {
            system("cls");
            ArchivoCancha arch("canchas.dat");
            int cant = arch.CantidadRegistros();

            for (int i = 0; i < cant; i++) {
                Cancha reg = arch.Leer(i);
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

            ArchivoCancha arch("canchas.dat");
            int indice = arch.Buscar(id);

            if (indice >= 0) {
                Cancha reg = arch.Leer(indice);
                reg.Mostrar();
            } else {
                cout << "No existe una cancha con ese ID.\n";
            }
            system("pause");
        }
        break;

        case 4: {
            system("cls");
            int id;
            cout << "ID a modificar: ";
             id=leerEntero();

            ArchivoCancha arch("canchas.dat");
            int indice = arch.Buscar(id);

            if (indice >= 0) {
                Cancha reg = arch.Leer(indice);

                cout << "\nDATOS ACTUALES:\n";
                reg.Mostrar();

                cout << "\nINGRESE NUEVOS DATOS:\n";
                reg.Cargar();

                arch.ModificarRegistro(reg, indice);

                cout << "Cancha modificada.\n";
            } else {
                cout << "No existe cancha.\n";
            }
            system("pause");
        }
        break;

        case 5: {
            system("cls");
            int id;
            cout << "ID a eliminar: ";
             id=leerEntero();

            ArchivoCancha arch("canchas.dat");
            int indice = arch.Buscar(id);

            if (indice >= 0) {
                Cancha reg = arch.Leer(indice);
                reg.setEliminado(true);
                arch.ModificarRegistro(reg, indice);

                cout << "Cancha eliminada.\n";
            } else {
                cout << "No existe cancha.\n";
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
