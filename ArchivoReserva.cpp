#include<iostream>
#include<cstring>
#include "Reserva.h"
#include "ArchivoReserva.h"
#include "validaciones.h"

using namespace std;

ArchivoReserva::ArchivoReserva(std::string nombreArchivo){

    _nombreArchivo=nombreArchivo;

}

bool ArchivoReserva::Guardar(const Reserva& reserva){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"ab");
    if(pArchivo==nullptr){
        return false;
    }
    bool ok =fwrite(&reserva,sizeof(Reserva), 1, pArchivo)==1;
    fclose(pArchivo);
    return ok;
}
/*bool ArchivoReserva::Guardar(Reserva reserva, int posicion){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb+");
    if(pArchivo==nullptr){
        return false;
    }

    fseek(pArchivo,sizeof(Reserva)* posicion , SEEK_SET);
    bool ok=fwrite(&reserva,sizeof(Reserva),1,pArchivo);
    fclose(pArchivo);
    return ok;
}*/

int ArchivoReserva::Buscar(int IDReserva){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return -1;
    }
    Reserva reserva;
    int i=0;
    while(fread(&reserva, sizeof(Reserva),1,pArchivo)){
        if(reserva.getIdReserva()== IDReserva){
            fclose(pArchivo);
            return i;
        }
        i++;
    }
    fclose(pArchivo);
    return -1;
}

    Reserva ArchivoReserva::Leer(int posicion){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return Reserva();
    }
    Reserva reserva;
    fseek(pArchivo,sizeof(Reserva)* posicion, SEEK_SET);
    fread(&reserva,sizeof(Reserva),1,pArchivo);
    fclose(pArchivo);
    return reserva;
}

int ArchivoReserva::CantidadRegistros(){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return 0;
    }
    fseek(pArchivo, 0, SEEK_END);
    int cantidadRegistros= ftell(pArchivo)/sizeof(Reserva);
    fclose(pArchivo);
    return cantidadRegistros;
}

void ArchivoReserva::LeerTodos(int cantidadRegistros, Reserva *vector){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return;
    }
    for(int i=0; i<cantidadRegistros; i++){
        fread(&vector[i], sizeof(Reserva),1,pArchivo);
    }
    fclose(pArchivo);
}

int ArchivoReserva::ModificarRegistro(Reserva registro, int posicion){
    FILE *pReserva;
    pReserva=fopen(_nombreArchivo.c_str(),"rb+");
    if(pReserva==nullptr){
        return -1;
    }

    fseek(pReserva, posicion*sizeof(Reserva),SEEK_SET);
    int escribio=fwrite(&registro,sizeof(Reserva),1, pReserva);
    fclose(pReserva);
    return escribio;
}

bool ArchivoReserva::Eliminar(int posicion){
    FILE *pArchivo = fopen(_nombreArchivo.c_str(), "rb+");
    if(pArchivo == nullptr){
        return false;
    }

    Reserva registro;

    // 1) Me posiciono en el registro a leer
    fseek(pArchivo, posicion * sizeof(Reserva), SEEK_SET);

    // 2) Leo el registro
    if(fread(&registro, sizeof(Reserva), 1, pArchivo) != 1){
        fclose(pArchivo);
        return false;    // No existe el registro
    }

    // 3) Marco como eliminado
    registro.setEliminado(true);

    // 4) Me vuelvo a posicionar para sobreescribir
    fseek(pArchivo, posicion * sizeof(Reserva), SEEK_SET);

    // 5) Escribo el registro actualizado
    bool ok = fwrite(&registro, sizeof(Reserva), 1, pArchivo);

    fclose(pArchivo);

    return ok;
}

bool ArchivoReserva::existeID(int idBuscado) {
    Reserva registro;
    int cant = CantidadRegistros();

    for (int i = 0; i < cant; i++) {
        registro = Leer(i);
        if (registro.getIdReserva() == idBuscado && !registro.getEliminado()) {
            return true;
        }
    }

    return false;
}


bool ArchivoReserva::haySuperposicion(int idCancha,const Fecha& fecha,int horaInicio,int duracionMin) {
    int cant = CantidadRegistros();
    Reserva r;

    int inicioNueva = horaInicio * 60;
    int finNueva = inicioNueva + duracionMin;

    for (int i = 0; i < cant; i++) {
        r = Leer(i);

        if (!r.getEliminado()) {

            if (r.getIdCancha() == idCancha) {

                if (fechasIguales(r.getFechaReserva(), fecha)) {

                    int inicioExistente = r.getHoraInicio() * 60;
                    int finExistente = inicioExistente + r.getDuracionMin();


                    if (inicioNueva < finExistente && finNueva > inicioExistente) {
                        return true;
                    }
                }
            }
        }
    }

    return false;
}
