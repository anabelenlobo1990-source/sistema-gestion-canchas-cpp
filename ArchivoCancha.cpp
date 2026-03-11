#include<iostream>
#include<cstring>
#include "Cancha.h"
#include "ArchivoCancha.h"


using namespace std;

ArchivoCancha::ArchivoCancha(std::string nombreArchivo){

    _nombreArchivo=nombreArchivo;

}

bool ArchivoCancha::Guardar(const Cancha& cancha){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"ab");
    if(pArchivo==nullptr){
        return false;
    }
    bool ok =fwrite(&cancha,sizeof(Cancha), 1, pArchivo)==1;
    fclose(pArchivo);
    return ok;
}
/*bool ArchivoCancha::Guardar(Cancha cancha, int posicion){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb+");
    if(pArchivo==nullptr){
        return false;
    }

    fseek(pArchivo,sizeof(Cancha)* posicion , SEEK_SET);
    bool ok=fwrite(&cancha,sizeof(Cancha),1,pArchivo);
    fclose(pArchivo);
    return ok;
}*/

int ArchivoCancha::Buscar(int IDCancha){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return -1;
    }
    Cancha cancha;
    int i=0;
    while(fread(&cancha, sizeof(Cancha),1,pArchivo)){
        if(cancha.getIdCancha()== IDCancha){
            fclose(pArchivo);
            return i;
        }
        i++;
    }
    fclose(pArchivo);
    return -1;
}

    Cancha ArchivoCancha::Leer(int posicion){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return Cancha();
    }
    Cancha cancha;
    fseek(pArchivo,sizeof(Cancha)* posicion, SEEK_SET);
    fread(&cancha,sizeof(Cancha),1,pArchivo);
    fclose(pArchivo);
    return cancha;
}

int ArchivoCancha::CantidadRegistros(){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return 0;
    }
    fseek(pArchivo, 0, SEEK_END);
    int cantidadRegistros= ftell(pArchivo)/sizeof(Cancha);
    fclose(pArchivo);
    return cantidadRegistros;
}

void ArchivoCancha::LeerTodos(int cantidadRegistros, Cancha *vector){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return;
    }
    for(int i=0; i<cantidadRegistros; i++){
        fread(&vector[i], sizeof(Cancha),1,pArchivo);
    }
    fclose(pArchivo);
}

int ArchivoCancha::ModificarRegistro(Cancha registro, int posicion){
    FILE *pCancha;
    pCancha=fopen(_nombreArchivo.c_str(),"rb+");
    if(pCancha==nullptr){
        return -1;
    }

    fseek(pCancha, posicion*sizeof(Cancha),SEEK_SET);
    int escribio=fwrite(&registro,sizeof(Cancha),1, pCancha);
    fclose(pCancha);
    return escribio;
}

bool ArchivoCancha::Eliminar(int posicion){
    FILE *pArchivo = fopen(_nombreArchivo.c_str(), "rb+");
    if(pArchivo == nullptr){
        return false;
    }

    Cancha registro;

    // 1) Me posiciono en el registro a leer
    fseek(pArchivo, posicion * sizeof(Cancha), SEEK_SET);

    // 2) Leo el registro
    if(fread(&registro, sizeof(Cancha), 1, pArchivo) != 1){
        fclose(pArchivo);
        return false;    // No existe el registro
    }

    // 3) Marco como eliminado
    registro.setEliminado(true);

    // 4) Me vuelvo a posicionar para sobreescribir
    fseek(pArchivo, posicion * sizeof(Cancha), SEEK_SET);

    // 5) Escribo el registro actualizado
    bool ok = fwrite(&registro, sizeof(Cancha), 1, pArchivo);

    fclose(pArchivo);

    return ok;
}

bool ArchivoCancha::existeID(int idBuscado) {
    Cancha registro;
    int cant = CantidadRegistros();

    for (int i = 0; i < cant; i++) {
        registro = Leer(i);
        if (registro.getIdCancha() == idBuscado && !registro.getEliminado()) {
            return true;
        }
    }

    return false;
}
