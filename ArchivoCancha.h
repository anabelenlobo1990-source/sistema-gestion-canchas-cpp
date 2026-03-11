#pragma once
#include <string>
#include "Cancha.h"

class ArchivoCancha{

    private:
        std::string _nombreArchivo;


    public:
        ArchivoCancha(std::string nombreArchivo);

        bool Guardar(const Cancha& cancha);
        //bool Guardar(Cancha cancha,int posicion);
        int Buscar(int IDCancha);
        Cancha Leer(int posicion);
        int CantidadRegistros();
        void LeerTodos(int CantidadRegistros, Cancha* vector);
        //int AgregarRegistro(char* nuevoId =(char*)"NADA");
        //int AgregarRegistro(Cancha registro);
       // bool ListarRegistros();
       int ModificarRegistro(Cancha registro , int posicion);
       bool Eliminar(int posicion);
       bool existeID(int idBuscado);

};


