
#include <iostream>
#include "estructuras.h"
#include "Mike.h"
#include "Dario.h"
#include "Marcos.h"
#include "Demo.h"
 
int main()
{
    if (iniciarSesion())
    {
        cargarDatosDemoSiNoHay();
        mostrarMenuPrincipal();
    }
    return 0;
}
 