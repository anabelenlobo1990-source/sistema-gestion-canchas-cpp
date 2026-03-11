#include<iostream>
#include<cstring>
#include "Cliente.h"
#include "ArchivoCliente.h"


using namespace std;

ArchivoCliente::ArchivoCliente(std::string nombreArchivo){

    _nombreArchivo=nombreArchivo;

}


bool ArchivoCliente::Guardar(const Cliente& cliente){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"ab");
    if(pArchivo==nullptr){
        return false;
    }
    bool ok =fwrite(&cliente,sizeof(Cliente), 1, pArchivo)==1;
    fclose(pArchivo);
    return ok;
}
/*bool ArchivoCliente::Guardar(Cliente cliente, int posicion){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb+");
    if(pArchivo==nullptr){
        return false;
    }

    fseek(pArchivo,sizeof(Cliente)* posicion , SEEK_SET);
    bool ok=fwrite(&cliente,sizeof(Cliente),1,pArchivo);
    fclose(pArchivo);
    return ok;
}*/

int ArchivoCliente::Buscar(int IDCliente){
    FILE *pArchivo=fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return -1;
    }
    Cliente cliente;
    int i=0;
    while(fread(&cliente, sizeof(Cliente),1,pArchivo)){
        if(cliente.getIdCliente()== IDCliente){
            fclose(pArchivo);
            return i;
        }
        i++;
    }
    fclose(pArchivo);
    return -1;
}

    Cliente ArchivoCliente::Leer(int posicion){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return Cliente();
    }
    Cliente cliente;
    fseek(pArchivo,sizeof(Cliente)* posicion, SEEK_SET);
    fread(&cliente,sizeof(Cliente),1,pArchivo);
    fclose(pArchivo);
    return cliente;
}

int ArchivoCliente::CantidadRegistros(){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return 0;
    }
    fseek(pArchivo, 0, SEEK_END);
    int cantidadRegistros= ftell(pArchivo)/sizeof(Cliente);
    fclose(pArchivo);
    return cantidadRegistros;
}

void ArchivoCliente::LeerTodos(int cantidadRegistros, Cliente *vector){
    FILE *pArchivo =fopen(_nombreArchivo.c_str(),"rb");
    if(pArchivo==nullptr){
        return;
    }
    for(int i=0; i<cantidadRegistros; i++){
        fread(&vector[i], sizeof(Cliente),1,pArchivo);
    }
    fclose(pArchivo);
}

int ArchivoCliente::ModificarRegistro(Cliente registro, int posicion){
    FILE *pCliente;
    pCliente=fopen(_nombreArchivo.c_str(),"rb+");
    if(pCliente==nullptr){
        return -1;
    }

    fseek(pCliente, posicion*sizeof(Cliente),SEEK_SET);
    int escribio=fwrite(&registro,sizeof(Cliente),1, pCliente);
    fclose(pCliente);
    return escribio;
}

bool ArchivoCliente::Eliminar(int posicion){
    FILE *pArchivo = fopen(_nombreArchivo.c_str(), "rb+");
    if(pArchivo == nullptr){
        return false;
    }

    Cliente registro;

    // 1) Me posiciono en el registro a leer
    fseek(pArchivo, posicion * sizeof(Cliente), SEEK_SET);

    // 2) Leo el registro
    if(fread(&registro, sizeof(Cliente), 1, pArchivo) != 1){
        fclose(pArchivo);
        return false;    // No existe el registro
    }

    // 3) Marco como eliminado
    registro.setEliminado(true);

    // 4) Me vuelvo a posicionar para sobreescribir
    fseek(pArchivo, posicion * sizeof(Cliente), SEEK_SET);

    // 5) Escribo el registro actualizado
    bool ok = fwrite(&registro, sizeof(Cliente), 1, pArchivo);

    fclose(pArchivo);

    return ok;
}

bool ArchivoCliente::existeID(int idBuscado) {
    Cliente registro;
    int cant = CantidadRegistros();

    for (int i = 0; i < cant; i++) {
        registro = Leer(i);
        if (registro.getIdCliente() == idBuscado && !registro.getEliminado()) {
            return true;
        }
    }

    return false;
}
