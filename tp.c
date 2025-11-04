#include "tp.h"

int crearLotePrueba(char *nombreArch)
{

    tReservas ress[15] =
    {
        {1001, 1761687600, 1761860400  , {"Juan Perez", 40123456, 1156789012}, 2, {{1, "Doble", 2, 1},{16, "Doble", 2, 1}}, "Activa"},
        {1002, 1761255600, 1761687600, {"Maria Gomez", 39876543, 1167890123}, 3, {{2, "Triple", 3, 1}}, "En Curso"},
        {1003, 1739302800, 1739756400, {"Carlos Diaz", 37222333, 1145678901}, 2, {{3, "Doble", 2, 1}}, "En Curso"},
        {1004, 1741383600, 1741815600, {"Lucia Ramos", 38999888, 1122233344}, 1, {{4, "Individual", 1, 1}}, "Finalizada"},
        {1005, 1743370800, 1743802800, {"Pedro Lopez", 35555111, 1177700000}, 4, {{5, "Suite", 4, 1}}, "Cancelada"},
        {1006, 1745480400, 1761514800, {"Sofia Torres", 40222111, 1188899999}, 2, {{6, "Doble", 2, 1}}, "En Curso"},
        {1007, 1747136400, 1747572000, {"Diego Alvarez", 41333444, 1144455566}, 3, {{7, "Triple", 3, 1}}, "Activa"},
        {1008, 1749022800, 1749498000, {"Elena Suarez", 42222111, 1177733333}, 1, {{8, "Individual", 1, 1}}, "En curso"},
        {1009, 1750826400, 1751331600, {"Oscar Medina", 39999777, 1133322211}, 2, {{9, "Doble", 2, 1}}, "Finalizada"},
        {1010, 1752625200, 1753126800, {"Laura Herrera", 36666444, 1199911122}, 4, {{10, "Suite", 4, 1}}, "En curso"},
        {1011, 1754407200, 1754931600, {"Pablo Sanchez", 41222333, 1155566677}, 1, {{11, "Individual", 1, 1}}, "Activa"},
        {1012, 1756165200, 1756693200, {"Valentina Ruiz", 40000999, 1188800011}, 2, {{12, "Doble", 2, 1}}, "Activa"},
        {1013, 1758145200, 1758560400, {"Matias Castro", 37777111, 1133377788}, 3, {{13, "Triple", 3, 1}}, "En curso"},
        {1014, 1760209200, 1760718000, {"Camila Diaz", 38888555, 1177711100}, 2, {{14, "Doble", 2, 1}}, "Finalizada"},
        {1015, 1762095600, 1762600800, {"Nicolas Vega", 39999888, 1155500000}, 2, {{15, "Doble", 2, 1}}, "Activa"}
    };

    FILE *pf = fopen(nombreArch, "wb");
    if(!pf)
        return 0;
    tReservas *press = ress;
    for(int i=0;i<15;i++)
        fwrite((press+i),sizeof(tReservas),1,pf);

    fclose(pf);

    return 1;

}

void menu()
{
    printf("===== MENU PRINCIPAL =====\n");
    printf("[A] - Consultar Reserva existente\n");
    printf("[B] - Cancelar Reserva\n");
    printf("[C] - Verificar Check-in's de la fecha de hoy\n");
    printf("[D] - Verificar Check-out's de la fecha de hoy\n");
    printf("[E] - Reporte de ocupacion\n");
    printf("[F] - Registrar Check-in/Check-out\n");
    printf("[G] - Habitaciones que se liberaran al dia siguiente\n");
    printf("[H] - Ayuda\n");
    printf("[X] - Salir\n");
    printf("==========================\n");


}

void ayuda(void)
{
    FILE *pf = fopen("ayuda.txt", "rt");
    char linea[256];

    //Si el archivo NO existe, lo creamos con contenido
    if(!pf)
    {
        pf=fopen("ayuda.txt", "wt");
        if(!pf)
        {
            printf("Error al crear el archivo de ayuda\n");
            return;
        }

        fprintf(pf, "=== AYUDA DEL SISTEMA ===\n\n"
                "A: Permite consultar si existe una reserva y ver todos sus detalles.\n"
                "B: Cancela una reserva existente cambiando su estado a 'Cancelada' "
                "y registrando la fecha en el archivo canceladas.bin.\n"
                "C: Genera el archivo checkins.txt con las reservas activas que "
                "tienen fecha de llegada igual a la actual.\n"
                "D: Genera el archivo checkouts.txt con las reservas que tienen "
                "fecha de salida igual a la actual.\n"
                "E: Muestra un reporte de ocupacion de habitaciones entre dos fechas "
                "ingresadas por el usuario, agrupadas por tipo.\n"
                "F: Permite registrar manualmente un check-in o un check-out.\n"
                "G: Lista las habitaciones que se liberaran al dia siguiente.\n"
                "H: Muestra este menu de ayuda con la descripcion de cada opcion.\n"
                "X: Sale del sistema.\n" );

        fclose(pf);

        //volvemos a abrirlo para mostrarlo
        pf=fopen("ayuda.txt", "rt");
        if(!pf)
        {
            printf("Error al reabrir el archivo de ayuda\n");
            return;
        }
    }

    printf("\n\n");
    while(fgets(linea, sizeof(linea), pf))
        printf("%s", linea);

    printf("\n\n");

    fclose(pf);
    Sleep(2000);

}

char validarOpcion(char lim1, char lim2, char lim3)
{
    char dato;

    do
    {
        scanf(" %c", &dato);  // el espacio antes de %c descarta saltos de línea
        dato = toupper(dato);

        if (dato != lim1 && (dato < lim2 || dato > lim3))
            printf("Dato fuera de rango - Reingrese: ");

    }
    while (dato != lim1 && (dato < lim2 || dato > lim3));

    return dato;
}

void imprimirFecha(unsigned long long segundos) {
    time_t t = (time_t)segundos;
    struct tm *tm_info = localtime(&t);

    char buffer[20];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y", tm_info);

    printf("%s", buffer);
}

void mostrarReserva(const tReservas *Sreservas)
{
    printf("\n=====================================\n");
    printf("Nro de Reserva: %lu\n", Sreservas->nroReserva);
    printf("Fecha de llegada: ");
    imprimirFecha(Sreservas->fechaLlegada);
    printf("\nFecha de salida: ");
    imprimirFecha(Sreservas->fechaSalida);
    printf("\nEstado: %s\n", Sreservas->estado);

    printf("\n-- Responsable --\n");
    printf("Nombre y Apellido: %s\n", Sreservas->responsable.nombreYApellido);
    printf("DNI: %u\n", Sreservas->responsable.dni);
    printf("Teléfono: %u\n", Sreservas->responsable.telefono);

    printf("\nCantidad de personas: %u\n", Sreservas->cantidadPersonas);

    printf("\n-- Habitaciones --\n");

    for (int i = 0; i < MAX_HABITACIONES; i++)
    {
        if (Sreservas->habitaciones[i].codigo == 0)
            break;

        printf("  Codigo: %u\n", Sreservas->habitaciones[i].codigo);
        printf("  Tipo: %s\n", Sreservas->habitaciones[i].tipo);
        printf("  Capacidad: %d\n", Sreservas->habitaciones[i].capacidad);
        printf("  Cantidad: %d\n\n", Sreservas->habitaciones[i].cantidad);
    }
    printf("=====================================\n\n");


}



time_t obtenerFechaActual()
{
    time_t t = time(NULL);
    struct tm *infoH = localtime(&t);
    infoH->tm_hour= 0;
    infoH->tm_min=0;
    infoH->tm_sec=0;

    time_t hoy= mktime(infoH);


    return hoy;
}

time_t obtenerFechaManiana()
{
    time_t t = time(NULL);
    struct tm *infoM = localtime(&t);
    infoM->tm_hour=0;
    infoM->tm_min =0;
    infoM->tm_sec =0;
    infoM->tm_mday +=1;
    time_t maniana= mktime(infoM);

    return maniana;

}

time_t obtenerFechaParam(unsigned long long f){
    time_t tmpres = (time_t)f;
    struct tm *infof = localtime(&tmpres);
    infof->tm_hour=0;
    infof->tm_sec=0;
    infof->tm_min=0;
    time_t fecha = mktime(infof);

    return fecha;

}

void formatearFecha(unsigned long long fecha, FILE *txt)
{
    time_t f= (time_t)fecha;
    struct tm *info = localtime(&f);

    fprintf(txt, "%02d/%02d/%04d \n", info->tm_mday, info->tm_mon +1, info->tm_year + 1900);

}

int diferenciaDias(unsigned long long fechaInicio, unsigned long long fechaFin)
{
    time_t t1= (time_t)fechaInicio;
    time_t t2= (time_t)fechaFin;

    double diff = difftime(t2,t1);
    int dias = (int)(diff/(60*60*24));

    return dias;
}

int leerArchivoReservas(char *nombreArch)
{
    FILE *pf = fopen(nombreArch, "rb");
    tReservas Sreservas;

    if (!pf)
    {
        printf("No se pudo abrir %s\n", nombreArch);
        return 0;
    }


    while (fread(&Sreservas,sizeof(tReservas),1,pf) == 1)
    {
        mostrarReserva(&Sreservas);
        break;

    }

    fclose(pf);
    return 1;
}

int leerArchivoCancelados(char *nombreArch)
{
    FILE *pf = fopen(nombreArch,"rb");
    tCancelados Scancelados;

    if (!pf)
    {
        printf("No se pudo abrir %s\n", nombreArch);
        return 0;
    }

    fread(&Scancelados,sizeof(tCancelados),1,pf);


    while (!feof(pf))
    {
        printf("Codigo: %lu  ",Scancelados.nroReserva);
        printf("Fecha de cancelacion: ");
        imprimirFecha(Scancelados.fechaCancelacion);
        printf("\n");

        fread(&Scancelados,sizeof(tCancelados),1,pf);

    }

    fclose(pf);
    return 1;
}

int consultarReservas(const char *nombreArch)
{
    tReservas Sreserva;
    int encontrado=0;
    unsigned long cod;

    FILE *pf=fopen(nombreArch,"rb");
    if(!pf)
    {
        printf("No se pudo abrir el archivo %s\n", nombreArch);
        return 0;
    }


    printf("Indique el codigo de reserva que desea consultar: ");
    scanf("%lu",&cod);



    //Lee mientras haya registros
    while(fread(&Sreserva, sizeof(tReservas), 1, pf) == 1)
    {
        if(Sreserva.nroReserva == cod)
        {
            mostrarReserva(&Sreserva);
            encontrado=1;
            break;
        }
    }

    if(encontrado!=1)
        printf("Codigo de reserva no encontrado.\n");


    fclose(pf);


    return 1;

}

int cancelacionReservas(const char *nombreArch, const char *nombreArch1)
{

    tReservas Sreserva;
    tCancelados Scancelados;
    int cancelado=0;
    unsigned long cod;

    FILE *pf=fopen(nombreArch,"r+b");
    FILE *arch=fopen(nombreArch1,"ab"); //"ab" agrega al final sin borrar lo anterior

    if(!pf)
    {
        printf("No se pudo abrir el archivo %s\n", nombreArch);
        return 0;
    }

    if(!arch)
    {
        fclose(pf);
        printf("No se pudo abrir el archivo %s\n", nombreArch1);
        return 0;
    }


    printf("Indique el codigo de reserva que desea cancelar: ");
    scanf("%lu", &cod);



    while(fread(&Sreserva, sizeof(tReservas), 1, pf) == 1)
    {
        if(Sreserva.nroReserva == cod)
        {
            strcpy(Sreserva.estado, "Cancelada");

            Scancelados.nroReserva=cod;
            Scancelados.fechaCancelacion=obtenerFechaActual();

            //Retrocedemos el puntero para sobrescribir el registro actualizado
            fseek(pf, (long)sizeof(tReservas)*(-1), SEEK_CUR);
            //Actualizamos el archivo reservas
            fwrite(&Sreserva, sizeof(tReservas), 1, pf);

            //Agregamos la cancelacion al archivo de cancelados
            fwrite(&Scancelados,sizeof(tCancelados),1,arch);

            printf("La cancelacion de la reserva %lu se ha realizado con exito.\n", cod);

            cancelado=1;
            break;

        }

    }

    if(cancelado!=1)
        printf("Codigo de reserva no encontrado.\n");


    fclose(pf);
    fclose(arch);


    return 1;

}

int verificarCheckInFechaActual(const char *nombreArch)
{
    FILE *pf = fopen(nombreArch, "rb");
    tReservas Sreserva;
    time_t hoy;
    int contadorReservas = 0, duracion;

    if(!pf)
    {
        printf("No se pudo abrir el archivo  %s\n", nombreArch);
        return 0;
    }

    // Verificar si ya existe checkins.txt y si la fecha concuerda

    hoy=obtenerFechaActual();
    struct tm *infohoy = localtime(&hoy);
    char fechahoy[11];
    sprintf(fechahoy,"%02d/%02d/%04d", infohoy->tm_mday, infohoy->tm_mon +1, infohoy->tm_year + 1900);

    FILE *txt = fopen("checkins.txt", "rt");
    if (txt)
    {
        char fechaArchivo[11];
        if(fgets(fechaArchivo, sizeof(fechaArchivo), txt)){
            fechaArchivo[strcspn(fechaArchivo,"\n")] =0;
            if(strcmp(fechahoy,fechaArchivo)==0){
                printf("el archivo ya existe y puede consultarlo \n");
                fclose(txt);
                return 1;
            }
        }
        fclose(txt);
        printf("la fecha del archivo no coincide con la de hoy, creando nuevo archivo... \n");
        remove("checkins.txt");
    }

    // Crear nuevo archivo de texto
    txt = fopen("checkins.txt", "wt");
    if (!txt)
    {
        printf("Error al crear checkins.txt\n");
        fclose(pf);
        return 0;
    }


    printf("Fecha hoy: ");
    imprimirFecha(hoy);
    printf("\n");

    formatearFecha(hoy, txt); //Escribe primera linea del txt con fecha actual

    //1° recorrido: contar reservas validas

    fread(&Sreserva,sizeof(tReservas),1,pf);

    while(!feof(pf)) //Lectura para contar reservas
    {
        time_t fllegada = obtenerFechaParam(Sreserva.fechaLlegada);

        if(strcmp(Sreserva.estado,"Activa")==0 && fllegada==hoy)
            contadorReservas++;

        fread(&Sreserva,sizeof(tReservas),1,pf);
    }


    if(contadorReservas==0)
    {
        fprintf(txt, "No hay check-ins para la fecha indicada.\n");
        printf("No hay check-ins para hoy.\n");
        fclose(pf);
        fclose(txt);
        return 0;

    }

    fprintf(txt, "Cantidad de check-ins esperados: %d\n", contadorReservas);

    // Reiniciamos el puntero al inicio del archivo
    rewind(pf);


    fread(&Sreserva, sizeof(tReservas), 1, pf);

    while (!feof(pf))
    {
        time_t fllegada = obtenerFechaParam(Sreserva.fechaLlegada);
        time_t fsalida = obtenerFechaParam(Sreserva.fechaSalida);
        struct tm *llegada = localtime(&fllegada);
        char bllegada[30];
        strftime(bllegada, sizeof(bllegada),"%d/%m/%Y", llegada);
        struct tm *salida = localtime(&fsalida);
        char bsalida[30];
        strftime(bsalida, sizeof(bsalida),"%d/%m/%Y", salida);


        if (strcmp(Sreserva.estado, "Activa") == 0 && fllegada==hoy)
        {

            duracion = diferenciaDias(fllegada, fsalida);

            fprintf(txt, "%lu|%s|%s|%s|%u|%u|%s|%d dias\n",
                    Sreserva.nroReserva,
                    bllegada,
                    bsalida,
                    Sreserva.responsable.nombreYApellido,
                    Sreserva.responsable.dni,
                    Sreserva.cantidadPersonas,
                    Sreserva.estado,
                    duracion);
        }

        fread(&Sreserva, sizeof(tReservas), 1, pf);
    }

    printf("Archivo checkins.txt creado con éxito.\n");

    fclose(pf);
    fclose(txt);

    return 1;


}

int verificarCheckOutFechaActual(const char *nombreArch)
{
    FILE *pf = fopen(nombreArch,"rb");
    tReservas Sreserva;
    time_t hoy;
    int contadorReservas=0, duracion;

    if(!pf)
    {
        printf("No se pudo abrir el archivo  %s\n",nombreArch);
        return 0;
    }

    // Verificar si ya existe checkouts.txt
    hoy=obtenerFechaActual();
    struct tm *infohoy = localtime(&hoy);
    char fechahoy[11];
    sprintf(fechahoy,"%02d/%02d/%04d", infohoy->tm_mday, infohoy->tm_mon +1, infohoy->tm_year + 1900);

    FILE *txt = fopen("checkouts.txt", "rt");
    if (txt)
    {
        char fechaArchivo[11];
        if(fgets(fechaArchivo, sizeof(fechaArchivo), txt)){
            fechaArchivo[strcspn(fechaArchivo,"\n")] =0;
            if(strcmp(fechahoy,fechaArchivo)==0){
                printf("el archivo ya existe y puede consultarlo\n");
                fclose(txt);
                return 1;
            }
        }
        fclose(txt);
        printf("la fecha del archivo no coincide con la de hoy, creando nuevo archivo... \n");
        remove("checkouts.txt");
    }

    // Crear nuevo archivo de texto
    txt = fopen("checkouts.txt", "wt");
    if (!txt)
    {
        printf("Error al crear checkouts.txt\n");
        fclose(pf);
        return 0;
    }

    hoy=obtenerFechaActual();
    printf("Fecha hoy: ");
    imprimirFecha(hoy);
    printf("\n");

    formatearFecha(hoy,txt); //Escribe primera linea del txt con fecha actual

    // 1° recorrido: contar reservas validas
    fread(&Sreserva,sizeof(tReservas),1,pf);

    while(!feof(pf)) //Lectura para contar reservas
    {
        time_t fsalida = obtenerFechaParam(Sreserva.fechaSalida);

        if((strcmpi(Sreserva.estado, "En curso") == 0 || strcmpi(Sreserva.estado, "Activa")) && fsalida==hoy)
            contadorReservas++;

        fread(&Sreserva,sizeof(tReservas),1,pf);
    }


    if(contadorReservas==0)
    {
        fprintf(txt, "No hay check-outs para la fecha indicada.\n");
        printf("No hay check-outs para hoy.\n");
        fclose(pf);
        fclose(txt);
        return 0;

    }
    fprintf(txt, "Cantidad de check-outs esperados: %d\n", contadorReservas);

    // Reiniciamos el puntero al inicio del archivo
    rewind(pf);


    fread(&Sreserva, sizeof(tReservas), 1, pf);

    while (!feof(pf))
    {
        time_t fllegada = obtenerFechaParam(Sreserva.fechaLlegada);
        time_t fsalida = obtenerFechaParam(Sreserva.fechaSalida);
        struct tm *llegada = localtime(&fllegada);
        char bllegada[30];
        strftime(bllegada, sizeof(bllegada),"%d/%m/%Y", llegada);
        struct tm *salida = localtime(&fsalida);
        char bsalida[30];
        strftime(bsalida, sizeof(bsalida),"%d/%m/%Y", salida);

        if ((strcmpi(Sreserva.estado, "En curso") == 0 || strcmpi(Sreserva.estado, "Activa")) && fsalida==hoy)
        {
            duracion = diferenciaDias(fllegada, fsalida);

            fprintf(txt, "%lu|%s|%s|%s|%u|%u|%s|%d dias\n",
                    Sreserva.nroReserva,
                    bllegada,
                    bsalida,
                    Sreserva.responsable.nombreYApellido,
                    Sreserva.responsable.dni,
                    Sreserva.cantidadPersonas,
                    Sreserva.estado,
                    duracion);
        }

        fread(&Sreserva, sizeof(tReservas), 1, pf);
    }

    printf("Archivo checkouts.txt creado con éxito.\n");

    fclose(pf);
    fclose(txt);

    return 1;


}

int reporteOcupacion(const char *nombreArch)
{

    FILE *pf=fopen(nombreArch,"rb");
    tReservas Sreserva;
    time_t fechaInicio,fechaFin;
    int totalOcupadas = 0, ocupadasIndividual=0, ocupadasDoble=0, ocupadasTriple = 0, ocupadasSuite = 0; //Contadores por tipo de habitacion

    if(!pf)
    {
        printf("No se pudo abrir el archivo %s\n",nombreArch);
        return 0;
    }

    printf("Ingrese fecha de inicio en formato DD MM AAAA: ");
    fechaInicio = validarFechas();
    if(fechaInicio== -1){
        return 0;
    }

    printf("Ingrese fecha de fin en formato DD MM AAAA: ");
    fechaFin = validarFechas();
    if(fechaFin == -1){
        return 0;
    }

    fread(&Sreserva,sizeof(tReservas),1,pf);

    while(!feof(pf))
    {
        //Preguntamos si la habitacion esta reservada u ocupada en el rango de fechas

        if ((strcmp(Sreserva.estado,"Activa")==0 || strcmp(Sreserva.estado,"En curso")==0) && Sreserva.fechaLlegada <= fechaFin && Sreserva.fechaSalida >= fechaInicio)
        {
            for (int i = 0; i < MAX_HABITACIONES; i++)
            {
                tHabitaciones *hab = &Sreserva.habitaciones[i];

                if (hab->codigo == 0 || hab->tipo[0]=='\0') // posición vacía
                    continue;

                totalOcupadas += hab->cantidad;

                if (strcmp(hab->tipo, "Individual") == 0)
                    ocupadasIndividual += hab->cantidad;
                else if (strcmp(hab->tipo, "Doble") == 0)
                    ocupadasDoble += hab->cantidad;
                else if (strcmp(hab->tipo, "Triple") == 0)
                    ocupadasTriple += hab->cantidad;
                else if (strcmp(hab->tipo, "Suite") == 0)
                    ocupadasSuite += hab->cantidad;
            }


        }


        fread(&Sreserva,sizeof(tReservas),1,pf);
    }


    printf("\n===== REPORTE DE OCUPACIÓN =====\n");
    printf("Periodo: ");
    imprimirFecha(fechaInicio);
    printf(" - ");
    imprimirFecha(fechaFin);
    printf("\n");

    if (totalOcupadas == 0) //No entro al if
    {
        printf("No se registraron ocupaciones en el periodo indicado.\n");
    }
    else
    {
        printf("Total de habitaciones ocupadas o reservadas: %d\n", totalOcupadas);
        printf("\nDetalle por tipo:\n");
        printf(" - Individual: %d\n", ocupadasIndividual);
        printf(" - Doble: %d\n", ocupadasDoble);
        printf(" - Triple: %d\n", ocupadasTriple);
        printf(" - Suite: %d\n", ocupadasSuite);
    }
    printf("==============================\n\n");


    fclose(pf);

    return 1;
}

time_t validarFechas(){

    struct tm fecha = {0};
    int dia, mes, anio;
    scanf("%d %d %d", &dia, &mes, &anio);
    fecha.tm_mday=dia;
    fecha.tm_mon= mes-1;
    fecha.tm_year = anio-1900;
    fecha.tm_hour=0;
    fecha.tm_min=0;
    fecha.tm_sec=0;

    time_t t = mktime(&fecha);
    if(t==-1){
        printf("Error convirtiendo fecha \n");
        return (time_t)-1;
    }

    struct tm *verif = localtime(&t);
    if(verif->tm_mday != dia || verif->tm_mon != mes-1 || verif->tm_year != anio -1900){
        printf("La fecha %d %d %d Es invalida \n",dia, mes, anio);
        return (time_t)-1;

    }

    return t;


}

int registrarCheckInCheckOut(const char *nombreArch)
{
    FILE *pf=fopen(nombreArch,"r+b");
    tReservas Sreserva;
    unsigned long cod;
    int opcion, encontrado=0;


    if(!pf)
    {
        printf("No se pudo abrir el archivo %s\n", nombreArch);
        return 0;
    }

    printf("Ingrese codigo de la reserva: ");
    scanf("%lu", &cod);

    printf("Desea registrar el check-in (1) o el check-out(2): ");
    scanf("%d",&opcion);


    fread(&Sreserva,sizeof(tReservas),1,pf);

    while(!feof(pf))
    {

        if(Sreserva.nroReserva==cod)
        {
            time_t hoy = obtenerFechaActual();
            time_t fllegada = obtenerFechaParam(Sreserva.fechaLlegada);
            time_t fsalida = obtenerFechaParam(Sreserva.fechaSalida);
            //para checkear que las fechas de las reservas esten permitidas, no tiene sentido pasar a  una reserva que ya termino

            encontrado=1; //Encontro el codigo

            if(opcion==1 && strcmp(Sreserva.estado , "Activa")==0 && (fllegada <= hoy && hoy <= fsalida)) //Check-in
            {
                strcpy(Sreserva.estado,"En curso");
                fseek(pf, (-1)*(long)sizeof(tReservas), SEEK_CUR);
                fwrite(&Sreserva, sizeof(tReservas), 1, pf); //Actualizamos archivo
                fflush(pf);
                printf("Check-in realizado con éxito.\n");
                break;

            }else if(opcion==1){
                printf("No se puede realizar el check-in. Estado actual: %s\n", Sreserva.estado);
                break;
            }


            if (opcion==2 && (strcmp(Sreserva.estado, "En curso")==0 || strcmp(Sreserva.estado, "Activa")==0) &&(fsalida <= hoy)) //Check-out
            {

                strcpy(Sreserva.estado, "Finalizada");
                fseek(pf, (-1)*(long)sizeof(tReservas), 1);
                fwrite(&Sreserva, sizeof(tReservas), 1, pf); //Actualizamos archivo
                fflush(pf);
                printf("Check-out realizado con éxito.\n");
                break;

            }else if(opcion==2){
                printf("No se puede realizar el check-out. Estado actual: %s\n", Sreserva.estado);
                break;
            }


            if(opcion!=1 || opcion!=2)
                printf("opcion no valida \n");


        }

        fread(&Sreserva,sizeof(tReservas),1,pf);
    }


    if(!encontrado)
        printf("No se encontro el codigo de la reserva.\n");

    fclose(pf);

    return 1;

}

int obtenerHabitaciones(const char *nombreArch)
{
    FILE *pf=fopen(nombreArch, "rb");
    tReservas Sreserva;
    int encontradas = 0;
    unsigned long long hoy, maniana;


    if(!pf)
    {
        printf("No se pudo abrir el archivo %s\n", nombreArch);
        return 0;
    }


    hoy=obtenerFechaActual();
    maniana=obtenerFechaManiana();

    printf("Fecha actual: ");
    imprimirFecha(hoy);

    printf("\n");

    printf("Habitaciones que se liberaran el dia: ");
    imprimirFecha(maniana);
    printf("\n\n");


    fread(&Sreserva,sizeof(tReservas),1,pf);

    while(!feof(pf))
    {
        if (Sreserva.fechaSalida == maniana)

        {
            printf("Reserva Nro %lu - Responsable: %s\n",
                   Sreserva.nroReserva, Sreserva.responsable.nombreYApellido);

            for (int i = 0; i < MAX_HABITACIONES; i++)
            {
                if (Sreserva.habitaciones[i].codigo == 0)
                    break;

                printf("  Tipo: %s | Cantidad: %d | Capacidad: %d personas\n",
                       Sreserva.habitaciones[i].tipo,
                       Sreserva.habitaciones[i].cantidad,
                       Sreserva.habitaciones[i].capacidad);
            }

            printf("-------------------------------------------\n");
            encontradas = 1;
        }

        fread(&Sreserva,sizeof(tReservas),1,pf);
    }

    if(!encontradas)
        printf("No hay habitaciones que se liberen maniana.\n");


    fclose(pf);
    return 1;
}
