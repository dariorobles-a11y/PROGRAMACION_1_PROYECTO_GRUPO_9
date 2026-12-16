#ifndef DEMO_H
#define DEMO_H

#include <iostream>
#include <fstream>
#include <cstring>
#include "estructuras.h"
#include "Mike.h"   // escribirLog(), fechaHoy(), diasDelMes(), pausar()

using namespace std;

// ============================================================================
// DATOS DE DEMOSTRACION (personajes de One Piece)
// No modifica ninguna funcion existente. Solo se ejecuta si internos.dat y
// celdas.dat no existen o estan vacios, asi nunca duplica ni pisa datos reales.
// ============================================================================

bool archivoVacioOInexistente(const char *nombre)
{
    ifstream f(nombre, ios::in | ios::binary);
    if (!f.is_open())
    {
        return true;
    }
    f.seekg(0, ios::end);
    long bytes = (long) f.tellg();
    f.close();
    return bytes == 0;
}

// Devuelve la fecha de hoy menos "meses" meses.
// Las fechas de ingreso de la demo se calculan asi (en vez de escribirlas fijas)
// para que el tiempo restante sea logico sin importar el dia en que se ejecute.
Fecha fechaHaceMeses(int meses)
{
    Fecha hoy = fechaHoy();
    int total = hoy.anio * 12 + (hoy.mes - 1) - meses;
    Fecha f;
    f.anio = total / 12;
    f.mes = total % 12 + 1;
    f.dia = hoy.dia;
    if (f.dia > diasDelMes(f.mes, f.anio))
    {
        f.dia = diasDelMes(f.mes, f.anio);
    }
    return f;
}

void cargarDatosDemo()
{
    // Nivel y condena por delito (misma tabla que seleccionarDelito, indice 1..35)
    const int nivelDelito[36] = {0,
        1,2,2,3,3,2,2,1,1,3, 3,3,1,2,3,2,3,3,1,2,
        1,1,2,3,1,3,2,3,2,3, 3,2,2,3,3};
    const int condenaDelito[36] = {0,
        12,36,48,96,120,36,60,24,24,108, 144,240,12,48,96,48,180,300,12,30,
        18,12,36,120,18,84,48,180,36,180, 96,48,48,72,72};

    // ---------------- CELDAS ----------------
    const int NC = 6;
    Celda celdas[NC];
    const char *codigos[NC]  = {"A-01", "A-02", "B-01", "B-02", "C-01", "C-02"};
    const int capacidades[NC] = {2, 3, 2, 4, 2, 3};
    const int niveles[NC]     = {1, 1, 2, 2, 3, 3};
    for (int i = 0; i < NC; i++)
    {
        strcpy(celdas[i].codigoCelda, codigos[i]);
        celdas[i].capacidadMaxima = capacidades[i];
        celdas[i].nivelSeguridad = niveles[i];
        celdas[i].ocupacionActual = 0;
    }

    // ---------------- INTERNOS ----------------
    // mesesAtras = hace cuantos meses ingreso (la fecha se calcula desde hoy)
    const int NI = 15;
    struct Datos { int id; const char *nombre; int delito; int mesesAtras; int celda; bool activo; };
    Datos datos[NI] = {
        { 1, "Buggy el Payaso",        1,   3,  0, true  },
        { 2, "Galdino (Mr. 3)",       22,  13,  0, true  },   // condena ya cumplida
        { 3, "Bon Clay (Mr. 2)",       8,  10,  1, true  },
        { 4, "Daz Bonez (Mr. 1)",     19,   1, -1, true  },
        { 5, "Emporio Ivankov",        2,  20,  2, true  },
        { 6, "Catarina Devon",         6,   6,  2, true  },
        { 7, "Van Augur",              3,  30,  3, true  },
        { 8, "Jinbe",                 14,  12,  3, true  },
        { 9, "Monkey D. Luffy",        4,  18,  4, true  },
        {10, "Sir Crocodile",         18,  60,  4, true  },
        {11, "Shiryu de la Lluvia",   12, 100,  5, true  },
        {12, "Donquixote Doflamingo", 30,   8, -1, true  },
        {13, "Jesus Burgess",         20,  14, -1, false },
        {14, "Avalo Pizarro",          9,  30, -1, false },
        {15, "Portgas D. Ace",        26,  40,  5, true  }
    };

    ofstream salidaInternos("internos.dat", ios::binary | ios::trunc);
    for (int i = 0; i < NI; i++)
    {
        Interno in;
        memset(&in, 0, sizeof(Interno));
        in.idInterno = datos[i].id;
        strncpy(in.nombre, datos[i].nombre, 59);
        in.delito = datos[i].delito;
        in.nivelSeguridad = nivelDelito[datos[i].delito];
        in.condenaMeses = condenaDelito[datos[i].delito];
        in.fechaIngreso = fechaHaceMeses(datos[i].mesesAtras);
        in.activo = datos[i].activo;
        if (datos[i].celda >= 0)
        {
            strcpy(in.codigoCelda, codigos[datos[i].celda]);
            celdas[datos[i].celda].ocupacionActual++;
        }
        salidaInternos.write((char*) &in, sizeof(Interno));
    }
    salidaInternos.close();

    ofstream salidaCeldas("celdas.dat", ios::binary | ios::trunc);
    for (int i = 0; i < NC; i++)
    {
        salidaCeldas.write((char*) &celdas[i], sizeof(Celda));
    }
    salidaCeldas.close();

    // ---------------- MOVIMIENTOS ----------------
    const int NM = 4;
    struct DatosMov { int idInterno; const char *tipo; const char *detalle; const char *parentesco; int mesesAtras; };
    DatosMov movs[NM] = {
        { 9, "VISITA",   "Monkey D. Garp",  "Abuelo",         2 },
        {15, "TRASLADO", "Marineford",      "",               1 },
        { 8, "VISITA",   "Nami",            "Amiga",          1 },
        {10, "VISITA",   "Nico Robin",      "Ex subordinada", 0 }
    };

    ofstream salidaMov("movimientos.dat", ios::binary | ios::trunc);
    for (int i = 0; i < NM; i++)
    {
        Movimiento m;
        memset(&m, 0, sizeof(Movimiento));
        m.idMovimiento = i + 1;
        m.idInterno = movs[i].idInterno;
        strncpy(m.tipo, movs[i].tipo, 14);
        strncpy(m.detalle, movs[i].detalle, 59);
        strncpy(m.parentesco, movs[i].parentesco, 29);
        m.fecha = fechaHaceMeses(movs[i].mesesAtras);
        salidaMov.write((char*) &m, sizeof(Movimiento));

        string detalleLog = string(m.detalle);
        if (m.parentesco[0] != '\0')
        {
            detalleLog = detalleLog + " | Parentesco: " + string(m.parentesco);
        }
        escribirLog("MOVIMIENTO", string(m.tipo) + " del interno ID " + to_string(m.idInterno) + ": " + detalleLog);
    }
    salidaMov.close();

    escribirLog("DEMO", "Se cargaron datos de demostracion (6 celdas, 15 internos, 4 movimientos)");
    cout << "\n[DEMO] Datos de demostracion cargados: 6 celdas, 15 internos (13 activos), 4 movimientos.\n";
    pausar();
}

void cargarDatosDemoSiNoHay()
{
    if (archivoVacioOInexistente(ARCHIVO_INTERNOS) && archivoVacioOInexistente(ARCHIVO_CELDAS))
    {
        cargarDatosDemo();
    }
}

#endif