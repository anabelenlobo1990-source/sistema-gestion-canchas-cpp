#pragma once
#include "Fecha.h"


class Cliente
{
    private:
        int _idCliente;
        char _dni[11];
        char _nombre[30];
        char _apellido[30];
        char _telefono[20];
        char _email[30];
        Fecha _fechaAlta;
        bool _eliminado;


    public:

        Cliente();
        // setters
        void setIdCliente(int idCliente);
        void setDni(const char* dni);
        void setNombre(const char* nombre);
        void setApellido(const char* apellido);
        void setTelefono(const char* telefono);
        void setEmail(const char* email);
        void setFechaAlta(Fecha fechaAlta);
        void setEliminado(bool eliminado);

        // getters
        int getIdCliente();
        const char* getDni();
        const char* getNombre();
        const char* getApellido();
        const char* getTelefono();
        const char* getEmail();
        Fecha getFechaAlta();
        bool getEliminado();

        //metodos

        bool Cargar();
        void Mostrar();
};
