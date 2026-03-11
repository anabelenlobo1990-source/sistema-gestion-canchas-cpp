#pragma once
#include <string>
#include "Pagos.h"

class ArchivoPagos{

    private:
        std::string _nombreArchivo;


    public:
        ArchivoPagos(std::string nombreArchivo);

        bool Guardar(const Pagos& pagos);
        //bool Guardar(Pagos pagos,int posicion);
        int Buscar(int IDPagos);
        Pagos Leer(int posicion);
        int CantidadRegistros();
        void LeerTodos(int CantidadRegistros, Pagos* vector);
        //int AgregarRegistro(char* nuevoId =(char*)"NADA");
        //int AgregarRegistro(Pagos registro);
       // bool ListarRegistros();
       int ModificarRegistro(Pagos registro , int posicion);
       bool Eliminar(int posicion);
       bool existeID(int id);

};


