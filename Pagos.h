#pragma once
#include "Fecha.h"


class Pagos
{
    private:
        int _idPago;
        int _idReserva;
        Fecha _fechaPago;
        char _formasDePago[16];
        int _importe;
        bool _eliminado;


    public:

        Pagos();
        // setters
        void setIdPago(int idPago);
        void setIdReserva(int idReserva);
        void setFechaPago(Fecha fechaPago);
        void setFormasDePago(const char* formasDePago);
        void setImporte(int importe);
        void setEliminado(bool eliminado);

        // getters
        int getIdPago();
        int getIdReserva();
        Fecha getFechaPago();
        const char* getFormasDePago();
        int getImporte();
        bool getEliminado();

        //metodos

        bool Cargar();
        void Mostrar();


};



