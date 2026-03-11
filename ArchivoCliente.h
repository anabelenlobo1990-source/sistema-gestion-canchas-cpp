#pragma once
#include <string>
#include "Cliente.h"

class ArchivoCliente{

    private:
        std::string _nombreArchivo;


    public:
        ArchivoCliente(std::string nombreArchivo);

        bool Guardar(const Cliente& cliente);
        int Buscar(int IDCliente);
        Cliente Leer(int posicion);
        int CantidadRegistros();
        void LeerTodos(int CantidadRegistros, Cliente* vector);
       int ModificarRegistro(Cliente registro , int posicion);
       bool Eliminar(int posicion);
       bool existeID(int id);

};
