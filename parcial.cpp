#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct vuelo{
	char NombredeVuelo[30];
	int FrecuenciadeRadio;
	int Distancia;
};


void mostrar(struct vuelo *v, int rango, int cont){
	
	
	printf("\n Ingrese el rango de distancia : ");
	scanf("%d",&rango);
	printf("\n----------VUELOS ENCONTRADOS EN EL RANGO-----------\n");
	for(int i=0;i<cont;i++){
		if((*(v+i)).Distancia<=rango){
			printf("\nNombre: %s\n",(*(v+i)).NombredeVuelo);
			printf("\nFrecuencia: %d\n",(*(v+i)).FrecuenciadeRadio);
			printf("\nDistancia: %d\n",(*(v+i)).Distancia);
		}
		printf("\n--------------------------------------------\n");
		
	}
}




int main(int argc, char *argv[]){
	
struct vuelo *v;
int cont=0;

int opcion=1;
int n=0;
int rango=0;


do{
	printf("\n----------MENU------------\n");
	printf("\n1. Ingresar vuelo\n");
	printf("\n2. Ver vuelos por distancia (km)\n");
	printf("\n3. Modificar datos de vuelos\n");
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
		printf("\nIngrese nombre del vuelo: ");
		scanf("%s",(*(v+i)).NombredeVuelo);
		printf("\nFrecuencia de Radio: ");
		scanf("%d",&((*(v+i)).FrecuenciadeRadio));
		printf("\nDistancia en km: ");
		scanf("%d",&((*(v+i)).Distancia));
	}
	
	}else{
		printf("\n Cantidad de vuelos a ingresar: ");
		scanf("%d",&n);
		v=(struct vuelo*) realloc(v,(cont+n)*sizeof(struct vuelo));
		for(int i=0;i<n;i++){
			printf("\nIngrese nombre del vuelo: ");
			scanf("%s",(*(v+(cont+i))).NombredeVuelo);
			printf("\nFrecuencia de Radio: ");
			scanf("%d",&((*(v+(cont+i))).FrecuenciadeRadio));
			printf("\nDistancia en km: ");
			scanf("%d",&((*(v+(cont+i))).Distancia));
		}
		cont=cont+n;
	}
	break;
case 2:
	if(cont==0){
		
printf("\nNo hay vuelos cargados en el sistema\n");
	}else{
	mostrar(v,rango,cont);
	}
	break;
case 3:
	
	break;
case 4:
	break;
}
}while(opcion);



	return 0;
}

