#pragma once
#include <string>
#include "Fecha.h"

bool validarEntero();
int leerEntero();

bool validarCadenaVacia(const char* cad);
bool validarEmail(const char* email);

bool validarFecha(int dia, int mes, int anio);
bool esBisiesto(int anio);
bool validarDni(const char* dni);
bool reservaDisponible(int idCancha, const Fecha& fecha, int horaInicio, int duracionMin);
bool validarSinNumeros(const char *cad);
bool esMayorOIgual(const Fecha &f1, const Fecha &f2);
bool fechasIguales(const Fecha& f1, const Fecha& f2);





