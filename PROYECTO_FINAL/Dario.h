#ifndef DARIO_H
#define DARIO_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include "estructuras.h"
#include "Mike.h"

using namespace std;

bool existeIdInterno(int idBuscado)
{
    Interno reg;
    ifstream archivo;
    archivo.open("internos.dat", ios::in | ios::binary);
    bool encontrado = false;

    if (archivo.is_open())
    {
        while (!encontrado && archivo.read((char*) &reg, sizeof(Interno)))
        {
            if (reg.idInterno == idBuscado)
            {
                encontrado = true;
            }
        }
        archivo.close();
    }

    return encontrado;
}

bool existeInternoActivo(int idBuscado)
{
    Interno reg;
    ifstream archivo;
    archivo.open("internos.dat", ios::in | ios::binary);
    bool encontrado = false;

    if (archivo.is_open())
    {
        while (!encontrado && archivo.read((char*) &reg, sizeof(Interno)))
        {
            if (reg.idInterno == idBuscado && reg.activo == true)
            {
                encontrado = true;
            }
        }
        archivo.close();
    }

    return encontrado;
}

void registrarInterno()
{
    Interno nuevo;
    nuevo.codigoCelda[0] = '\0';
    nuevo.activo = true;
    bool idValido = false;
    bool fechaValida = false;
    bool cancelado = false;

    cout << "\n--- REGISTRAR INTERNO ---\n";

    while (!idValido && !cancelado)
    {
        cout << "Ingrese ID del interno: ";
        if (!(cin >> nuevo.idInterno) || nuevo.idInterno <= 0)
        {
            if (cin.eof())
            {
                cout << "Entrada finalizada. Registro cancelado.\n";
                cancelado = true;
            }
            else
            {
                limpiarEntrada();
                cout << "Ingrese un numero entero mayor a 0.\n";
            }
        }
        else if (existeIdInterno(nuevo.idInterno))
        {
            cout << "Ese ID ya esta registrado. Pruebe con otro.\n";
        }
        else
        {
            idValido = true;
        }
    }

    if (!cancelado)
    {
        limpiarEntrada();
        cout << "Ingrese nombre completo: ";
        cin.getline(nuevo.nombre, 60);

        seleccionarDelito(nuevo);

        while (!fechaValida && !cancelado)
        {
            cout << "Ingrese fecha de ingreso (dia mes anio): ";
            if (!(cin >> nuevo.fechaIngreso.dia >> nuevo.fechaIngreso.mes >> nuevo.fechaIngreso.anio))
            {
                if (cin.eof())
                {
                    cout << "Entrada finalizada. Registro cancelado.\n";
                    cancelado = true;
                }
                else
                {
                    limpiarEntrada();
                    cout << "Entrada invalida en la fecha.\n";
                }
            }
            else if (!validarFecha(nuevo.fechaIngreso))
            {
                cout << "Fecha no valida. Intente de nuevo.\n";
            }
            else
            {
                fechaValida = true;
            }
        }
    }

    if (!cancelado)
    {
        ofstream salida;
        salida.open("internos.dat", ios::app | ios::binary);

        if (salida.is_open())
        {
            salida.write((char*) &nuevo, sizeof(Interno));
            salida.close();

            escribirLog("ALTA_INTERNO", "Se registro el interno ID " + to_string(nuevo.idInterno) + " (" + string(nuevo.nombre) + ")");
            cout << "Interno guardado correctamente en internos.dat.\n";
        }
        else
        {
            cout << "No se pudo abrir internos.dat para guardar.\n";
        }
    }
}

void buscarInternoPorID()
{
    int idBuscado;
    Interno reg;
    bool encontrado = false;

    cout << "\n--- BUSCAR INTERNO POR ID ---\n";
    cout << "Ingrese ID a buscar: ";
    if (!(cin >> idBuscado))
    {
        limpiarEntrada();
        cout << "ID invalido.\n";
        return;
    }

    ifstream entrada;
    entrada.open("internos.dat", ios::in | ios::binary);

    if (entrada.is_open())
    {
        while (!encontrado && entrada.read((char*) &reg, sizeof(Interno)))
        {
            if (reg.idInterno == idBuscado)
            {
                encontrado = true;
                cout << "\nID Interno      : " << reg.idInterno << endl;
                cout << "Nombre          : " << reg.nombre << endl;
                cout << "Delito          : " << reg.delito << " - " << nombreDelito(reg.delito) << endl;
                cout << "Nivel seguridad : " << reg.nivelSeguridad << endl;
                cout << "Condena (meses) : " << reg.condenaMeses << endl;
                Fecha fechaSalida = calcularFechaSalida(reg.fechaIngreso, reg.condenaMeses);
                cout << "Fecha de salida : " << fechaSalida.dia << "/"
                     << fechaSalida.mes << "/" << fechaSalida.anio << endl;
                if (reg.activo)
                {
                    cout << "Tiempo restante : " << tiempoRestante(fechaSalida, fechaHoy()) << endl;
                }
                else
                {
                    cout << "Tiempo restante : No aplica (interno dado de baja)" << endl;
                }
                cout << "Fecha ingreso   : " << reg.fechaIngreso.dia << "/"
                     << reg.fechaIngreso.mes << "/" << reg.fechaIngreso.anio << endl;
                cout << "Codigo celda    : " << (reg.codigoCelda[0] != '\0' ? reg.codigoCelda : "Sin asignar") << endl;
                cout << "Estado          : " << (reg.activo ? "Activo" : "Inactivo") << endl;
            }
        }
        entrada.close();

        if (!encontrado)
        {
            cout << "No se encontro ningun interno con ID " << idBuscado << ".\n";
        }
    }
    else
    {
        cout << "No se pudo abrir internos.dat.\n";
    }
}

void modificarInterno()
{
    int idBuscado;
    Interno reg;
    bool encontrado = false;

    cout << "\n--- MODIFICAR DATOS DE INTERNO ---\n";
    cout << "Ingrese ID del interno: ";
    if (!(cin >> idBuscado))
    {
        limpiarEntrada();
        cout << "ID invalido.\n";
        return;
    }

    fstream archivo;
    archivo.open("internos.dat", ios::in | ios::out | ios::binary);

    if (archivo.is_open())
    {
        while (!encontrado && archivo.read((char*) &reg, sizeof(Interno)))
        {
            if (reg.idInterno == idBuscado)
            {
                int opcionCampo;
                encontrado = true;

                if (reg.activo == false)
                {
                    cout << "El interno esta dado de baja; no se puede modificar.\n";
                    archivo.close();
                    return;
                }

                cout << "Interno: " << reg.nombre
                     << " | Nivel actual: " << reg.nivelSeguridad
                     << " | Condena actual: " << reg.condenaMeses << " meses\n";
                cout << "1. Modificar condena (meses)\n";
                cout << "2. Modificar nivel de seguridad (1: Baja, 2: Media, 3: Alta)\n";
                cout << "Elija una opcion: ";

                if (!(cin >> opcionCampo))
                {
                    limpiarEntrada();
                    cout << "Opcion invalida.\n";
                    archivo.close();
                    return;
                }

                if (opcionCampo == 1)
                {
                    int nuevaCondena;
                    cout << "Ingrese nueva condena en meses: ";
                    if (!(cin >> nuevaCondena) || nuevaCondena <= 0)
                    {
                        limpiarEntrada();
                        cout << "Condena invalida.\n";
                        archivo.close();
                        return;
                    }
                    reg.condenaMeses = nuevaCondena;
                }
                else if (opcionCampo == 2)
                {
                    int nuevoNivel;
                    cout << "Ingrese nuevo nivel de seguridad (1, 2 o 3): ";
                    if (!(cin >> nuevoNivel) || nuevoNivel < 1 || nuevoNivel > 3)
                    {
                        limpiarEntrada();
                        cout << "Nivel invalido.\n";
                        archivo.close();
                        return;
                    }
                    reg.nivelSeguridad = nuevoNivel;
                }
                else
                {
                    cout << "Opcion no valida.\n";
                    archivo.close();
                    return;
                }

                archivo.seekp(-1 * (int)sizeof(Interno), ios::cur);
                archivo.write((char*) &reg, sizeof(Interno));
                archivo.close();

                escribirLog("MODIFICAR_INTERNO", "Actualizado interno ID " + to_string(reg.idInterno));
                cout << "Datos actualizados correctamente.\n";
                return;
            }
        }
        archivo.close();

        if (!encontrado)
        {
            cout << "No se encontro un interno con ID " << idBuscado << ".\n";
        }
    }
    else
    {
        cout << "No se pudo abrir internos.dat.\n";
    }
}

void darDeBajaInterno()
{
    int idBuscado;
    Interno reg;
    bool encontrado = false;
    char celdaLiberar[10];
    celdaLiberar[0] = '\0';

    cout << "\n--- DAR DE BAJA A INTERNO ---\n";
    cout << "Ingrese ID del interno: ";
    if (!(cin >> idBuscado))
    {
        limpiarEntrada();
        cout << "ID invalido.\n";
        return;
    }

    fstream archivoInternos;
    archivoInternos.open("internos.dat", ios::in | ios::out | ios::binary);

    if (archivoInternos.is_open())
    {
        while (!encontrado && archivoInternos.read((char*) &reg, sizeof(Interno)))
        {
            if (reg.idInterno == idBuscado)
            {
                encontrado = true;

                if (reg.activo == false)
                {
                    cout << "Ese interno ya se encuentra dado de baja.\n";
                    archivoInternos.close();
                    return;
                }

                reg.activo = false;

                int i = 0;
                while (reg.codigoCelda[i] != '\0' && i < 9)
                {
                    celdaLiberar[i] = reg.codigoCelda[i];
                    i++;
                }
                celdaLiberar[i] = '\0';
                reg.codigoCelda[0] = '\0';

                archivoInternos.seekp(-1 * (int)sizeof(Interno), ios::cur);
                archivoInternos.write((char*) &reg, sizeof(Interno));
                archivoInternos.close();

                if (celdaLiberar[0] != '\0')
                {
                    Celda cel;
                    fstream archivoCeldas;
                    archivoCeldas.open("celdas.dat", ios::in | ios::out | ios::binary);

                    if (archivoCeldas.is_open())
                    {
                        bool celdaLiberada = false;

                        while (!celdaLiberada && archivoCeldas.read((char*) &cel, sizeof(Celda)))
                        {
                            bool mismaCelda = true;
                            int j = 0;

                            while (mismaCelda && (cel.codigoCelda[j] != '\0' || celdaLiberar[j] != '\0'))
                            {
                                if (cel.codigoCelda[j] != celdaLiberar[j])
                                {
                                    mismaCelda = false;
                                }
                                else
                                {
                                    j++;
                                }
                            }

                            if (mismaCelda)
                            {
                                if (cel.ocupacionActual > 0)
                                {
                                    cel.ocupacionActual = cel.ocupacionActual - 1;
                                }
                                archivoCeldas.seekp(-1 * (int)sizeof(Celda), ios::cur);
                                archivoCeldas.write((char*) &cel, sizeof(Celda));
                                celdaLiberada = true;
                            }
                        }
                        archivoCeldas.close();
                    }
                }

                escribirLog("BAJA_INTERNO", "Baja logica del interno ID " + to_string(reg.idInterno));
                cout << "Interno dado de baja correctamente.\n";
                return;
            }
        }
        archivoInternos.close();

        if (!encontrado)
        {
            cout << "No se encontro un interno con ID " << idBuscado << ".\n";
        }
    }
    else
    {
        cout << "No se pudo abrir internos.dat.\n";
    }
}

void listarInternosActivos()
{
    Interno reg;
    int contador = 0;

    ifstream entrada;
    entrada.open("internos.dat", ios::in | ios::binary);

    cout << "\n--- LISTADO DE INTERNOS ACTIVOS ---\n";
    if (entrada.is_open())
    {
        cout << "ID\tNIVEL\tCONDENA\tCELDA\t\tNOMBRE\n";
        while (entrada.read((char*) &reg, sizeof(Interno)))
        {
            if (reg.activo == true)
            {
                cout << reg.idInterno << "\t"
                     << reg.nivelSeguridad << "\t"
                     << reg.condenaMeses << "\t"
                     << (reg.codigoCelda[0] != '\0' ? reg.codigoCelda : "SIN_CELDA") << "\t\t"
                     << reg.nombre << endl;
                contador++;
            }
        }
        entrada.close();

        if (contador == 0)
        {
            cout << "No hay internos activos en este momento.\n";
        }
    }
    else
    {
        cout << "No se pudo abrir internos.dat.\n";
    }
}

void verCeldasYOcupacion()
{
    Celda cel;
    int totalCeldas = 0;

    ifstream entrada;
    entrada.open("celdas.dat", ios::in | ios::binary);

    cout << "\n--- CELDAS Y OCUPACION ---\n";
    if (entrada.is_open())
    {
        cout << "CODIGO\tNIVEL\tOCUPACION / CAPACIDAD\n";
        while (entrada.read((char*) &cel, sizeof(Celda)))
        {
            cout << cel.codigoCelda << "\t"
                 << cel.nivelSeguridad << "\t"
                 << cel.ocupacionActual << " / " << cel.capacidadMaxima << endl;
            totalCeldas++;
        }
        entrada.close();

        if (totalCeldas == 0)
        {
            cout << "No hay celdas registradas en celdas.dat.\n";
        }
    }
    else
    {
        cout << "No se pudo abrir celdas.dat.\n";
    }
}

void asignarCeldaAInterno()
{
    int idBuscado;
    string codigoTexto;
    char codigoBuscado[10];
    char codigoAnterior[10];
    Interno reg;
    Celda cel;
    Celda celAnterior;
    bool internoEncontrado = false;
    bool celdaEncontrada = false;
    bool tieneCeldaAnterior = false;

    cout << "\n--- ASIGNAR CELDA A INTERNO ---\n";
    cout << "Ingrese ID del interno: ";
    if (!(cin >> idBuscado))
    {
        limpiarEntrada();
        cout << "ID invalido.\n";
        return;
    }

    cout << "Ingrese codigo de celda: ";
    cin >> codigoTexto;
    if (codigoTexto.length() > 9)
    {
        cout << "El codigo de celda no puede tener mas de 9 caracteres.\n";
        return;
    }
    strcpy(codigoBuscado, codigoTexto.c_str());

    fstream archivoInternos;
    archivoInternos.open("internos.dat", ios::in | ios::out | ios::binary);
    if (!archivoInternos.is_open())
    {
        cout << "No se pudo abrir internos.dat.\n";
        return;
    }

    while (!internoEncontrado && archivoInternos.read((char*) &reg, sizeof(Interno)))
    {
        if (reg.idInterno == idBuscado)
        {
            internoEncontrado = true;
        }
    }

    if (!internoEncontrado)
    {
        cout << "No existe un interno con ID " << idBuscado << ".\n";
        archivoInternos.close();
        return;
    }

    if (reg.activo == false)
    {
        cout << "El interno esta inactivo; no se le puede asignar celda.\n";
        archivoInternos.close();
        return;
    }

    if (strcmp(reg.codigoCelda, codigoBuscado) == 0)
    {
        cout << "El interno ya esta asignado a la celda " << codigoBuscado << ".\n";
        archivoInternos.close();
        return;
    }

    fstream archivoCeldas;
    archivoCeldas.open("celdas.dat", ios::in | ios::out | ios::binary);
    if (!archivoCeldas.is_open())
    {
        cout << "No se pudo abrir celdas.dat.\n";
        archivoInternos.close();
        return;
    }

    while (!celdaEncontrada && archivoCeldas.read((char*) &cel, sizeof(Celda)))
    {
        if (strcmp(cel.codigoCelda, codigoBuscado) == 0)
        {
            celdaEncontrada = true;
        }
    }

    if (!celdaEncontrada)
    {
        cout << "No se encontro la celda " << codigoBuscado << ".\n";
        archivoCeldas.close();
        archivoInternos.close();
        return;
    }

    streampos posCeldaNueva = archivoCeldas.tellg();

    if (cel.ocupacionActual >= cel.capacidadMaxima)
    {
        cout << "La celda " << cel.codigoCelda << " ya esta llena.\n";
        archivoCeldas.close();
        archivoInternos.close();
        return;
    }

    if (cel.nivelSeguridad != reg.nivelSeguridad)
    {
        cout << "El nivel de seguridad de la celda (" << cel.nivelSeguridad
             << ") no coincide con el del interno (" << reg.nivelSeguridad << ").\n";
        archivoCeldas.close();
        archivoInternos.close();
        return;
    }

    strcpy(codigoAnterior, reg.codigoCelda);
    tieneCeldaAnterior = (codigoAnterior[0] != '\0');

    strcpy(reg.codigoCelda, cel.codigoCelda);
    cel.ocupacionActual = cel.ocupacionActual + 1;

    archivoInternos.seekp(-1 * (int)sizeof(Interno), ios::cur);
    archivoInternos.write((char*) &reg, sizeof(Interno));

    if (tieneCeldaAnterior)
    {
        archivoCeldas.clear();
        archivoCeldas.seekg(0, ios::beg);
        bool anteriorActualizada = false;

        while (!anteriorActualizada && archivoCeldas.read((char*) &celAnterior, sizeof(Celda)))
        {
            if (strcmp(celAnterior.codigoCelda, codigoAnterior) == 0)
            {
                if (celAnterior.ocupacionActual > 0)
                {
                    celAnterior.ocupacionActual = celAnterior.ocupacionActual - 1;
                }
                archivoCeldas.seekp(-1 * (int)sizeof(Celda), ios::cur);
                archivoCeldas.write((char*) &celAnterior, sizeof(Celda));
                anteriorActualizada = true;
            }
        }
    }

    archivoCeldas.clear();
    archivoCeldas.seekp(posCeldaNueva - (streamoff) sizeof(Celda));
    archivoCeldas.write((char*) &cel, sizeof(Celda));

    archivoCeldas.close();
    archivoInternos.close();

    if (tieneCeldaAnterior)
    {
        escribirLog("ASIGNAR_CELDA", "Interno ID " + to_string(reg.idInterno) + " reasignado de la celda "
                    + string(codigoAnterior) + " a la celda " + string(cel.codigoCelda));
        cout << "Interno reasignado de la celda " << codigoAnterior << " a la celda " << cel.codigoCelda << ".\n";
    }
    else
    {
        escribirLog("ASIGNAR_CELDA", "Interno ID " + to_string(reg.idInterno) + " asignado a celda " + string(cel.codigoCelda));
        cout << "Celda " << cel.codigoCelda << " asignada correctamente.\n";
    }
}

bool registrarMovimientoEnArchivo(Movimiento mov)
{
    if (!existeInternoActivo(mov.idInterno))
    {
        cout << "Error: el interno ID " << mov.idInterno << " no existe o no esta activo.\n";
        return false;
    }

    ofstream salida;
    salida.open("movimientos.dat", ios::app | ios::binary);

    if (salida.is_open())
    {
        salida.write((char*) &mov, sizeof(Movimiento));
        salida.close();
        return true;
    }
    else
    {
        cout << "No se pudo abrir movimientos.dat para guardar el movimiento.\n";
        return false;
    }
}

bool existeCelda(const char *codigo)
{
    Celda cel;
    ifstream archivo;
    archivo.open("celdas.dat", ios::in | ios::binary);
    bool encontrada = false;

    if (archivo.is_open())
    {
        while (!encontrada && archivo.read((char*) &cel, sizeof(Celda)))
        {
            if (strcmp(cel.codigoCelda, codigo) == 0)
            {
                encontrada = true;
            }
        }
        archivo.close();
    }

    return encontrada;
}

void registrarCelda()
{
    Celda nueva;

    cout << "\n--- REGISTRAR CELDA ---\n";
    limpiarEntrada();
    cout << "Ingrese codigo de celda (maximo 9 caracteres): ";
    cin.getline(nueva.codigoCelda, 10);

    if (nueva.codigoCelda[0] == '\0')
    {
        cout << "El codigo no puede estar vacio.\n";
        return;
    }

    if (existeCelda(nueva.codigoCelda))
    {
        cout << "Esa celda ya esta registrada.\n";
        return;
    }

    cout << "Ingrese capacidad maxima: ";
    if (!(cin >> nueva.capacidadMaxima) || nueva.capacidadMaxima <= 0)
    {
        limpiarEntrada();
        cout << "Capacidad invalida.\n";
        return;
    }

    cout << "Ingrese nivel de seguridad (1: Baja, 2: Media, 3: Alta): ";
    if (!(cin >> nueva.nivelSeguridad) || nueva.nivelSeguridad < 1 || nueva.nivelSeguridad > 3)
    {
        limpiarEntrada();
        cout << "Nivel invalido.\n";
        return;
    }

    nueva.ocupacionActual = 0;

    ofstream salida;
    salida.open("celdas.dat", ios::app | ios::binary);

    if (salida.is_open())
    {
        salida.write((char*) &nueva, sizeof(Celda));
        salida.close();

        escribirLog("ALTA_CELDA", "Se registro la celda " + string(nueva.codigoCelda));
        cout << "Celda guardada correctamente en celdas.dat.\n";
    }
    else
    {
        cout << "No se pudo abrir celdas.dat para guardar.\n";
    }
}

void listarMovimientos()
{
    Movimiento mov;
    int contador = 0;

    ifstream entrada;
    entrada.open("movimientos.dat", ios::in | ios::binary);

    cout << "\n--- HISTORIAL DE VISITAS Y TRASLADOS ---\n";
    if (entrada.is_open())
    {
        while (entrada.read((char*) &mov, sizeof(Movimiento)))
        {
            cout << "#" << mov.idMovimiento
                 << " | Interno " << mov.idInterno
                 << " | " << mov.tipo
                 << " | " << mov.fecha.dia << "/" << mov.fecha.mes << "/" << mov.fecha.anio
                 << " | " << mov.detalle;
            if (mov.parentesco[0] != '\0')
            {
                cout << " | Parentesco: " << mov.parentesco;
            }
            cout << endl;
            contador++;
        }
        entrada.close();

        if (contador == 0)
        {
            cout << "No hay movimientos registrados.\n";
        }
    }
    else
    {
        cout << "No hay movimientos registrados (movimientos.dat no existe).\n";
    }
}

int siguienteIdMovimiento()
{
    ifstream archivo;
    archivo.open("movimientos.dat", ios::in | ios::binary);

    if (!archivo.is_open())
    {
        return 1;
    }

    archivo.seekg(0, ios::end);
    long bytes = (long) archivo.tellg();
    archivo.close();

    return (int)(bytes / sizeof(Movimiento)) + 1;
}

#endif