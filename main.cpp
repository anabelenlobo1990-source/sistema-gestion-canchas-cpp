#include <iostream>
#include "Cliente.h"
#include "ArchivoCliente.h"
#include "Cancha.h"
#include "ArchivoCancha.h"
#include "Reserva.h"
#include "ArchivoReserva.h"
#include "Pagos.h"
#include "ArchivoPagos.h"
#include "Reportes.h"
#include "MenuPrincipal.h"
#include "MenuClientes.h"


using namespace std;

int main()
{
//-------------------------------------------------C L I E N T E S --------------------------------------------------------------------------------------------
    ArchivoCliente archivo("clientes.dat");
    Cliente cli;

    //--------- METODOS CARGAR Y MOSTRAR----------------

   /* cout << "=== CARGAR NUEVO CLIENTE ===" << endl;

    cli.Cargar();

    cli.Mostrar();

   // -------------GUARDAR--------------------------------

    archivo.Guardar(cli);*/

    //-------------LEER TODOS-----------------------------

  /* cout<<  "=== LISTA DE CLIENTES ===" << endl;

   int cantidad = archivo.CantidadRegistros();
    if (cantidad == 0) {
        cout << "No hay clientes en el archivo." << endl;
        return 0;
    }

    // 2) Crear un arreglo para almacenar los clientes
    Cliente* clientes = new Cliente[cantidad];

    // 3) Leer todos los clientes del archivo
    archivo.LeerTodos(cantidad, clientes);

    // 4) Mostrar los clientes
    for (int i = 0; i < cantidad; i++) {
        clientes[i].Mostrar();
    }

    // 5) Liberar memoria
    delete[] clientes;*/



    // ----------------------BUSCAR POR ID---------------------------------

   /* int Id;
    cout << "Ingrese un ID" << endl << endl;
    cin>> Id;

    int posicion= archivo.Buscar(Id);

    if(posicion >= 0){
        cout << "Cliente encontrado en la posicion " << posicion << endl;
    }
    else{
        cout << "No se encontro el cliente con ese ID." << endl;
    }*/


    //--------------------- CANTIDAD REGISTROS------------------------

  /* int cantRegistros= archivo.CantidadRegistros();

   cout <<" La cantidad de registros del archivo es:" << cantRegistros << endl; */


   //------------------------- MODIFICAR REGISTROS-------------------

   /*int Id;

   cout << "Ingrese el ID que quiere modificar" << endl << endl;
   cin>> Id;

  int posicion= archivo.Buscar(Id);

    if(posicion < 0){

        cout << "No existe un cliente con ese ID." << endl;
        return 0;
    }

  cli= archivo.Leer(posicion);

  cout << "Cliente encontrado" <<endl << endl;

  cli.Mostrar();

  int nuevoID;

  cout << " Ingrese un nuevo ID" << endl << endl;
  cin >> nuevoID;
  cin.ignore();


  cli.setIdCliente(nuevoID);


  int modificado = archivo.ModificarRegistro(cli,posicion);

  if(modificado){
        cout << "Registro modificado con exito!";
    }
    else {
        cout << "No se pudo modificar el registro";
    }

    cli.Mostrar(); */




 //------------------------- ELIMINAR -------------------


   /* int id;
    cout << "Ingrese el ID que quiere eliminar: ";
    cin >> id;

    // 1) Buscar en el archivo
    int posicion = archivo.Buscar(id);

    if(posicion < 0){
        cout << "No existe un cliente con ese ID." << endl;
    }
    else{
        // 2) Eliminarlo
        bool eliminado = archivo.Eliminar(posicion);

        if(eliminado){
            cout << "Cliente marcado como ELIMINADO exitosamente." << endl;
        }
        else{
            cout << "No se pudo eliminar el cliente." << endl;
        }
    }

    cli.Mostrar();*/



//--------------------------------------------------------------C A N C H A S --------------------------------------------------------------------------------


  ArchivoCancha archivoCan("canchas.dat");
    Cancha can;

    //--------- METODOS CARGAR Y MOSTRAR----------------

   /* cout << "=== CARGAR NUEVO CANCHA ===" << endl;

    can.Cargar();

    can.Mostrar();

   // -------------GUARDAR--------------------------------

    archivoCan.Guardar(can);*/

    //-------------LEER TODOS-----------------------------

  /* cout<<  "=== LISTA DE CANCHAS ===" << endl;

   int cantidadReg = archivo.CantidadRegistros();
    if (cantidadReg == 0) {
        cout << "No hay canchas en el archivo." << endl;
        return 0;
    }

    // 2) Crear un arreglo para almacenar las canchas
    Cancha* cancha = new Cancha[cantidadReg];

    // 3) Leer todos las canchas del archivo
    archivoCan.LeerTodos(cantidadReg, cancha);

    // 4) Mostrar las canchas
    for (int i = 0; i < cantidadReg; i++) {
        cancha[i].Mostrar();
    }

    // 5) Liberar memoria
    delete[] cancha;*/



    // ----------------------BUSCAR POR ID---------------------------------

   /* int Id;
    cout << "Ingrese un ID" << endl << endl;
    cin>> Id;

    int posicion= archivo.Buscar(Id);

    if(posicion >= 0){
        cout << "Cancha encontrada en la posicion " << posicion << endl;
    }
    else{
        cout << "No se encontro la cancha con ese ID." << endl;
    }*/


    //--------------------- CANTIDAD REGISTROS------------------------

  /* int cantRegistros= archivo.CantidadRegistros();

   cout <<" La cantidad de registros del archivo es:" << cantRegistros << endl; */


   //------------------------- MODIFICAR REGISTROS-------------------

   /*int Id;

   cout << "Ingrese el ID que quiere modificar" << endl << endl;
   cin>> Id;

  int posicion= archivo.Buscar(Id);

    if(posicion < 0){

        cout << "No existe una cancha con ese ID." << endl;
        return 0;
    }

  can= archivo.Leer(posicion);

  cout << "Cancha encontrado" <<endl << endl;

  can.Mostrar();

  int nuevoID;

  cout << " Ingrese un nuevo ID" << endl << endl;
  cin >> nuevoID;
  cin.ignore();


  can.setIdCancha(nuevoID);


  int modificado = archivo.ModificarRegistro(can,posicion);

  if(modificado){
        cout << "Registro modificado con exito!";
    }
    else {
        cout << "No se pudo modificar el registro";
    }

    can.Mostrar(); */




 //------------------------- ELIMINAR -------------------


  /*  int id;
    cout << "Ingrese el ID que quiere eliminar: ";
    cin >> id;

    // 1) Buscar en el archivo
    int posicion = archivo.Buscar(id);

    if(posicion < 0){
        cout << "No existe una cancha con ese ID." << endl;
    }
    else{
        // 2) Eliminarlo
        bool eliminado = archivo.Eliminar(posicion);

        if(eliminado){
            cout << "Cancha marcado como ELIMINADO exitosamente." << endl;
        }
        else{
            cout << "No se pudo eliminar la cancha." << endl;
        }
    }

    can.Mostrar(); */


//----------------------------------------------------- R E S E R V A -----------------------------------------------------------------------------------------

 ArchivoReserva archivoRes("reservas.dat");
    Reserva res;

    //--------- METODOS CARGAR Y MOSTRAR----------------

   /* cout << "=== CARGAR NUEVA RESERVA ===" << endl;

    res.Cargar();

    res.Mostrar();

   // -------------GUARDAR--------------------------------

    archivoRes.Guardar(res);*/

    //-------------LEER TODOS-----------------------------

   /*cout<<  "=== LISTA DE RESERVAS ===" << endl;

   int canti = archivoRes.CantidadRegistros();
    if (canti == 0) {
        cout << "No hay Reservas en el archivo." << endl;
        return 0;
    }

    // 2) Crear un arreglo para almacenar las reservas
    Reserva* reserva = new Reserva[canti];

    // 3) Leer todos las reservas del archivo
    archivoRes.LeerTodos(canti, reserva);

    // 4) Mostrar las reservas
    for (int i = 0; i < canti; i++) {
        reserva[i].Mostrar();
    }

    // 5) Liberar memoria
    delete[] reserva; */



    // ----------------------BUSCAR POR ID---------------------------------

    /*int Id;
    cout << "Ingrese un ID" << endl << endl;
    cin>> Id;

    int posicion= archivo.Buscar(Id);

    if(posicion >= 0){
        cout << "Reserva encontrada en la posicion " << posicion << endl;
    }
    else{
        cout << "No se encontro una reserva con ese ID." << endl;
    }


    //--------------------- CANTIDAD REGISTROS------------------------

   int cantRegistros= archivo.CantidadRegistros();

   cout <<" La cantidad de registros del archivo es:" << cantRegistros << endl;


   //------------------------- MODIFICAR REGISTROS-------------------

   int ID;

   cout << "Ingrese el ID que quiere modificar" << endl << endl;
   cin>> Id;

  int Posicion= archivo.Buscar(ID);

    if(posicion < 0){

        cout << "No existe una reserva con ese ID." << endl;
        return 0;
    }

  res= archivoRes.Leer(Posicion);

  cout << "Reserva encontrada" <<endl << endl;

  res.Mostrar();

  int nuevoID;

  cout << " Ingrese un nuevo ID" << endl << endl;
  cin >> nuevoID;
  cin.ignore();


  res.setIdReserva(nuevoID);


  int modificado = archivoRes.ModificarRegistro(res,posicion);

  if(modificado){
        cout << "Registro modificado con exito!";
    }
    else {
        cout << "No se pudo modificar el registro";
    }

    res.Mostrar();




 //------------------------- ELIMINAR -------------------


    int id;
    cout << "Ingrese el ID que quiere eliminar: ";
    cin >> id;

    // 1) Buscar en el archivo
    int Pos = archivoRes.Buscar(id);

    if(Pos < 0){
        cout << "No existe una reserva con ese ID." << endl;
    }
    else{
        // 2) Eliminarlo
        bool eliminado = archivo.Eliminar(Pos);

        if(eliminado){
            cout << "Reserva marcada como ELIMINADO exitosamente." << endl;
        }
        else{
            cout << "No se pudo eliminar la reserva." << endl;
        }
    }

    res.Mostrar();*/


//-------------------------------------------------------- P A G O S --------------------------------------------------------------------------------------

 ArchivoPagos archivoPag("pagos.dat");
    Pagos pag;

    //--------- METODOS CARGAR Y MOSTRAR----------------

   /* void reporteClienteMasFrecuente()

    pag.Cargar();

    pag.Mostrar();

   // -------------GUARDAR--------------------------------

    archivoPag.Guardar(pag);*/

    //-------------LEER TODOS-----------------------------

  /* cout<<  "=== LISTA DE PAGOS ===" << endl;

   int Canti = archivoPag.CantidadRegistros();
    if (Canti == 0) {
        cout << "No hay Pagos en el archivo." << endl;
        return 0;
    }

    // 2) Crear un arreglo para almacenar los pagos
    Pagos* pagos = new Pagos[Canti];

    // 3) Leer todos los pagos del archivo
    archivoPag.LeerTodos(Canti, pagos);

    // 4) Mostrar los pagos
    for (int i = 0; i < Canti; i++) {
        pagos[i].Mostrar();
    }

    // 5) Liberar memoria
    delete[] pagos; */



    // ----------------------BUSCAR POR ID---------------------------------

    /*int Id;
    cout << "Ingrese un ID" << endl << endl;
    cin>> Id;

    int posi= archivo.Buscar(Id);

    if(posi >= 0){
        cout << "Pago encontrada en la posicion " << posi << endl;
    }
    else{
        cout << "No se encontro un pago con ese ID." << endl;
    }


    //--------------------- CANTIDAD REGISTROS------------------------

   int cantRegistros= archivo.CantidadRegistros();

   cout <<" La cantidad de registros del archivo es:" << cantRegistros << endl;


   //------------------------- MODIFICAR REGISTROS-------------------

   int ID;

   cout << "Ingrese el ID que quiere modificar" << endl << endl;
   cin>> Id;

  int Pos= archivo.Buscar(ID);

    if(Pos < 0){

        cout << "No existe un pago con ese ID." << endl;
        return 0;
    }

  pag= archivoPag.Leer(Pos);

  cout << "Pago encontrado" <<endl << endl;

  pag.Mostrar();

  int nuevoID;

  cout << " Ingrese un nuevo ID" << endl << endl;
  cin >> nuevoID;
  cin.ignore();


  pag.setIdPago(nuevoID);


  int modificado = archivoPag.ModificarRegistro(pag,Pos);

  if(modificado){
        cout << "Registro modificado con exito!";
    }
    else {
        cout << "No se pudo modificar el registro";
    }

    pag.Mostrar();




 //------------------------- ELIMINAR -------------------


    int id;
    cout << "Ingrese el ID que quiere eliminar: ";
    cin >> id;

    // 1) Buscar en el archivo
    int Posic = archivoPag.Buscar(id);

    if(Posic < 0){
        cout << "No existe un pago con ese ID." << endl;
    }
    else{
        // 2) Eliminarlo
        bool eliminado = archivo.Eliminar(Posic);

        if(eliminado){
            cout << "Pago marcado como ELIMINADO exitosamente." << endl;
        }
        else{
            cout << "No se pudo eliminar el pago." << endl;
        }
    }

    pag.Mostrar();*/

//---------------------------------------------------------- R E P O R T E S -----------------------------------------------------------------------------

/*cout<<  "===  REPORTES  ===" << endl;


 reporteClienteMasFrecuente();
 tiempoPromedioDeUnAlquiler();
 reservasDiaActual();
 formaPagoMasUtilizada();*/


//------------------------------------------------------------------ M E N U S ------------------------------------------------------------

menuPrincipal();



    return 0;
}
