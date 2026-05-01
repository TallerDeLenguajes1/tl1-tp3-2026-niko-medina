#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void MostrarPersonas(char ** nombres, int cant){
    for(int i = 0; i < cant; i++){
        puts(nombres[i]);
    }
}

void BuscarNombrePorId(int posicion, char** nombres){
    if(posicion > 4 || posicion < 0){
        printf("No se encontro el ID buscado");
    } else {
        puts(nombres[posicion]);
    }
}

int BuscarNombre(char* palabra, char** nombres){
    int encontrado = 0;
    for(int i = 0; i < 5; i++){
        if(strstr(nombres[i], palabra) != NULL){
           encontrado = 1;
           return(i); 
        } 
    }
    if(!encontrado){
        return(-1);
    }
}

int main()
{
    char* Buff;
    Buff = (char *) malloc(100 * sizeof(char));
    int numLetras;
    int cantPersonas;
    char **nombres;

    printf("Ingrese la cantidad de personas:");
    scanf("%d", &cantPersonas);
    getchar();

    nombres = malloc(cantPersonas * sizeof(char*));
    for(int i = 0; i < cantPersonas; i++){
        printf("\nIngrese el nombre %d:", i);
        fgets(Buff, 100, stdin);
        Buff[strcspn(Buff, "\n")] = 0;
        numLetras = strlen(Buff) + 1;
        nombres[i] = malloc(numLetras * sizeof(char));
        strcpy(nombres[i], Buff);    
    } 
    
    MostrarPersonas(nombres, cantPersonas);   

    int opcion;
    int id;
    char palabra[20];

    printf("Menu principal\n");
    printf("0. Salir\n");
    printf("1. Buscar por ID\n");
    printf("2. Buscar por nombre\n");
    scanf("%d", &opcion);

    switch(opcion){
        case 0:
            printf("Saliendo del menu\n");
            break;
        case 1:
            printf("1. Buscar por ID\n");
            printf("Ingrese un ID:\n");
            scanf("%d", &id);
            BuscarNombrePorId(id, nombres); 
            break;
        case 2: 
            printf("2. Buscar por nombre\n");
            printf("Ingrese un nombre:");
            fgets(palabra, 20, stdin);
            int id = BuscarNombre(palabra, nombres);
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
    free(Buff);

    return 0;
}