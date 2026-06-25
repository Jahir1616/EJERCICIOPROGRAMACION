#ifndef FUNCIONES_H
#define FUNCIONES_H

typedef struct {
    char id_comprador[15];
    int id_vehiculo;
    float total_operacion;
} RegistroTransaccion;

typedef struct {
    int id_item;
    char marca_auto[30];
    char modelo_auto[30];
    char tipo_auto[20];       
    char condicion_auto[10];   
    int anio_fabricacion;
    float costo_unidad;
    int estado_stock;          
} CatalogoVehiculo;

typedef struct {
    char id_identificacion[15];
    char nombre_completo[50];
    int edad_usuario;
    char celular_contacto[15];
} Comprador;

// Prototipos de las funciones modulares
int menu();
void crearVehiculo(int pos);
void guardarVehiculo(CatalogoVehiculo *auto_nuevo, int pos);
int leerVehiculos(CatalogoVehiculo *inventario, int n);
void listarCatalogoCompleto();
int buscarVehiculoPorCodigo();
void editarVehiculo();

void crearComprador();
void listarCompradores();

void procesarNuevaVenta();
void listarTransacciones();
void filtrarPorPreferenciaCliente(); 

void leerCadena(char *cadena, int n);
float validarFloatRango(float a, float b);

#endif