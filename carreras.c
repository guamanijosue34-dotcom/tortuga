
#include <stdio.h>
#include <string.h>

#define MAX 5


char placas[MAX][20];
float tiempos[MAX];
int ocupado[MAX];
int tiempoIngresado[MAX];


void crearVehiculo() {
    int posicion;

    printf("\nIngrese la posicion de salida (0-4): ");

    if (scanf("%d", &posicion) != 1) {
        printf("Error: debe ingresar un numero entero.\n");
        while (getchar() != '\n');
        return;
    }

    if (posicion < 0 || posicion >= MAX) {
        printf("Error: posicion fuera del rango permitido.\n");
        return;
    }

    if (ocupado[posicion]) {
        printf("Error: esta posicion ya esta ocupada.\n");
        return;
    }

    printf("Ingrese la placa del vehiculo: ");
    scanf(" %19s", placas[posicion]);

    ocupado[posicion] = 1;
    tiempos[posicion] = 0;
    tiempoIngresado[posicion] = 0;

    printf("Vehiculo registrado correctamente.\n");
}


void mostrarVehiculos() {
    int i, encontrados = 0;

    printf("\n%-12s %-15s %-15s\n",
           "Posicion", "Placa", "Tiempo (seg)");

    for (i = 0; i < MAX; i++) {
        if (ocupado[i]) {
            encontrados = 1;

            printf("%-12d %-15s ", i, placas[i]);

            if (tiempoIngresado[i])
                printf("%.2f\n", tiempos[i]);
            else
                printf("Pendiente\n");
        }
    }

    if (!encontrados)
        printf("No hay vehiculos registrados.\n");
}


void ingresarTiempos() {
    int i, registrados = 0;
    float tiempo;

    for (i = 0; i < MAX; i++) {
        if (ocupado[i]) {
            registrados = 1;

            do {
                printf("Tiempo de llegada de %s (segundos): ",
                       placas[i]);

                if (scanf("%f", &tiempo) != 1) {
                    printf("Error: ingrese un valor numerico.\n");
                    while (getchar() != '\n');
                    tiempo = 0;
                    continue;
                }

                if (tiempo <= 0)
                    printf("Error: el tiempo debe ser mayor que cero.\n");

            } while (tiempo <= 0);

            tiempos[i] = tiempo;
            tiempoIngresado[i] = 1;
        }
    }

    if (!registrados)
        printf("No hay vehiculos registrados.\n");
    else
        printf("Tiempos registrados correctamente.\n");
}


void imprimirGanador() {
    int i, ganador = -1;

    for (i = 0; i < MAX; i++) {
        if (ocupado[i] && tiempoIngresado[i]) {
            if (ganador == -1 ||
                tiempos[i] < tiempos[ganador]) {
                ganador = i;
            }
        }
    }

    if (ganador == -1) {
        printf("\nNo hay tiempos registrados para determinar "
               "al ganador.\n");
        return;
    }

    printf("\n===== GANADOR DE LA CARRERA =====\n");
    printf("Placa: %s\n", placas[ganador]);
    printf("Posicion de salida: %d\n", ganador);
    printf("Tiempo: %.2f segundos\n", tiempos[ganador]);
}

int main() {
    int opcion;

    do {
        printf("\n===== CARRERA DE VEHICULOS =====\n");
        printf("1. Ingresar vehiculo\n");
        printf("2. Mostrar vehiculos\n");
        printf("3. Ingresar tiempos\n");
        printf("4. Mostrar ganador\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Error: ingrese una opcion numerica.\n");
            while (getchar() != '\n');
            opcion = 0;
            continue;
        }

        switch (opcion) {
            case 1:
                crearVehiculo();
                break;

            case 2:
                mostrarVehiculos();
                break;

            case 3:
                ingresarTiempos();
                break;

            case 4:
                imprimirGanador();
                break;

            case 5:
                printf("Saliendo del programa...\n");
                break;

            default:
                printf("Opcion no valida. Intente nuevamente.\n");
        }

    } while (opcion != 5);

    return 0;
}