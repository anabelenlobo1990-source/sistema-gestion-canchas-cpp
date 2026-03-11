#pragma once
#include <string>
#include "Reserva.h"


class ArchivoReserva{

    private:
        std::string _nombreArchivo;


    public:
        ArchivoReserva(std::string nombreArchivo);

        bool Guardar(const Reserva& reserva);
        //bool Guardar(Reserva reserva,int posicion);
        int Buscar(int IDReserva);
        Reserva Leer(int posicion);
        int CantidadRegistros();
        void LeerTodos(int CantidadRegistros, Reserva* vector);
        //int AgregarRegistro(char* nuevoId =(char*)"NADA");
        //int AgregarRegistro(Reserva registro);
        // bool ListarRegistros();
        int ModificarRegistro(Reserva registro , int posicion);
        bool Eliminar(int posicion);
        bool existeID(int idBuscado);
        bool haySuperposicion(int idCancha,const Fecha& fecha,int horaInicio,int duracionMin);

};

