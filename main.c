#include <stdio.h>
#include "funciones.h"

int main(int argc, char *argv[]) {
    int opc, opc2;
    do {
        opc = menu();
        switch (opc) {
            case 1:
                crearVehiculo(-1); 
                break;
            case 2:
                listarCatalogoCompleto();
                break;
            case 3:
                editarVehiculo();
                break;
            case 4:
                crearComprador();
                break;
            case 5:
                listarCompradores();
                break;
            case 6:
                filtrarPorPreferenciaCliente();
                break;
            case 7:
                procesarNuevaVenta();
                break;
            case 8:
                listarTransacciones();
                break;
            default:
                printf("No existe la opción seleccionada.\n");
                break;
        }
        printf("\n¿Desea seleccionar otra opción del menú? 1.Sí / 2.No: ");
        opc2 = validarFloatRango(1, 2);
    } while (opc2 == 1);

    printf("\nCierre de plataforma SGIC completado. ¡Hasta luego!\n");
    return 0;
}