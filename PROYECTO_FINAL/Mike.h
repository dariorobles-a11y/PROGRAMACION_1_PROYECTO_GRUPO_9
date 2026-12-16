#ifndef MIKE_H
#define MIKE_H

#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include "estructuras.h"
using namespace std;

bool existeInternoActivo(int idBuscado);
bool registrarMovimientoEnArchivo(Movimiento mov);
int siguienteIdMovimiento();
void registrarInterno();
void buscarInternoPorID();
void modificarInterno();
void darDeBajaInterno();
void listarInternosActivos();
void registrarCelda();
void listarMovimientos();
void exportarFichaInterno();
void verCeldasYOcupacion();
void asignarCeldaAInterno();

void reporteOrdenadoPorCondena();
void buscarInternoOrdenado();
void reporteEstadistico();

void limpiarEntrada ()
{
    cin.clear();
    cin.ignore(10000, '\n');
}
void escribirLog(const string &evento,const string &detalle )
{
    ofstream archivo;
    archivo.open("log_movimientos.txt", ios::app);
    if(archivo.is_open())
    {
        archivo<<"["<<evento<<"] "<<detalle<<"\n";
    }
    else
    {
        cout<<"EL ARCHIVO NO SE PUDO ABRIR"<<endl;
    }
    archivo.close();
}
void mostrarLog()
{
    bool hay_lineas=false;
    string linea="";
    ifstream archivo;
    archivo.open("log_movimientos.txt");
    if(archivo.is_open())
    {
        while (getline(archivo,linea))
        {
            cout<<linea<<endl;
            hay_lineas=true;
        }
        if(hay_lineas==false)
        {
            cout<<"NO HAY REGISTROS EN LA BITACORA"<<endl;
        }
        archivo.close();
    }
    else 
    {
        cout<<"EL ARCHIVO NO SE PUDO ABRIR"<<endl;
    }
}
bool validarFecha(Fecha fecha1)
{
    bool valido=true;
    if(fecha1.anio>=1926 && fecha1.anio<=2126)
    {
        if(fecha1.mes>=1 && fecha1.mes<=12)
        {
            switch (fecha1.mes)
            {
                case 1:
                if(fecha1.dia<1 || fecha1.dia>31)
                {
                    valido=false;
                }
                break;
            
                case 2:
                {
                    int diasFebrero = 28;
                    if ((fecha1.anio % 4 == 0 && fecha1.anio % 100 != 0) || fecha1.anio % 400 == 0)
                    {
                        diasFebrero = 29;
                    }
                    if(fecha1.dia<1 || fecha1.dia>diasFebrero)
                    {
                        valido=false;
                    }
                }
                break;
            
                case 3:
                if(fecha1.dia<1 || fecha1.dia>31)
                {
                    valido=false;
                }
                break;
 
                case 4:
                if(fecha1.dia<1 || fecha1.dia>30)
                {
                    valido=false;
                }
                break;
                
                case 5:
                if(fecha1.dia<1 || fecha1.dia>31)
                {
                    valido=false;
                }
                break;
                
                case 6:
                if(fecha1.dia<1 || fecha1.dia>30)
                {
                    valido=false;
                }
                break;
 
                case 7:
                if(fecha1.dia<1 || fecha1.dia>31)
                {
                    valido=false;
                }
                break;
                
                case 8:
                if(fecha1.dia<1 || fecha1.dia>31)
                {
                    valido=false;
                }
                break;
                case 9:
                if(fecha1.dia<1 || fecha1.dia>30)
                {
                    valido=false;
                }
                break;
                case 10:
                if(fecha1.dia<1 || fecha1.dia>31)
                {
                    valido=false;
                }
                break;
 
                case 11:
                if(fecha1.dia<1 || fecha1.dia>30)
                {
                    valido=false;
                }
                break;
 
                case 12:
                if(fecha1.dia<1 || fecha1.dia>31)
                {
                    valido=false;
                }
                break;
 
                default:
                cout<<"CARACTER O NUMERO INVALIDO"<<endl;
                break;
            }
        }
        else
        {
            cout<<"ERROR EN EL MES"<<endl;
            valido=false;
        }
    }
    else
    {
        cout<<"ANIO NO PERMITIDO "<<endl;
        valido=false;
    }
    return valido;
}

void limpiarPantalla()
{
#if defined(_WIN32) && !defined(SIN_PAUSA)
    system("cls");
#endif
}

void pausar()
{
#if defined(_WIN32) && !defined(SIN_PAUSA)
    system("pause");
#endif
}

void mostrarBienvenida()
{
    limpiarPantalla();
    cout << "\n============================================================\n";

    cout << R"ASCII(
                ___ __  __ ____  _____ _
               |_ _|  \/  |  _ \| ____| |
                | || |\/| | |_) |  _| | |
                | || |  | |  __/| |___| |___
               |___|_|  |_|_|   |_____|_____|

                ____   _____        ___   _
               |  _ \ / _ \ \      / / \ | |
               | | | | | | \ \ /\ / /|  \| |
               | |_| | |_| |\ V  V / | |\  |
               |____/ \___/  \_/\_/  |_| \_|
)ASCII" << "\n";
    cout << "============================================================\n";
    cout << "                    B I E N V E N I D O S\n";
    cout << "           Sistema de Administracion Penitenciaria\n";
    cout << "============================================================\n";
    cout << "\nIngrese su usuario y contrasena para entrar al sistema.\n";
}

bool iniciarSesion()
{
    const string USUARIO_CORRECTO = "magellan";
    const string CLAVE_CORRECTA = "impeldown";
    const int MAX_INTENTOS = 3;
    string usuario;
    string clave;
    int intentos = 0;

    mostrarBienvenida();

    while (intentos < MAX_INTENTOS)
    {
        cout << "\nUsuario: ";
        cin >> usuario;
        cout << "Contrasena: ";
        cin >> clave;

        if (cin.eof() || cin.fail())
        {
            cout << "\nEntrada finalizada. Saliendo del sistema.\n";
            return false;
        }

        if (usuario == USUARIO_CORRECTO && clave == CLAVE_CORRECTA)
        {
            escribirLog("LOGIN", "Ingreso correcto del usuario " + usuario);
            cout << "\nAcceso concedido. Bienvenido, " << usuario << ".\n";
            pausar();
            return true;
        }

        intentos++;
        escribirLog("LOGIN_FALLIDO", "Intento fallido con el usuario " + usuario);
        cout << "Usuario o contrasena incorrectos. Intentos restantes: "
             << (MAX_INTENTOS - intentos) << "\n";
    }

    cout << "\nDemasiados intentos fallidos. El sistema se cerrara.\n";
    pausar();
    return false;
}

int diasDelMes(int mes, int anio)
{
    if (mes == 2)
    {
        if ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0)
        {
            return 29;
        }
        return 28;
    }
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11)
    {
        return 30;
    }
    return 31;
}

Fecha fechaHoy()
{
    time_t ahora = time(0);
    tm *local = localtime(&ahora);
    Fecha hoy;
    hoy.dia = local->tm_mday;
    hoy.mes = local->tm_mon + 1;
    hoy.anio = local->tm_year + 1900;
    return hoy;
}

Fecha calcularFechaSalida(Fecha ingreso, int condenaMeses)
{
    Fecha salida;
    int totalMeses = (ingreso.mes - 1) + condenaMeses;
    salida.anio = ingreso.anio + totalMeses / 12;
    salida.mes = totalMeses % 12 + 1;
    salida.dia = ingreso.dia;

    if (salida.dia > diasDelMes(salida.mes, salida.anio))
    {
        salida.dia = diasDelMes(salida.mes, salida.anio);
    }
    return salida;
}

int fechaANumero(Fecha f)
{
    return f.anio * 10000 + f.mes * 100 + f.dia;
}

string textoUnidad(int cantidad, string singular, string plural)
{
    return to_string(cantidad) + " " + (cantidad == 1 ? singular : plural);
}

string tiempoRestante(Fecha salida, Fecha hoy)
{
    if (fechaANumero(salida) <= fechaANumero(hoy))
    {
        return "Condena cumplida";
    }

    int anios = salida.anio - hoy.anio;
    int meses = salida.mes - hoy.mes;
    int dias = salida.dia - hoy.dia;

    if (dias < 0)
    {
        meses--;
        int mesAnterior = salida.mes - 1;
        int anioAnterior = salida.anio;
        if (mesAnterior == 0)
        {
            mesAnterior = 12;
            anioAnterior--;
        }
        dias = dias + diasDelMes(mesAnterior, anioAnterior);
    }
    if (meses < 0)
    {
        anios--;
        meses = meses + 12;
    }

    string texto = "";
    if (anios > 0)
    {
        texto = textoUnidad(anios, "anio", "anios");
    }
    if (meses > 0)
    {
        if (texto != "") texto = texto + ", ";
        texto = texto + textoUnidad(meses, "mes", "meses");
    }
    if (dias > 0)
    {
        if (texto != "") texto = texto + ", ";
        texto = texto + textoUnidad(dias, "dia", "dias");
    }
    return texto;
}

const char* nombreDelito(int numero)
{
    static const char* nombres[36] = {
        "",
        "Hurto simple", "Hurto agravado", "Robo simple", "Robo agravado",
        "Robo con violencia o amenaza", "Estafa", "Estafa agravada",
        "Abuso de confianza", "Apropiacion indebida", "Extorsion",
        "Secuestro simple", "Secuestro extorsivo", "Lesiones leves",
        "Lesiones graves", "Lesiones gravisimas", "Homicidio culposo",
        "Homicidio simple", "Homicidio agravado", "Amenazas", "Coaccion",
        "Allanamiento de morada", "Danos a propiedad privada",
        "Danos a bienes publicos", "Incendio doloso",
        "Porte ilegal de arma blanca", "Porte ilegal de arma de fuego",
        "Tenencia de municiones no autorizadas", "Trafico ilicito de armas",
        "Posesion de sustancias controladas", "Trafico de sustancias controladas",
        "Peculado", "Cohecho (soborno)", "Falsificacion de documentos",
        "Evasion o intento de fuga", "Atentado contra funcionarios o guardias"
    };
    if (numero < 1 || numero > 35)
    {
        return "Desconocido";
    }
    return nombres[numero];
}

void seleccionarDelito(Interno &interno)
{
    int opcion = 0;
 
    cout << "\n=== MENU DE DELITOS (1 - 35) ===\n";
    cout << "1. Hurto simple\n";
    cout << "2. Hurto agravado\n";
    cout << "3. Robo simple\n";
    cout << "4. Robo agravado\n";
    cout << "5. Robo con violencia o amenaza\n";
    cout << "6. Estafa\n";
    cout << "7. Estafa agravada\n";
    cout << "8. Abuso de confianza\n";
    cout << "9. Apropiacion indebida\n";
    cout << "10. Extorsion\n";
    cout << "11. Secuestro simple\n";
    cout << "12. Secuestro extorsivo\n";
    cout << "13. Lesiones leves\n";
    cout << "14. Lesiones graves\n";
    cout << "15. Lesiones gravisimas\n";
    cout << "16. Homicidio culposo\n";
    cout << "17. Homicidio simple\n";
    cout << "18. Homicidio agravado\n";
    cout << "19. Amenazas\n";
    cout << "20. Coaccion\n";
    cout << "21. Allanamiento de morada\n";
    cout << "22. Danos a propiedad privada\n";
    cout << "23. Danos a bienes publicos\n";
    cout << "24. Incendio doloso\n";
    cout << "25. Porte ilegal de arma blanca\n";
    cout << "26. Porte ilegal de arma de fuego\n";
    cout << "27. Tenencia de municiones no autorizadas\n";
    cout << "28. Trafico ilicito de armas\n";
    cout << "29. Posesion de sustancias controladas\n";
    cout << "30. Trafico de sustancias controladas\n";
    cout << "31. Peculado\n";
    cout << "32. Cohecho (soborno)\n";
    cout << "33. Falsificacion de documentos\n";
    cout << "34. Evasion o intento de fuga\n";
    cout << "35. Atentado contra funcionarios o guardias\n";
 
    do
    {
        cout << "\nSeleccione el numero de delito (1 a 35): ";
        if (!(cin >> opcion))
        {
            limpiarEntrada();
            cout << "Ingrese un numero valido.\n";
            opcion = 0;
        }
        else if (opcion < 1 || opcion > 35)
        {
            cout << "Opcion fuera de rango. Elija entre 1 y 35.\n";
        }
    } while (opcion < 1 || opcion > 35);
 
    interno.delito = opcion;
 
    switch (opcion)
    {
        case 1:  interno.nivelSeguridad = 1; interno.condenaMeses = 12;  break;
        case 2:  interno.nivelSeguridad = 2; interno.condenaMeses = 36;  break;
        case 3:  interno.nivelSeguridad = 2; interno.condenaMeses = 48;  break;
        case 4:  interno.nivelSeguridad = 3; interno.condenaMeses = 96;  break;
        case 5:  interno.nivelSeguridad = 3; interno.condenaMeses = 120; break;
        case 6:  interno.nivelSeguridad = 2; interno.condenaMeses = 36;  break;
        case 7:  interno.nivelSeguridad = 2; interno.condenaMeses = 60;  break;
        case 8:  interno.nivelSeguridad = 1; interno.condenaMeses = 24;  break;
        case 9:  interno.nivelSeguridad = 1; interno.condenaMeses = 24;  break;
        case 10: interno.nivelSeguridad = 3; interno.condenaMeses = 108; break;
        case 11: interno.nivelSeguridad = 3; interno.condenaMeses = 144; break;
        case 12: interno.nivelSeguridad = 3; interno.condenaMeses = 240; break;
        case 13: interno.nivelSeguridad = 1; interno.condenaMeses = 12;  break;
        case 14: interno.nivelSeguridad = 2; interno.condenaMeses = 48;  break;
        case 15: interno.nivelSeguridad = 3; interno.condenaMeses = 96;  break;
        case 16: interno.nivelSeguridad = 2; interno.condenaMeses = 48;  break;
        case 17: interno.nivelSeguridad = 3; interno.condenaMeses = 180; break;
        case 18: interno.nivelSeguridad = 3; interno.condenaMeses = 300; break;
        case 19: interno.nivelSeguridad = 1; interno.condenaMeses = 12;  break;
        case 20: interno.nivelSeguridad = 2; interno.condenaMeses = 30;  break;
        case 21: interno.nivelSeguridad = 1; interno.condenaMeses = 18;  break;
        case 22: interno.nivelSeguridad = 1; interno.condenaMeses = 12;  break;
        case 23: interno.nivelSeguridad = 2; interno.condenaMeses = 36;  break;
        case 24: interno.nivelSeguridad = 3; interno.condenaMeses = 120; break;
        case 25: interno.nivelSeguridad = 1; interno.condenaMeses = 18;  break;
        case 26: interno.nivelSeguridad = 3; interno.condenaMeses = 84;  break;
        case 27: interno.nivelSeguridad = 2; interno.condenaMeses = 48;  break;
        case 28: interno.nivelSeguridad = 3; interno.condenaMeses = 180; break;
        case 29: interno.nivelSeguridad = 2; interno.condenaMeses = 36;  break;
        case 30: interno.nivelSeguridad = 3; interno.condenaMeses = 180; break;
        case 31: interno.nivelSeguridad = 3; interno.condenaMeses = 96;  break;
        case 32: interno.nivelSeguridad = 2; interno.condenaMeses = 48;  break;
        case 33: interno.nivelSeguridad = 2; interno.condenaMeses = 48;  break;
        case 34: interno.nivelSeguridad = 3; interno.condenaMeses = 72;  break;
        case 35: interno.nivelSeguridad = 3; interno.condenaMeses = 72;  break;
            default:
            cout << "Delito no reconocido.\n";
            break;
    }
 
    cout << "Registrado -> Delito #" << interno.delito<< " | Nivel de seguridad: " << interno.nivelSeguridad<< " | Condena: " << interno.condenaMeses << " meses.\n";
}
void generarComprobanteMovimiento(const Movimiento &mov)
{
    ofstream archivo;
    archivo.open("comprobante_movimiento.txt", ios::app);
    if(archivo.is_open())
    {
        archivo << "==========================================" << endl;
        archivo << "      COMPROBANTE DE MOVIMIENTO - SAPID     " << endl;
        archivo << "==========================================" << endl;
        archivo << "ID Movimiento : " << mov.idMovimiento << endl;
        archivo << "ID Interno    : " << mov.idInterno << endl;
        archivo << "Tipo          : " << mov.tipo << endl;
        archivo << "Detalle       : " << mov.detalle << endl;
        if (mov.parentesco[0] != '\0')
        {
            archivo << "Parentesco    : " << mov.parentesco << endl;
        }
        archivo << "Fecha         : " << mov.fecha.dia << "/"
                << mov.fecha.mes << "/" << mov.fecha.anio << endl;
        archivo << "==========================================" << endl;
        cout << "COMPROBANTE GENERADO CORRECTAMENTE" << endl;
    }
    else
    {
        cout << "EL ARCHIVO NO SE PUDO ABRIR" << endl;
    }
    archivo.close();
}
 
void mostrarSubmenuInternos()
{
    int opcion = -1;
    do
    {
        limpiarPantalla();
        cout << "\n--- GESTION DE INTERNOS ---\n";
        cout << "1. Registrar interno\n";
        cout << "2. Buscar interno por ID\n";
        cout << "3. Modificar datos de interno\n";
        cout << "4. Dar de baja interno\n";
        cout << "5. Listar internos activos\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        if (!(cin >> opcion))
        {
            limpiarEntrada();
            opcion = -1;
        }
 
        switch (opcion)
        {
            case 1:
                registrarInterno();
                pausar();
                break;
            case 2:
                buscarInternoPorID();
                pausar();
                break;
            case 3:
                modificarInterno();
                pausar();
                break;
            case 4:
                darDeBajaInterno();
                pausar();
                break;
            case 5:
                listarInternosActivos();
                pausar();
                break;
            case 0:
                break;
            default:
                cout << "Opcion no valida.\n";
                pausar();
                break;
        }
    } while (opcion != 0);
}
 
void mostrarSubmenuCeldas()
{
    int opcion = -1;
    do
    {
        limpiarPantalla();
        cout << "\n--- GESTION DE CELDAS ---\n";
        cout << "1. Ver celdas y ocupacion\n";
        cout << "2. Asignar celda a un interno\n";
        cout << "3. Registrar celda\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        if (!(cin >> opcion))
        {
            limpiarEntrada();
            opcion = -1;
        }
 
        switch (opcion)
        {
            case 1:
                verCeldasYOcupacion();
                pausar();
                break;
            case 2:
                asignarCeldaAInterno();
                pausar();
                break;
            case 3:
                registrarCelda();
                pausar();
                break;
            case 0:
                break;
            default:
                cout << "Opcion no valida.\n";
                pausar();
                break;
        }
    } while (opcion != 0);
}

void registrarVisitaOTraslado()
{
    Movimiento mov;
    int tipo;
    bool fechaValida = false;
    bool cancelado = false;

    cout << "\n--- REGISTRAR VISITA O TRASLADO ---\n";
    cout << "ID del interno: ";
    if (!(cin >> mov.idInterno))
    {
        limpiarEntrada();
        cout << "ID invalido.\n";
        return;
    }
    limpiarEntrada();

    if (!existeInternoActivo(mov.idInterno))
    {
        cout << "El interno no existe o no esta activo.\n";
        return;
    }

    cout << "Tipo (1. VISITA, 2. TRASLADO): ";
    if (!(cin >> tipo) || (tipo != 1 && tipo != 2))
    {
        limpiarEntrada();
        cout << "Tipo invalido.\n";
        return;
    }
    limpiarEntrada();
    strcpy(mov.tipo, tipo == 1 ? "VISITA" : "TRASLADO");

    cout << (tipo == 1 ? "Nombre del visitante: " : "Destino del traslado: ");
    cin.getline(mov.detalle, 60);

    mov.parentesco[0] = '\0';
    if (tipo == 1)
    {
        do
        {
            cout << "Parentesco con el interno (ej. madre, esposa, abogado): ";
            cin.getline(mov.parentesco, 30);
            if (cin.eof() && mov.parentesco[0] == '\0')
            {
                cout << "Entrada finalizada. Operacion cancelada.\n";
                return;
            }
            if (cin.fail() && !cin.eof())
            {
                cin.clear();
                cin.ignore(10000, '\n');
            }
            if (mov.parentesco[0] == '\0')
            {
                cout << "El parentesco no puede estar vacio.\n";
            }
        } while (mov.parentesco[0] == '\0');
    }

    while (!fechaValida && !cancelado)
    {
        cout << "Fecha (dia mes anio): ";
        if (!(cin >> mov.fecha.dia >> mov.fecha.mes >> mov.fecha.anio))
        {
            if (cin.eof())
            {
                cout << "Entrada finalizada. Operacion cancelada.\n";
                cancelado = true;
            }
            else
            {
                limpiarEntrada();
                cout << "Entrada invalida.\n";
            }
        }
        else if (validarFecha(mov.fecha))
        {
            fechaValida = true;
        }
        else
        {
            cout << "Fecha no valida.\n";
        }
    }

    if (!cancelado)
    {
        mov.idMovimiento = siguienteIdMovimiento();
        if (registrarMovimientoEnArchivo(mov))
        {
            generarComprobanteMovimiento(mov);
            string detalleLog = string(mov.detalle);
            if (mov.parentesco[0] != '\0')
            {
                detalleLog = detalleLog + " | Parentesco: " + string(mov.parentesco);
            }
            escribirLog("MOVIMIENTO", string(mov.tipo) + " del interno ID "
                        + to_string(mov.idInterno) + ": " + detalleLog);
        }
    }
}
 
void mostrarSubmenuMovimientos()
{
    int opcion = -1;
    do
    {
        limpiarPantalla();
        cout << "\n--- VISITAS Y TRASLADOS ---\n";
        cout << "1. Registrar visita o traslado\n";
        cout << "2. Ver historial de visitas y traslados\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        if (!(cin >> opcion))
        {
            limpiarEntrada();
            opcion = -1;
        }
 
        switch (opcion)
        {
            case 1:
                registrarVisitaOTraslado();
                pausar();
                break;
            case 2:
                listarMovimientos();
                pausar();
                break;
            case 0:
                break;
            default:
                cout << "Opcion no valida.\n";
                pausar();
                break;
        }
    } while (opcion != 0);
}
 
void mostrarSubmenuReportes()
{
    int opcion = -1;
    do
    {
        limpiarPantalla();
        cout << "\n--- REPORTES Y LOG ---\n";
        cout << "1. Reporte ordenado por condena\n";
        cout << "2. Buscar interno en lista ordenada\n";
        cout << "3. Reporte estadistico simple\n";
        cout << "4. Ver log_movimientos.txt\n";
        cout << "5. Exportar ficha de un interno a .txt\n";
        cout << "0. Volver\n";
        cout << "Seleccione una opcion: ";
        if (!(cin >> opcion))
        {
            limpiarEntrada();
            opcion = -1;
        }
 
        switch (opcion)
        {
            case 1:
                reporteOrdenadoPorCondena();
                pausar();
                break;
            case 2:
                buscarInternoOrdenado();
                pausar();
                break;
            case 3:
                reporteEstadistico();
                pausar();
                break;
            case 4:
                mostrarLog();
                pausar();
                break;
            case 5:
                exportarFichaInterno();
                pausar();
                break;
            case 0:
                break;
            default:
                cout << "Opcion no valida.\n";
                pausar();
                break;
        }
    } while (opcion != 0);
}
 
void mostrarMenuPrincipal()
{
    int opcion = -1;
    do
    {
        limpiarPantalla();
        cout << "\n============================================\n";
        cout << "  SISTEMA DE ADMINISTRACION PENITENCIARIA\n";
        cout << "============================================\n";
        cout << "1. Gestion de internos\n";
        cout << "2. Gestion de celdas\n";
        cout << "3. Visitas y traslados\n";
        cout << "4. Reportes y log\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        if (!(cin >> opcion))
        {
            limpiarEntrada();
            opcion = -1;
        }
 
        switch (opcion)
        {
            case 1:
                mostrarSubmenuInternos();
                break;
            case 2:
                mostrarSubmenuCeldas();
                break;
            case 3:
                mostrarSubmenuMovimientos();
                break;
            case 4:
                mostrarSubmenuReportes();
                break;
            case 0:
                escribirLog("CIERRE", "Se cerro el sistema");
                cout << "Saliendo del sistema...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
                pausar();
                break;
        }
    } while (opcion != 0);
}

#endif