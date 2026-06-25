#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "funciones.h"

int menu() {
    printf("\n============================================\n");
    printf("        CONCESIONARIA RUEDAS DE ORO         \n");
    printf("============================================\n");
    printf("1. Registrar Vehículo\n");
    printf("2. Listar Catálogo General\n");
    printf("3. Editar Información de Vehículo\n");
    printf("4. Registrar Cliente (Comprador)\n");
    printf("5. Listar Base de Clientes\n");
    printf("6. Búsqueda Avanzada / Filtros (Caso Rubén)\n");
    printf("7. Registrar Nueva Venta\n");
    printf("8. Listar Libro Diario de Transacciones\n");
    printf(">> ");
    int opc = validarFloatRango(1, 8);
    return opc;
}

void crearVehiculo(int pos) {
    CatalogoVehiculo auto_nuevo;
    printf("Ingrese el código único del vehículo: ");
    auto_nuevo.id_item = validarFloatRango(1, 99999);
    
    printf("Ingrese la marca del vehículo: ");
    leerCadena(auto_nuevo.marca_auto, 30);
    
    printf("Ingrese el modelo del vehículo: ");
    leerCadena(auto_nuevo.modelo_auto, 30);
    
    printf("Ingrese el tipo (Ej: Camioneta, Sedan): ");
    leerCadena(auto_nuevo.tipo_auto, 20);
    
    printf("Ingrese la condición (Ej: Nuevo, Usado): ");
    leerCadena(auto_nuevo.condicion_auto, 10);
    
    printf("Ingrese el año de fabricación: ");
    auto_nuevo.anio_fabricacion = validarFloatRango(1900, 2027);
    
    printf("Ingrese el precio de venta ($): ");
    auto_nuevo.costo_unidad = validarFloatRango(1, 1000000);
    
    auto_nuevo.estado_stock = 1; 

    guardarVehiculo(&auto_nuevo, pos);
}

void guardarVehiculo(CatalogoVehiculo *auto_nuevo, int pos) {
    FILE *f;
    if (pos != -1) {
        f = fopen("vehiculos.dat", "rb+");
    } else {
        f = fopen("vehiculos.dat", "ab+");
    }
    
    if (f == NULL) return;
    
    if (pos != -1) {
        fseek(f, pos, SEEK_SET);
    }
    fwrite(auto_nuevo, sizeof(CatalogoVehiculo), 1, f);
    fclose(f);
    printf("¡Datos del vehículo guardados de forma exitosa!\n");
}

int leerVehiculos(CatalogoVehiculo *inventario, int n) {
    FILE *f = fopen("vehiculos.dat", "rb+");
    if (f == NULL) return 0;
    int numAutos = fread(inventario, sizeof(CatalogoVehiculo), n, f);
    fclose(f);
    return numAutos;
}

void listarCatalogoCompleto() {
    CatalogoVehiculo inventario[100];
    int numAutos = leerVehiculos(inventario, 100);
    printf("\nCOD.\tMARCA\t\tMODELO\t\tTIPO\t\tCOND.\tAÑO\tPRECIO\t\tDISPO.\n");
    printf("-------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < numAutos; i++) {
        printf("%d\t%-12s\t%-12s\t%-12s\t%-8s\t%d\t$%-10.2f\t%s\n", 
               inventario[i].id_item, inventario[i].marca_auto, inventario[i].modelo_auto,
               inventario[i].tipo_auto, inventario[i].condicion_auto, inventario[i].anio_fabricacion,
               inventario[i].costo_unidad, inventario[i].estado_stock ? "SI" : "NO");
    }
}

int buscarVehiculoPorCodigo() {
    CatalogoVehiculo auto_temp;
    int codigoBuscar;
    int pos = 0, flag = 0;
    
    printf("Ingrese el código único del vehículo a buscar: ");
    codigoBuscar = validarFloatRango(1, 99999);
    
    FILE *f = fopen("vehiculos.dat", "rb+");
    if (f == NULL) return -1;
    
    while (fread(&auto_temp, sizeof(CatalogoVehiculo), 1, f)) {
        if (auto_temp.id_item == codigoBuscar) {
            flag = 1;
            break;
        }
        pos = ftell(f);
    }
    fclose(f);
    return (flag == 0) ? -1 : pos;
}

void editarVehiculo() {
    int pos = buscarVehiculoPorCodigo();
    if (pos == -1) {
        printf("Error: Vehículo no encontrado en la base de datos.\n");
        return;
    }
    crearVehiculo(pos);
}

void crearComprador() {
    Comprador nuevo;
    printf("\n--- REGISTRAR NUEVO CLIENTE ---\n");
    printf("Cédula/ID: ");
    leerCadena(nuevo.id_identificacion, 15);
    printf("Nombre completo: ");
    leerCadena(nuevo.nombre_completo, 50);
    printf("Edad: ");
    nuevo.edad_usuario = validarFloatRango(1, 120);
    printf("Celular de contacto: ");
    leerCadena(nuevo.celular_contacto, 15);

    FILE *f = fopen("compradores.dat", "ab+");
    if (f == NULL) return;
    fwrite(&nuevo, sizeof(Comprador), 1, f);
    fclose(f);
    printf("¡Cliente registrado exitosamente!\n");
}

void listarCompradores() {
    Comprador c;
    FILE *f = fopen("compradores.dat", "rb");
    if (f == NULL) {
        printf("No existen clientes registrados.\n");
        return;
    }
    printf("\nCÉDULA\t\tNOMBRE COMPLETO\t\t\t\tEDAD\tCELULAR\n");
    printf("-----------------------------------------------------------------------------\n");
    while (fread(&c, sizeof(Comprador), 1, f)) {
        printf("%-12s\t%-35s\t%d\t%-12s\n", c.id_identificacion, c.nombre_completo, c.edad_usuario, c.celular_contacto);
    }
    fclose(f);
}

void filtrarPorPreferenciaCliente() {
    CatalogoVehiculo auto_temp;
    char marcaBuscar[30], tipoBuscar[20], condBuscar[10];
    float topePrecio;
    int encontrados = 0;

    printf("\n--- ASISTENTE DE BÚSQUEDA AVANZADA ---\n");
    printf("Ingrese el Tipo requerido (Ej: Camioneta): ");
    leerCadena(tipoBuscar, 20);
    printf("Ingrese la Marca requerida (Ej: Chevrolet): ");
    leerCadena(marcaBuscar, 30);
    printf("Ingrese la Condición requerida (Ej: Usado): ");
    leerCadena(condBuscar, 10);
    printf("Ingrese el Presupuesto Máximo disponible: ");
    topePrecio = validarFloatRango(1, 1000000);

    FILE *f = fopen("vehiculos.dat", "rb");
    if (f == NULL) return;

    printf("\nCOD.\tMARCA\t\tMODELO\t\tTIPO\t\tCOND.\tAÑO\tPRECIO\n");
    printf("-------------------------------------------------------------------------------------\n");
    while (fread(&auto_temp, sizeof(CatalogoVehiculo), 1, f)) {
        if (strcasecmp(auto_temp.tipo_auto, tipoBuscar) == 0 &&
            strcasecmp(auto_temp.marca_auto, marcaBuscar) == 0 &&
            strcasecmp(auto_temp.condicion_auto, condBuscar) == 0 &&
            auto_temp.costo_unidad <= topePrecio &&
            auto_temp.estado_stock == 1) {
            
            printf("%d\t%-12s\t%-12s\t%-12s\t%-8s\t%d\t$%-10.2f\n", 
                   auto_temp.id_item, auto_temp.marca_auto, auto_temp.modelo_auto,
                   auto_temp.tipo_auto, auto_temp.condicion_auto, auto_temp.anio_fabricacion,
                   auto_temp.costo_unidad);
            encontrados++;
        }
    }
    fclose(f);
    if (encontrados == 0) printf("No se encontraron unidades disponibles con esos criterios.\n");
}

void procesarNuevaVenta() {
    RegistroTransaccion op;
    CatalogoVehiculo auto_temp;
    int pos = 0, encontrado = 0;

    printf("\n--- PROCESAR OPERACIÓN DE VENTA ---\n");
    printf("Ingrese la Cédula del Cliente Comprador: ");
    leerCadena(op.id_comprador, 15);
    printf("Ingrese el Código del Vehículo a adquirir: ");
    op.id_vehiculo = validarFloatRango(1, 99999);

    FILE *f_veh = fopen("vehiculos.dat", "rb+");
    if (f_veh == NULL) return;

    while (fread(&auto_temp, sizeof(CatalogoVehiculo), 1, f_veh)) {
        if (auto_temp.id_item == op.id_vehiculo) {
            if (auto_temp.estado_stock == 0) {
                printf("Error: Este vehículo ya fue vendido.\n");
                fclose(f_veh);
                return;
            }
            encontrado = 1;
            op.total_operacion = auto_temp.costo_unidad; 
            break;
        }
        pos = ftell(f_veh);
    }

    if (!encontrado) {
        printf("Error: Código de vehículo no existe.\n");
        fclose(f_veh);
        return;
    }

    auto_temp.estado_stock = 0; 
    fseek(f_veh, pos, SEEK_SET);
    fwrite(&auto_temp, sizeof(CatalogoVehiculo), 1, f_veh);
    fclose(f_veh);

    FILE *f_ven = fopen("ventas.dat", "ab+");
    if (f_ven == NULL) return;
    fwrite(&op, sizeof(RegistroTransaccion), 1, f_ven);
    fclose(f_ven);

    printf("\n¡Venta registrada exitosamente! Vehículo asignado y retirado del stock.\n");
}

void listarTransacciones() {
    RegistroTransaccion op;
    FILE *f = fopen("ventas.dat", "rb");
    if (f == NULL) {
        printf("No existen transacciones en el histórico.\n");
        return;
    }
    printf("\nCLIENTE COMPRADOR\tCOD. AUTO\tMONTO PAGADO\n");
    printf("------------------------------------------------------------\n");
    while (fread(&op, sizeof(RegistroTransaccion), 1, f)) {
        printf("%-15s\t\t%d\t\t$%-10.2f\n", op.id_comprador, op.id_vehiculo, op.total_operacion);
    }
    fclose(f);
}

void leerCadena(char *cadena, int n) {
    int len;
    fgets(cadena, n, stdin);
    len = strlen(cadena) - 1;
    if (cadena[len] == '\n') {
        cadena[len] = '\0';
    }
}

float validarFloatRango(float a, float b) {
    int aux;
    float n;
    do {
        aux = scanf("%f", &n);
        while ((getchar()) != '\n');
        if (aux != 1 || n < a || n > b) {
            printf("Error: valor ingresado incorrecto\n");
            printf(">> ");
        }
    } while (aux != 1 || n < a || n > b);
    return n;
}