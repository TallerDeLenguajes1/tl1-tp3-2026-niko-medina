#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void MostrarPersonas(char** nombres){
    for(int i = 0; i < 5; i++){
        puts(nombres[i]);
    }
}

void BuscarNombrePorId(int posicion, char** nombres){
    if(posicion > 4){
        printf("No se encontro el valor buscado");
    } else {
        puts(nombres[posicion]);
    }
}

int BuscarNombre(char* palabra, char** nombres){
    int encontrado = 0;
    for(int i = 0; i < 5; i++){
        if(strstr(nombres[i], palabra) != NULL){
           puts(nombres[i]);
           encontrado = 1;
           return(i); 
        } 
    }
    if(!encontrado){
        printf("no encontrado");
        return(-1);
    }
}

int main()
{
    // El programa deberá pedir al usuario que ingrese 5 nombres de personas.
    char* Buff;
    Buff = (char *) malloc(50 * sizeof(char));
    int numLetras;
    int cantPersonas = 5;
    char *nombres[5];

    for(int i = 0; i < cantPersonas; i++){
        printf("\nIngrese un nombre el nombre %d:", i);
        gets(Buff);
        numLetras = strlen(Buff);
        nombres[i] = malloc(numLetras * sizeof(char));
        strcpy(nombres[i], Buff);    
    }

    MostrarPersonas(nombres);
    int encontrado = BuscarNombre("abc", nombres);

    for(int i = 0; i < cantPersonas; i++){
        free(nombres[i]);
    }

    free(Buff);
    return 0;
}