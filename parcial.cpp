
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include <errno.h>
#include <ctype.h>
#include <math.h>

struct vuelo{
    char NombredeVuelo[30];
    int FrecuenciadeRadio;
    int Distancia;
};

int leerLinea(const char *mensaje, char *texto, int capacidad){
    while(1){
        printf("%s", mensaje);

        if(fgets(texto, capacidad, stdin) == NULL){
            return 0;
        }

        char *salto = strchr(texto, '\n');

        if(salto != NULL){
            *salto = '\0';
            return 1;
        }

        int c = getchar();

        if(c == '\n' || c == EOF){
            return 1;
        }

        while((c = getchar()) != '\n' && c != EOF){}

        printf("Entrada demasiado larga. Intente nuevamente.\n");
    }
}

int finValido(const char *fin){
    while(isspace((unsigned char)*fin)){
        fin++;
    }

    return *fin == '\0';
}

int leerEntero(const char *mensaje, int minimo, int maximo, int *valor){
    char texto[128];

    while(leerLinea(mensaje, texto, sizeof(texto))){
        char *fin;
        errno = 0;
        long numero = strtol(texto, &fin, 10);

        if(fin != texto && errno == 0 && finValido(fin) &&
           numero >= minimo && numero <= maximo){

            *valor = (int)numero;
            return 1;
        }

        printf("Ingrese un numero entero entre %d y %d.\n", minimo, maximo);
    }

    return 0;
}

int leerReal(const char *mensaje, double minimo, double maximo, double *valor){
    char texto[128];

    while(leerLinea(mensaje, texto, sizeof(texto))){
        char *fin;
        errno = 0;
        double numero = strtod(texto, &fin);

        if(fin != texto && errno == 0 && finValido(fin) &&
           isfinite(numero) && numero >= minimo && numero <= maximo){

            *valor = numero;
            return 1;
        }

        printf("Numero fuera de rango o incorrecto.\n");
    }

    return 0;
}

int leerNombre(const char *mensaje, char *nombre){
    char texto[128];

    while(leerLinea(mensaje, texto, sizeof(texto))){
        if(strlen(texto) <= 29 &&
           texto[strspn(texto, " \t\r\v\f")] != '\0'){

            strcpy(nombre, texto);
            return 1;
        }

        printf("Ingrese un nombre de 1 a 29 caracteres, no vacio.\n");
    }

    return 0;
}

int cargarVuelo(struct vuelo *v){

    return leerNombre("\nIngrese nombre del vuelo: ", v->NombredeVuelo) &&
           leerEntero("Frecuencia de Radio: ", 1, INT_MAX, &v->FrecuenciadeRadio) &&
           leerEntero("Distancia en km: ", 0, INT_MAX, &v->Distancia);
}

void mostrar(struct vuelo *v, int cont){

    double frecuencia, porcentaje;
    double minimo, maximo;
    int encontrados = 0;

    do{
        if(!leerReal("\nIngrese la frecuencia de radio: ", 0, INT_MAX, &frecuencia)){
            return;
        }

        if(frecuencia == 0){
            printf("La frecuencia debe ser mayor a cero.\n");
        }

    }while(frecuencia == 0);

    if(!leerReal("Ingrese el porcentaje de tolerancia: ", 0, 100, &porcentaje)){
        return;
    }

    minimo = frecuencia - (frecuencia * porcentaje / 100);
    maximo = frecuencia + (frecuencia * porcentaje / 100);

    printf("\n----- VUELOS ENCONTRADOS -----\n");

    for(int i = 0; i < cont; i++){

        if((*(v+i)).FrecuenciadeRadio >= minimo &&
           (*(v+i)).FrecuenciadeRadio <= maximo){

            printf("\nNombre: %s\n", (*(v+i)).NombredeVuelo);
            printf("Frecuencia: %d\n", (*(v+i)).FrecuenciadeRadio);
            printf("Distancia: %d km\n", (*(v+i)).Distancia);
            printf("-----------------------------\n");

            encontrados++;
        }
    }

    if(encontrados == 0){
        printf("\nNo se encontraron vuelos en ese rango.\n");
    }
}

void buscarNombre(struct vuelo *v, int cont){

    char nombre[30];
    int encontrados = 0;

    if(!leerNombre("\nIngrese el nombre o parte del nombre del vuelo: ", nombre)){
        return;
    }

    printf("\n----- VUELOS ENCONTRADOS -----\n");

    for(int i = 0; i < cont; i++){

        if(strstr((v+i)->NombredeVuelo, nombre) != NULL){

            printf("\nNombre: %s\n", (v+i)->NombredeVuelo);
            printf("Frecuencia: %d\n", (v+i)->FrecuenciadeRadio);
            printf("Distancia: %d km\n", (v+i)->Distancia);
            printf("-----------------------------\n");

            encontrados++;
        }
    }

    if(encontrados == 0){
        printf("\nNo se encontraron vuelos.\n");
    }
}

int main(){

    struct vuelo *v = NULL;
    int cont = 0;
    int opcion = 1;
    int n = 0;

    do{

        printf("\n---------- MENU ------------\n");
        printf("1. Ingresar vuelo\n");
        printf("2. Buscar vuelos por frecuencia de radio\n");
        printf("3. Buscar vuelos por nombre\n");
        printf("0. Salir\n");

        if(!leerEntero("Opcion: ", 0, 3, &opcion)){
            break;
        }

        switch(opcion){

            case 1: {

                if(!leerEntero("\nCantidad de vuelos a ingresar: ", 1, INT_MAX, &n)){
                    opcion = 0;
                    break;
                }

                if(n > INT_MAX - cont ||
                   (size_t)(cont+n) > SIZE_MAX / sizeof(struct vuelo)){

                    printf("\nCantidad de vuelos demasiado grande.\n");
                    break;
                }

                struct vuelo *aux;

                if(v == NULL){
                    aux = (struct vuelo*) malloc(n * sizeof(struct vuelo));
                }else{
                    aux = (struct vuelo*) realloc(v, (cont+n) * sizeof(struct vuelo));
                }

                if(aux == NULL){
                    printf("\nError al asignar memoria.\n");
                    break;
                }

                v = aux;

                for(int i = 0; i < n; i++){

                    if(!cargarVuelo(v+cont)){
                        opcion = 0;
                        break;
                    }

                    cont++;
                }

                break;
            }

            case 2:

                if(cont == 0){
                    printf("\nNo hay vuelos cargados en el sistema\n");
                }else{
                    mostrar(v, cont);
                }

                break;

            case 3:

                if(cont == 0){
                    printf("\nNo hay vuelos cargados en el sistema\n");
                }else{
                    buscarNombre(v, cont);
                }

                break;

            case 4:
                break;
        }

    }while(opcion);

    free(v);
    v = NULL;

    printf("\nPrograma finalizado.\n");

    return 0;
}
