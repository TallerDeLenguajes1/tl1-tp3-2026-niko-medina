#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    // El programa deberá pedir al usuario que ingrese 5 nombres de personas.
    char* Buff;
    Buff = (char *) malloc(50 * sizeof(char));
    int numLetras;
    int cantPersonas = 5;
    char *nombres[5];

    for(int i = 0; i < cantPersonas; i++){
        printf("Nombre:");
        gets(Buff);
        numLetras = strlen(Buff);
        nombres[i] = malloc(numLetras * sizeof(char));
        strcpy(nombres[i], Buff);    
    }

    for(int i = 0; i < cantPersonas; i++){
        puts(nombres[i]);
        free(nombres[i]);
    }

    free(Buff);
    return 0;
}