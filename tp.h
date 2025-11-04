#ifndef TP_H_INCLUDED
#define TP_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>

#define NOMBARCH "Reservas.bin"
#define NOMBARCH1 "Canceladas.bin"

#define MAX_HABITACIONES 5


typedef struct
{
    char nombreYApellido[31];
    unsigned dni;
    unsigned telefono;

} tPersona;

typedef struct
{
    unsigned codigo;
    char tipo[31];
    int capacidad;
    int cantidad;

} tHabitaciones;

typedef struct
{
    unsigned long nroReserva;
    unsigned long long fechaLlegada;
    unsigned long long fechaSalida;
    tPersona responsable;
    unsigned cantidadPersonas;
    tHabitaciones habitaciones[MAX_HABITACIONES];
    char estado[16];

} tReservas;

typedef struct
{
    unsigned long nroReserva;
    unsigned long long fechaCancelacion;

}tCancelados;

int crearLotePrueba(char *);
void menu();
void ayuda(void); //H
char validarOpcion(char,char,char);
void mostrarReserva(const tReservas *);
void mostrarFecha(unsigned long long);
void imprimirFecha(unsigned long long segundos);
time_t obtenerFechaActual();
time_t obtenerFechaManiana();
time_t obtenerFechaParam(unsigned long long f);
void formatearFecha(unsigned long long, FILE *);
int diferenciaDias(unsigned long long, unsigned long long);
int leerArchivoReservas(char *);
int leerArchivoCancelados(char *);
int consultarReservas(const char *); //A
int cancelacionReservas(const char *, const char *); //B
int verificarCheckInFechaActual(const char *);//C
int verificarCheckOutFechaActual(const char *);//D
int reporteOcupacion(const char *);//E
time_t validarFechas();
int registrarCheckInCheckOut(const char *);//F
int obtenerHabitaciones(const char *);//G



#endif // TP_H_INCLUDED
