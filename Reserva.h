#pragma once
#include "Fecha.h"

class Reserva
{
    private:
        int _idReserva;
        int _idCliente;
        int _idCancha;
        Fecha _fechaReserva;
        int _horaInicio;
        int _duracionMin;
        float _monto;
        char _estado[16];  // VER ESTO
        bool _eliminado;


    public:

        Reserva();
        // setters
        void setIdReserva(int idReserva);
        void setIdCliente(int idCliente);
        void setIdCancha(int idCancha);
        void setFechaReserva(Fecha fechaReserva);
        void setHoraInicio(int horaInicio);
        void setDuracionMin(int duracionMin);
        void setMonto(int monto);
        void setEstado(const char* estado);
        void setEliminado(bool eliminado);

        // getters
        int getIdReserva();
        int getIdCliente();
        int getIdCancha();
        Fecha getFechaReserva();
        int getHoraInicio();
        int getDuracionMin();
        int getMonto();
        const char* getEstado();
        bool getEliminado();

        //metodos

        bool Cargar();
        void Mostrar();
        void Cancelar();


};



