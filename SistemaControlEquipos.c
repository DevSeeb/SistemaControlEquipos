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

void registrarequipo(){

    int codigo;
    int valido;
    float precio;

    equipos = realloc(equipos, (totalequipos + 1) * sizeof(struct Equipo));

    if(equipos == NULL){

        printf("\nError de memoria.\n");
        return;
    }

    printf("\n***---REGISTRAR EQUIPO---***\n");

    do{

        printf("Ingrese el codigo del equipo: ");
        valido = scanf("%d", &codigo);

        while(getchar() != '\n');

        if(valido != 1){

            printf("Solo se permiten numeros.\n");
            codigo = -1;
        }

        else if(codigo <= 0){

            printf("El codigo debe ser mayor que 0.\n");
        }

        else if(buscarequipo(codigo) != -1){

            printf("Ese codigo ya existe.\n");
            codigo = -1;
        }

    }while(codigo <= 0);

    equipos[totalequipos].codigo = codigo;

    do{

        printf("Ingrese el nombre del equipo: ");
        fgets(equipos[totalequipos].nombre, sizeof(equipos[totalequipos].nombre), stdin);

        equipos[totalequipos].nombre[strcspn(equipos[totalequipos].nombre, "\n")] = '\0';

        if(strlen(equipos[totalequipos].nombre) == 0){

            printf("El nombre no puede estar vacio.\n");
        }

    }while(strlen(equipos[totalequipos].nombre) == 0);

    do{

        printf("Ingrese la marca del equipo: ");
        fgets(equipos[totalequipos].marca, sizeof(equipos[totalequipos].marca), stdin);

        equipos[totalequipos].marca[strcspn(equipos[totalequipos].marca, "\n")] = '\0';

        if(strlen(equipos[totalequipos].marca) == 0){

            printf("La marca no puede estar vacia.\n");
        }

    }while(strlen(equipos[totalequipos].marca) == 0);

    do{

        printf("Ingrese el precio del equipo Q.: ");
        valido = scanf("%f", &precio);

        while(getchar() != '\n');

        if(valido != 1){

            printf("Solo se permiten numeros.\n");
            precio = -1;
        }

        else if(precio <= 0){

            printf("El precio debe ser mayor que 0.\n");
        }

    }while(precio <= 0);

    equipos[totalequipos].precio = precio;

    do{

        printf("Ingrese el estado del equipo: ");
        fgets(equipos[totalequipos].estado, sizeof(equipos[totalequipos].estado), stdin);

        equipos[totalequipos].estado[strcspn(equipos[totalequipos].estado, "\n")] = '\0';

        if(strlen(equipos[totalequipos].estado) == 0){

            printf("El estado no puede estar vacio.\n");
        }

    }while(strlen(equipos[totalequipos].estado) == 0);

    do{

        printf("Ingrese el responsable asignado del equipo: ");
        fgets(equipos[totalequipos].responsable, sizeof(equipos[totalequipos].responsable), stdin);

        equipos[totalequipos].responsable[strcspn(equipos[totalequipos].responsable, "\n")] = '\0';

        if(strlen(equipos[totalequipos].responsable) == 0){

            printf("El responsable no puede estar vacio.\n");
        }

    }while(strlen(equipos[totalequipos].responsable) == 0);

    totalequipos++;

    guardararchivo();

    printf("\nEquipo registrado correctamente.\n");
}

void mostrarequipos(){

    if(totalequipos == 0){

        printf("\nNo hay equipos registrados.\n");
        return;
    }

    printf("\n***---EQUIPOS REGISTRADOS---***\n");

    for(int i = 0; i < totalequipos; i++){

        printf("\nEquipo #%d\n", i + 1);

        printf("Codigo: %d\n", equipos[i].codigo);

        printf("Nombre: %s\n", equipos[i].nombre);

        printf("Marca: %s\n", equipos[i].marca);

        printf("Precio: Q%.2f\n", equipos[i].precio);

        printf("Estado: %s\n", equipos[i].estado);

        printf("Responsable: %s\n", equipos[i].responsable);
    }
}

void buscarequipocodigo(){

    int codigo;
    int posicion;
    int valido;

    printf("\nIngrese el codigo del equipo a buscar: ");

    valido = scanf("%d", &codigo);

    while(getchar() != '\n');

    if(valido != 1){

        printf("\nSolo se permiten numeros.\n");
        return;
    }

    posicion = buscarequipo(codigo);

    if(posicion == -1){

        printf("\nEquipo no encontrado.\n");
        return;
    }

    printf("\n***---EQUIPO ENCONTRADO---***\n");

    printf("Codigo: %d\n", equipos[posicion].codigo);

    printf("Nombre: %s\n", equipos[posicion].nombre);

    printf("Marca: %s\n", equipos[posicion].marca);

    printf("Precio: Q%.2f\n", equipos[posicion].precio);

    printf("Estado: %s\n", equipos[posicion].estado);

    printf("Responsable: %s\n", equipos[posicion].responsable);
}

void modificarequipo(){

    int codigo;
    int posicion;
    int valido;
    float precio;

    printf("\nIngrese el codigo del equipo que desea modificar: ");

    valido = scanf("%d", &codigo);

    while(getchar() != '\n');

    if(valido != 1){

        printf("\nSolo se permiten numeros.\n");
        return;
    }

    posicion = buscarequipo(codigo);

    if(posicion == -1){

        printf("\nEquipo no encontrado.\n");
        return;
    }

    printf("\n***---MODIFICAR EQUIPO---***\n");

    do{

        printf("Ingrese el nuevo nombre del equipo: ");
        fgets(equipos[posicion].nombre, sizeof(equipos[posicion].nombre), stdin);

        equipos[posicion].nombre[strcspn(equipos[posicion].nombre, "\n")] = '\0';

        if(strlen(equipos[posicion].nombre) == 0){

            printf("El nombre no puede estar vacio.\n");
        }

    }while(strlen(equipos[posicion].nombre) == 0);

    do{

        printf("Ingrese la nueva marca del equipo: ");
        fgets(equipos[posicion].marca, sizeof(equipos[posicion].marca), stdin);

        equipos[posicion].marca[strcspn(equipos[posicion].marca, "\n")] = '\0';

        if(strlen(equipos[posicion].marca) == 0){

            printf("La marca no puede estar vacia.\n");
        }

    }while(strlen(equipos[posicion].marca) == 0);

    do{

        printf("Ingrese el nuevo precio del equipo Q.: ");
        valido = scanf("%f", &precio);

        while(getchar() != '\n');

        if(valido != 1){

            printf("Solo se permiten numeros.\n");
            precio = -1;
        }

        else if(precio <= 0){

            printf("El precio debe ser mayor que 0.\n");
        }

    }while(precio <= 0);

    equipos[posicion].precio = precio;

    do{

        printf("Ingrese el nuevo estado del equipo: ");
        fgets(equipos[posicion].estado, sizeof(equipos[posicion].estado), stdin);

        equipos[posicion].estado[strcspn(equipos[posicion].estado, "\n")] = '\0';

        if(strlen(equipos[posicion].estado) == 0){

            printf("El estado no puede estar vacio.\n");
        }

    }while(strlen(equipos[posicion].estado) == 0);

    do{

        printf("Ingrese el nuevo responsable asignado: ");
        fgets(equipos[posicion].responsable, sizeof(equipos[posicion].responsable), stdin);

        equipos[posicion].responsable[strcspn(equipos[posicion].responsable, "\n")] = '\0';

        if(strlen(equipos[posicion].responsable) == 0){

            printf("El responsable no puede estar vacio.\n");
        }

    }while(strlen(equipos[posicion].responsable) == 0);

    guardararchivo();

    printf("\nEquipo modificado correctamente.\n");
}

void eliminarequipo(){

    int codigo;
    int posicion;
    int valido;

    printf("\nIngrese el codigo del equipo que desea eliminar: ");

    valido = scanf("%d", &codigo);

    while(getchar() != '\n');

    if(valido != 1){

        printf("\nSolo se permiten numeros.\n");
        return;
    }

    posicion = buscarequipo(codigo);

    if(posicion == -1){

        printf("\nEquipo no encontrado.\n");
        return;
    }

    for(int i = posicion; i < totalequipos - 1; i++){

        equipos[i] = equipos[i + 1];
    }

    totalequipos--;

    equipos = realloc(equipos, totalequipos * sizeof(struct Equipo));

    guardararchivo();

    printf("\nEquipo eliminado correctamente.\n");
}

int buscarequipo(int codigo){

    for(int i = 0; i < totalequipos; i++){

        if(equipos[i].codigo == codigo){

            return i;
        }
    }

    return -1;
}

void guardararchivo(){

    FILE *archivo;

    archivo = fopen("equipos.txt", "w");

    if(archivo == NULL){

        printf("\nError al guardar el archivo.\n");
        return;
    }

    for(int i = 0; i < totalequipos; i++){

        fprintf(archivo, "%d|%s|%s|%.2f|%s|%s\n",
                equipos[i].codigo,
                equipos[i].nombre,
                equipos[i].marca,
                equipos[i].precio,
                equipos[i].estado,
                equipos[i].responsable);
    }

    fclose(archivo);
}

void cargararchivo(){

    FILE *archivo;

    archivo = fopen("equipos.txt", "r");

    if(archivo == NULL){

        return;
    }

    struct Equipo temporal;

    while(fscanf(archivo,
                 "%d|%49[^|]|%49[^|]|%f|%29[^|]|%49[^\n]\n",
                 &temporal.codigo,
                 temporal.nombre,
                 temporal.marca,
                 &temporal.precio,
                 temporal.estado,
                 temporal.responsable) == 6){

        equipos = realloc(equipos, (totalequipos + 1) * sizeof(struct Equipo));

        if(equipos == NULL){

            fclose(archivo);
            return;
        }

        equipos[totalequipos] = temporal;

        totalequipos++;
    }

    fclose(archivo);
}