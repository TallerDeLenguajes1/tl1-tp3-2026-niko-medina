#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void cargarPersonas(char **, int);
void MostrarPersonas(char ** nombres, int cant);
void BuscarNombrePorId(int posicion, char** nombres, int);
int BuscarNombre(char* palabra, char** nombres, int);

int main()
{
    int cantPersonas;
    char **nombres;

    printf("Ingrese la cantidad de personas:");
    scanf("%d", &cantPersonas);
    getchar();

    nombres = malloc(cantPersonas * sizeof(char*));
    cargarPersonas(nombres, cantPersonas); 
    MostrarPersonas(nombres, cantPersonas);   

    int opcion;
    int id;
    char palabra[20];

    printf("Menu principal\n");
    printf("0. Salir\n");
    printf("1. Buscar por ID\n");
    printf("2. Buscar por nombre\n");
    scanf("%d", &opcion);
    getchar();

    switch(opcion){
        case 0:
            printf("Saliendo del menu\n");
            break;
        case 1:
            printf("1. Buscar por ID\n");
            printf("Ingrese un ID:\n");
            scanf("%d", &id);
            BuscarNombrePorId(id, nombres, cantPersonas); 
            break;
        case 2: 
            printf("2. Buscar por nombre\n");
            printf("Ingrese un nombre:");
            fgets(palabra, 20, stdin);
            palabra[strcspn(palabra, "\n")] = 0;
            int id = BuscarNombre(palabra, nombres, cantPersonas);
            if(id == -1){
                printf("No se encontro ninguna coincidencia\n");
            } else {
                printf("Primer nombre encontrado: ");
                puts(nombres[id]);
            }
            break;
        default:
            printf("Ingrese una opcion valida (1 o 2) o 0 para salir del menu\n");
    }        

    for(int i = 0; i < cantPersonas; i++){
        free(nombres[i]);
    }

    return 0;
}

void cargarPersonas(char ** nombres, int cantPersonas){
    char* Buff;
    Buff = (char *) malloc(100 * sizeof(char));
    int numLetras;

    for(int i = 0; i < cantPersonas; i++){
        printf("\nIngrese el nombre %d:", i);
        fgets(Buff, 100, stdin);
        Buff[strcspn(Buff, "\n")] = 0;
        numLetras = strlen(Buff) + 1;
        nombres[i] = malloc(numLetras * sizeof(char));
        strcpy(nombres[i], Buff);    
    }
    free(Buff);     
}


void MostrarPersonas(char ** nombres, int cant){
    printf("Nombres ingresados:\n");
    for(int i = 0; i < cant; i++){
        puts(nombres[i]);
    }
}

void BuscarNombrePorId(int posicion, char** nombres, int cant){
    if(posicion > cant || posicion < 0){
        printf("No se encontro el ID buscado");
    } else {
        puts(nombres[posicion]);
    }
}

int BuscarNombre(char* palabra, char** nombres, int cant){
    int encontrado = 0;
    for(int i = 0; i < cant; i++){
        if(strstr(nombres[i], palabra) != NULL){
           encontrado = 1;
           return(i); 
        } 
    }
    if(!encontrado){
        return(-1);
    }
}