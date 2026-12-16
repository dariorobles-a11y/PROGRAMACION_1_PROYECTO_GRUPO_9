#ifndef MARCOS_H
#define MARCOS_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include "estructuras.h"
#include "Mike.h"   // limpiarEntrada()

using namespace std;

void cargarReporte(vector<ReporteInterno> &lista)
{
    ifstream archivo("internos.dat", ios::binary);
    if (!archivo.is_open())
    {
        cout << "No se pudo abrir internos.dat\n";
        return;
    }
    Interno in;
    while (archivo.read((char*)&in, sizeof(Interno)))
    {
        if (in.activo == true)
        {
            ReporteInterno r;
            r.idInterno = in.idInterno;
            r.nivelSeguridad = in.nivelSeguridad;
            r.condenaMeses = in.condenaMeses;
            for (int i = 0; i < 60; i++)
            {
                r.nombre[i] = in.nombre[i];
            }
            lista.push_back(r);
        }
    }
    archivo.close();
}

void ordenarPorCondena(vector<ReporteInterno> &v)
{
    int n = v.size();
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (v[j].condenaMeses > v[j + 1].condenaMeses)
            {
                ReporteInterno aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}

void ordenarPorId(vector<ReporteInterno> &v)
{
    int n = v.size();
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (v[j].idInterno > v[j + 1].idInterno)
            {
                ReporteInterno aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}

int busquedaBinaria(vector<ReporteInterno> &v, int id)
{
    int inicio = 0;
    int fin = v.size() - 1;
    while (inicio <= fin)
    {
        int medio = (inicio + fin) / 2;
        if (v[medio].idInterno == id)
        {
            return medio;
        }
        else if (v[medio].idInterno < id)
        {
            inicio = medio + 1;
        }
        else
        {
            fin = medio - 1;
        }
    }
    return -1;
}

void reporteOrdenadoPorCondena()
{
    vector<ReporteInterno> lista;
    cargarReporte(lista);
    if (lista.size() == 0)
    {
        cout << "No hay internos activos.\n";
        return;
    }
    ordenarPorCondena(lista);

    cout << "\nID\tNIVEL\tCONDENA\tNOMBRE\n";
    for (int i = 0; i < (int)lista.size(); i++)
    {
        cout << lista[i].idInterno << "\t"
             << lista[i].nivelSeguridad << "\t"
             << lista[i].condenaMeses << "\t"
             << lista[i].nombre << "\n";
    }
}

void buscarInternoOrdenado()
{
    vector<ReporteInterno> lista;
    cargarReporte(lista);
    if (lista.size() == 0)
    {
        cout << "No hay internos activos.\n";
        return;
    }
    ordenarPorId(lista);

    int id;
    cout << "ID a buscar: ";
    if (!(cin >> id))
    {
        limpiarEntrada();
        cout << "ID invalido.\n";
        return;
    }

    int pos = busquedaBinaria(lista, id);
    if (pos == -1)
    {
        cout << "Interno no encontrado.\n";
    }
    else
    {
        cout << "Encontrado -> " << lista[pos].nombre
             << " | Nivel: " << lista[pos].nivelSeguridad
             << " | Condena: " << lista[pos].condenaMeses << " meses\n";
    }
}

void reporteEstadistico()
{
    vector<ReporteInterno> lista;
    cargarReporte(lista);

    int nivel1 = 0, nivel2 = 0, nivel3 = 0;
    for (int i = 0; i < (int)lista.size(); i++)
    {
        if (lista[i].nivelSeguridad == 1) nivel1++;
        else if (lista[i].nivelSeguridad == 2) nivel2++;
        else if (lista[i].nivelSeguridad == 3) nivel3++;
    }

    cout << "\n--- ESTADISTICAS ---\n";
    cout << "Internos activos: " << lista.size() << "\n";
    cout << "Nivel 1 (Baja):  " << nivel1 << "\n";
    cout << "Nivel 2 (Media): " << nivel2 << "\n";
    cout << "Nivel 3 (Alta):  " << nivel3 << "\n";

    ifstream archivo("celdas.dat", ios::binary);
    if (!archivo.is_open())
    {
        cout << "No se pudo abrir celdas.dat\n";
        return;
    }
    cout << "\nCELDA\tOCUPACION\n";
    Celda c;
    while (archivo.read((char*)&c, sizeof(Celda)))
    {
        cout << c.codigoCelda << "\t"<< c.ocupacionActual << "/" << c.capacidadMaxima << "\n";
    }
    archivo.close();
}

void exportarFichaInterno()
{
    int id;
    cout << "\n--- EXPORTAR FICHA DE INTERNO A .TXT ---\n";
    cout << "ID del interno: ";
    if (!(cin >> id))
    {
        limpiarEntrada();
        cout << "ID invalido.\n";
        return;
    }

    Interno in;
    bool encontrado = false;
    ifstream archivoInternos("internos.dat", ios::binary);
    if (!archivoInternos.is_open())
    {
        cout << "No se pudo abrir internos.dat\n";
        return;
    }
    while (archivoInternos.read((char*)&in, sizeof(Interno)))
    {
        if (in.idInterno == id)
        {
            encontrado = true;
            break;
        }
    }
    archivoInternos.close();

    if (!encontrado)
    {
        cout << "No existe un interno con ID " << id << ".\n";
        return;
    }

    string nombreArchivo = "ficha_interno_" + to_string(id) + ".txt";
    ofstream ficha(nombreArchivo);
    if (!ficha.is_open())
    {
        cout << "No se pudo crear " << nombreArchivo << "\n";
        return;
    }

    Fecha salida = calcularFechaSalida(in.fechaIngreso, in.condenaMeses);
    Fecha hoy = fechaHoy();

    ficha << "==========================================\n";
    ficha << "     FICHA DE INTERNO - IMPEL DOWN\n";
    ficha << "==========================================\n";
    ficha << "Fecha de emision : " << hoy.dia << "/" << hoy.mes << "/" << hoy.anio << "\n\n";
    ficha << "ID Interno       : " << in.idInterno << "\n";
    ficha << "Nombre           : " << in.nombre << "\n";
    ficha << "Delito           : " << in.delito << " - " << nombreDelito(in.delito) << "\n";
    ficha << "Nivel seguridad  : " << in.nivelSeguridad << "\n";
    ficha << "Condena (meses)  : " << in.condenaMeses << "\n";
    ficha << "Fecha de ingreso : " << in.fechaIngreso.dia << "/" << in.fechaIngreso.mes
          << "/" << in.fechaIngreso.anio << "\n";
    ficha << "Fecha de salida  : " << salida.dia << "/" << salida.mes << "/" << salida.anio << "\n";
    if (in.activo)
    {
        ficha << "Tiempo restante  : " << tiempoRestante(salida, hoy) << "\n";
    }
    else
    {
        ficha << "Tiempo restante  : No aplica (interno dado de baja)\n";
    }
    ficha << "Celda            : " << (in.codigoCelda[0] != '\0' ? in.codigoCelda : "Sin asignar") << "\n";
    ficha << "Estado           : " << (in.activo ? "Activo" : "Dado de baja") << "\n";

    ficha << "\n------------------------------------------\n";
    ficha << "HISTORIAL DE VISITAS Y TRASLADOS\n";
    ficha << "------------------------------------------\n";

    int total = 0;
    Movimiento mov;
    ifstream archivoMov("movimientos.dat", ios::binary);
    if (archivoMov.is_open())
    {
        while (archivoMov.read((char*)&mov, sizeof(Movimiento)))
        {
            if (mov.idInterno == id)
            {
                total++;
                ficha << "\n#" << mov.idMovimiento << " | " << mov.tipo << " | "
                      << mov.fecha.dia << "/" << mov.fecha.mes << "/" << mov.fecha.anio << "\n";
                if (strcmp(mov.tipo, "VISITA") == 0)
                {
                    ficha << "   Visitante  : " << mov.detalle << "\n";
                    if (mov.parentesco[0] != '\0')
                    {
                        ficha << "   Parentesco : " << mov.parentesco << "\n";
                    }
                }
                else
                {
                    ficha << "   Destino    : " << mov.detalle << "\n";
                }
            }
        }
        archivoMov.close();
    }

    if (total == 0)
    {
        ficha << "\nSin movimientos registrados.\n";
    }
    ficha << "\nTotal de movimientos: " << total << "\n";
    ficha << "==========================================\n";
    ficha.close();

    escribirLog("EXPORTAR_FICHA", "Ficha del interno ID " + to_string(id) + " guardada en " + nombreArchivo);
    cout << "Ficha generada correctamente: " << nombreArchivo << "\n";
}

#endif