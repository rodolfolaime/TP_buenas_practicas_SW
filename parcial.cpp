#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct vuelo{
	char NombredeVuelo[30];
	int FrecuenciadeRadio;
	int Distancia;
};

void cargarVuelo(struct vuelo *v){

    printf("\nIngrese nombre del vuelo: ");
    scanf("%29s", v->NombredeVuelo);

    printf("\nFrecuencia de Radio: ");
    scanf("%d", &v->FrecuenciadeRadio);

    printf("\nDistancia en km: ");
    scanf("%d", &v->Distancia);
}



void mostrar(struct vuelo *v, int cont){

    double frecuencia, porcentaje;
    double minimo, maximo;
    int encontrados = 0;

    printf("\nIngrese la frecuencia de radio: ");
    scanf("%lf", &frecuencia);

    printf("\nIngrese el porcentaje de tolerancia: ");
    scanf("%lf", &porcentaje);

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

    printf("\nIngrese el nombre o parte del nombre del vuelo: ");
    scanf("%29s", nombre);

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


int main(int argc, char *argv[]){
	
struct vuelo *v;
int cont=0;

int opcion=1;
int n=0;



do{
	printf("\n----------MENU------------\n");
	printf("\n1. Ingresar vuelo\n");
	printf("\n2. Buscar vuelos por frecuencia de radio\n");
	printf("\n3. Buscar vuelos por nombre\n");
	printf("\n0. Salir\n");
	printf("\nOpcion: ");
	scanf("%d",&opcion);
	
	
 switch(opcion){

case 1:
    if(cont==0){
	printf("\n Cantidad de vuelos a ingresar: ");
	scanf("%d",&n);
	cont=cont+n;
	v=(struct vuelo*) malloc(n*sizeof(struct vuelo));
	for(int i=0;i<n;i++){
    cargarVuelo(v+i);
}
	
	}else{
		printf("\n Cantidad de vuelos a ingresar: ");
		scanf("%d",&n);
		v=(struct vuelo*) realloc(v,(cont+n)*sizeof(struct vuelo));
for(int i=0;i<n;i++){
    cargarVuelo(v+cont+i);
}
		cont=cont+n;
	}
	break;
case 2:
	if(cont==0){
		
printf("\nNo hay vuelos cargados en el sistema\n");
	}else{
	mostrar(v,cont);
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



	return 0;
}

