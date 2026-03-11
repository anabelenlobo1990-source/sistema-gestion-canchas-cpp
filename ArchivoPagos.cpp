#include<iostream>
#include<cstring>
#include "Pagos.h"
#include "ArchivoPagos.h"

using namespace std;

ArchivoPagos::ArchivoPagos(std::string nombreArchivo){

    _nombreArchivo=nombreArchivo;

}

bool ArchivoPagos::Guardar(const Pagos& pagos){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"ab");
    if(pArchivo==nullptr){
        return false;
    }
    bool ok =fwrite(&pagos,sizeof(Pagos), 1, pArchivo)==1;
    fclose(pArchivo);
    return ok;
}
/*bool ArchivoPagos::Guardar(Pagos pagos, int posicion){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb+");
    if(pArchivo==nullptr){
        return false;
    }

    fseek(pArchivo,sizeof(Pagos)* posicion , SEEK_SET);
    bool ok=fwrite(&pagos,sizeof(Pagos),1,pArchivo);
    fclose(pArchivo);
    return ok;
}*/

int ArchivoPagos::Buscar(int IDPagos){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return -1;
    }
    Pagos pagos;
    int i=0;
    while(fread(&pagos, sizeof(Pagos),1,pArchivo)){
        if(pagos.getIdPago()== IDPagos){
            fclose(pArchivo);
            return i;
        }
        i++;
    }
    fclose(pArchivo);
    return -1;
}

    Pagos ArchivoPagos::Leer(int posicion){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return Pagos();
    }
    Pagos pagos;
    fseek(pArchivo,sizeof(Pagos)* posicion, SEEK_SET);
    fread(&pagos,sizeof(pagos),1,pArchivo);
    fclose(pArchivo);
    return pagos;
}

int ArchivoPagos::CantidadRegistros(){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return 0;
    }
    fseek(pArchivo, 0, SEEK_END);
    int cantidadRegistros= ftell(pArchivo)/sizeof(Pagos);
    fclose(pArchivo);
    return cantidadRegistros;
}

void ArchivoPagos::LeerTodos(int cantidadRegistros, Pagos *vector){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return;
    }
    for(int i=0; i<cantidadRegistros; i++){
        fread(&vector[i], sizeof(Pagos),1,pArchivo);
    }
    fclose(pArchivo);
}

int ArchivoPagos::ModificarRegistro(Pagos registro, int posicion){
    FILE *pPagos;
    pPagos=fopen(_nombreArchivo.c_str(),"rb+");
    if(pPagos==nullptr){
        return -1;
    }

    fseek(pPagos, posicion*sizeof(Pagos),SEEK_SET);
    int escribio=fwrite(&registro,sizeof(Pagos),1, pPagos);
    fclose(pPagos);
    return escribio;
}

bool ArchivoPagos::Eliminar(int posicion){
    FILE *pArchivo = fopen(_nombreArchivo.c_str(), "rb+");
    if(pArchivo == nullptr){
        return false;
    }

    Pagos registro;

    // 1) Me posiciono en el registro a leer
    fseek(pArchivo, posicion * sizeof(Pagos), SEEK_SET);

    // 2) Leo el registro
    if(fread(&registro, sizeof(Pagos), 1, pArchivo) != 1){
        fclose(pArchivo);
        return false;    // No existe el registro
    }

    // 3) Marco como eliminado
    registro.setEliminado(true);

    // 4) Me vuelvo a posicionar para sobreescribir
    fseek(pArchivo, posicion * sizeof(Pagos), SEEK_SET);

    // 5) Escribo el registro actualizado
    bool ok = fwrite(&registro, sizeof(Pagos), 1, pArchivo);

    fclose(pArchivo);

    return ok;
}

bool ArchivoPagos::existeID(int idBuscado) {
    Pagos reg;
    int cant = CantidadRegistros();

    for (int i = 0; i < cant; i++) {
        reg = Leer(i);
        if (reg.getIdPago() == idBuscado && !reg.getEliminado()) {
            return true;
        }
    }
    return false;
}


