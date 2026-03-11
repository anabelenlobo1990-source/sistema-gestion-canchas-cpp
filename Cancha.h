#pragma once

class Cancha{

    private:

        int _idCancha;
        char _nombre[30];
        char _deporte[30];
        int _precioHora;
        char _estado[16]; //("DISPONIBLE", "OCUPADA")
        bool _eliminado;

    public:

        Cancha();

        // setters
        void setIdCancha(int idCancha);
        void setNombre(const char* nombre);
        void setDeporte(const char* deporte);
        void setPrecioHora(int precioHora);
        void setEstado(const char* estado);
        void setEliminado(bool elimindo);

        // getters

        int getIdCancha();
        const char* getNombre();
        const char* getDeporte();
        int getPrecioHora();
        const char* getEstado();
        bool getEliminado();

        //metodos

        bool Cargar();
        void Mostrar();
};
