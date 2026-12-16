#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

const char* const ARCHIVO_INTERNOS = "internos.dat";
const char* const ARCHIVO_CELDAS = "celdas.dat";
const char* const ARCHIVO_MOVIMIENTOS = "movimientos.dat";
const char* const ARCHIVO_LOG = "log_movimientos.txt";
const char* const ARCHIVO_COMPROBANTE = "comprobante_movimiento.txt";

struct Fecha
{
    int dia;
    int mes;
    int anio;
};

struct Interno
{
    int idInterno;
    char nombre[60];
    int delito;
    int nivelSeguridad;
    int condenaMeses;
    Fecha fechaIngreso;
    char codigoCelda[10];
    bool activo;
};

struct Celda
{
    char codigoCelda[10];
    int capacidadMaxima;
    int ocupacionActual;
    int nivelSeguridad;
};

struct Movimiento
{
    int idMovimiento;
    int idInterno;
    char tipo[15];
    char detalle[60];
    char parentesco[30];
    Fecha fecha;
};

struct ReporteInterno
{
    int idInterno;
    char nombre[60];
    int nivelSeguridad;
    int condenaMeses;
};

#endif