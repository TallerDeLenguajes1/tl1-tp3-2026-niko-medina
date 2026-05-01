#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char *TiposProductos[] = {"Galletas","Snack","Cigarrillos","Caramelos","Bebidas"};

typedef struct {
    int ProductoID; //Numerado en ciclo iterativo
    int Cantidad; // entre 1 y 10
    char *TipoProducto; // Algún valor del arreglo TiposProductos
    float PrecioUnitario; // entre 10 - 100
} Producto;

typedef struct {
    int ClienteID; // Numerado en el ciclo iterativo
    char *NombreCliente; // Ingresado por usuario
    int CantidadProductosAPedir; // (aleatorio entre 1 y 5)
    Producto *Productos //El tamaño de este arreglo depende de la variable
    // “CantidadProductosAPedir”
} Cliente;

void crearClientes(Cliente*, int);
void crearProductos(Cliente*, int*);
void mostrarListaClientes(Cliente*, int);
void mostrarProductos(Producto * prod, int cant);
float calcularCosto(Producto*);
void liberarMemoria(Cliente*, int);

int main(){
    srand(time(NULL));

    int cant_clientes;
    printf("Ingrese el numero de clientes (1-5):");
    scanf("%d", &cant_clientes);
    int c;
    while ((c = getchar()) != '\n' && c != EOF); 

    Cliente * listaClientes = malloc(cant_clientes * sizeof(Cliente));
    crearClientes(listaClientes, cant_clientes); 

    mostrarListaClientes(listaClientes, cant_clientes);

    liberarMemoria(listaClientes, cant_clientes);
    return 0;
}

void crearClientes(Cliente* listaClientes, int cant_clientes){
    char * Buff;
    char * nombre;
    int id = 1000;
    int id_prod = 100;
    for(int i = 0; i < cant_clientes; i++){ 
        printf("Nombre del cliente %d:", i+1);
        Buff = (char *) malloc(100*sizeof(char));
        fgets(Buff, 100, stdin);
        Buff[strcspn(Buff, "\n")] = '\0';
        listaClientes[i].NombreCliente = (char *) malloc((strlen(Buff)+1)*sizeof(char));
        strcpy(listaClientes[i].NombreCliente,Buff);
        listaClientes[i].ClienteID = id;
        listaClientes[i].CantidadProductosAPedir = (rand() % 5) + 1;
        listaClientes[i].Productos = malloc(listaClientes[i].CantidadProductosAPedir *sizeof(Producto));
        crearProductos(&listaClientes[i], &id_prod);
        free(Buff);
        id++;
    }
}

void mostrarListaClientes(Cliente* Lista, int cant){
    printf("Lista de Clientes:\n");
    for(int i = 0; i < cant; i++){
        printf("%d - ", Lista[i].ClienteID);
        puts(Lista[i].NombreCliente);
        printf("Cantidad de productos: %d\n", Lista[i].CantidadProductosAPedir);
        mostrarProductos(Lista[i].Productos, Lista[i].CantidadProductosAPedir);
    }
}

void crearProductos(Cliente * nuevo, int * id_prod){
    for(int j = 0; j < nuevo->CantidadProductosAPedir; j++){
        nuevo->Productos[j].ProductoID = *id_prod;
        nuevo->Productos[j].Cantidad = (rand() % 10) + 1;
        nuevo->Productos[j].PrecioUnitario = (rand() % 100) + 10;
        int tipo = (rand() % 5);
        nuevo->Productos[j].TipoProducto = malloc(15* sizeof(char));
        strcpy(nuevo->Productos[j].TipoProducto, TiposProductos[tipo]);
        (*id_prod)++;
    }
}

void mostrarProductos(Producto * prod, int cant){
    float total = 0;
    printf("ID |Precio Unitario|Cantidad|Costo  |Tipo de Producto\n");
    for(int i = 0; i < cant; i++){
        float costo = calcularCosto(&prod[i]);
        total += costo;
        printf("%d|$%.2f         |%d       |$%.2f|%s\n",
            prod[i].ProductoID,
            prod[i].PrecioUnitario,
            prod[i].Cantidad,
            costo,
            prod[i].TipoProducto  
        );
    }
    printf("Costo total: $%.2f\n", total);
}

float calcularCosto(Producto* producto){
    return(producto->Cantidad * producto->PrecioUnitario);
}

void liberarMemoria(Cliente * listaClientes, int cant_clientes){
    for(int i = 0; i < cant_clientes; i++){
        free(listaClientes[i].NombreCliente);
        for(int j = 0; j < listaClientes[i].CantidadProductosAPedir; j++){
            free(listaClientes[i].Productos[j].TipoProducto);
        }
        free(listaClientes[i].Productos);
    }
    free(listaClientes);
}

