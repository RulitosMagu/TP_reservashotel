#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>
#include "tp.h"

int main()
{
    char opcion;

    //leerArchivoReservas(NOMBARCH);

    //leerArchivoCancelados(NOMBARCH1);
    //crearLotePrueba("Reservas.bin");

    do
    {
        menu();

        printf("Selecciona la opcion que desee: ");
        opcion=validarOpcion('X','A','H');
        switch(opcion)
        {

        case 'A':
            consultarReservas(NOMBARCH);
            break;

        case 'B':
            cancelacionReservas(NOMBARCH,NOMBARCH1);
            break;

        case 'C':
            verificarCheckInFechaActual(NOMBARCH);
            break;

        case 'D':
            verificarCheckOutFechaActual(NOMBARCH);
            break;

        case 'E':
            reporteOcupacion(NOMBARCH);
            break;

        case 'F':
            registrarCheckInCheckOut(NOMBARCH);
            break;

        case 'G':
            obtenerHabitaciones(NOMBARCH);
            break;

        case 'H':
            ayuda();
            break;

        case 'X':
            break;


        }

        Sleep(2000);

    }
    while(opcion!='X');


    return 0;
}
