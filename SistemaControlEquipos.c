//Sistema Control Equipos 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Equipo{

    int codigo;
    char nombre[50];
    char marca[50];
    float precio;
    char estado[30];
    char responsable[50];
};

struct Equipo *equipos = NULL;

int totalequipos = 0;

void registrarequipo();
void mostrarequipos();
void buscarequipocodigo();
void modificarequipo();
void eliminarequipo();
void guardararchivo();
void cargararchivo();

int buscarequipo(int codigo);

int main(){

    int opcion;
    int valido;

    cargararchivo();

    do{

        printf("\n***---MENU PRINCIPAL---***\n");
        printf("1. Registrar equipo\n");
        printf("2. Mostrar equipos registrados\n");
        printf("3. Buscar equipo por codigo\n");
        printf("4. Modificar equipo\n");
        printf("5. Eliminar equipo\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");

        valido = scanf("%d", &opcion);

        while(getchar() != '\n');

        if(valido != 1){

            printf("\nSolo se permiten numeros.\n");
            opcion = 0;
        }

        switch(opcion){

            case 1:

                registrarequipo();
                break;

            case 2:

                mostrarequipos();
                break;

            case 3:

                buscarequipocodigo();
                break;

            case 4:

                modificarequipo();
                break;

            case 5:

                eliminarequipo();
                break;

            case 6:

                printf("\nPrograma finalizado.\n");
                break;

            default:

                printf("\nOpcion invalida.\n");
        }

    }while(opcion != 6);

    guardararchivo();

    free(equipos);

    return 0;
}