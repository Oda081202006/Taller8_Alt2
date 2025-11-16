#include <stdio.h>

#define MAX 5
#define LARGO 40

int leerEnteroPositivo(char mensaje[]) {
    int x;
    do {
        printf("%s", mensaje);
        scanf("%d", &x);
        if (x < 0)
            printf("Error: no se permiten valores negativos.\n");
    } while (x < 0);
    return x;
}

float leerFloatPositivo(char mensaje[]) {
    float x;
    do {
        printf("%s", mensaje);
        scanf("%f", &x);
        if (x < 0)
            printf("Error: no se permiten valores negativos.\n");
    } while (x < 0);
    return x;
}

int leerPosicion() {
    int pos;
    printf("Ingrese la posicion (0 a 4): ");
    scanf("%d", &pos);

    if (pos < 0 || pos >= MAX) {
        printf("Error: posicion fuera de rango. Solo se permiten valores entre 0 y 4.\n");
        return -1; 
    }
    return pos;
}

void ingresarProducto(char nombres[][LARGO], float horas[], int recursos[], int cantidad[], int activo[], int pos) {
    printf("\n--- INGRESANDO PRODUCTO EN POSICION %d ---\n", pos);

    printf("Nombre: ");
    scanf(" %39[^\n]", nombres[pos]);

    horas[pos] = leerFloatPositivo("Horas por unidad: ");
    recursos[pos] = leerEnteroPositivo("Recursos por unidad: ");
    cantidad[pos] = leerEnteroPositivo("Cantidad pedida: ");

    activo[pos] = 1;
    printf("Producto registrado correctamente.\n");
}

void editarProducto(char nombres[][LARGO], float horas[], int recursos[], int cantidad[], int activo[], int pos) {
    if (activo[pos] == 0) {
        printf("Error: no existe un producto activo en esa posicion.\n");
        return;
    }

    printf("\n--- EDITANDO PRODUCTO EN POSICION %d ---\n", pos);

    printf("Nuevo nombre: ");
    scanf(" %39[^\n]", nombres[pos]);

    horas[pos] = leerFloatPositivo("Nuevas horas por unidad: ");
    recursos[pos] = leerEnteroPositivo("Nuevos recursos por unidad: ");
    cantidad[pos] = leerEnteroPositivo("Nueva cantidad pedida: ");

    printf("Producto actualizado correctamente.\n");
}

void eliminarProducto(int activo[], int pos) {
    if (activo[pos] == 0) {
        printf("Error: en esa posicion no hay producto para eliminar.\n");
        return;
    }

    activo[pos] = 0;
    printf("Producto eliminado correctamente.\n");
}

float totalHoras(float horas[], int cantidad[], int activo[]) {
    float total = 0;
    for (int i = 0; i < MAX; i++)
        if (activo[i] == 1)
            total += horas[i] * cantidad[i];
    return total;
}

int totalRecursos(int recursos[], int cantidad[], int activo[]) {
    int total = 0;
    for (int i = 0; i < MAX; i++)
        if (activo[i] == 1)
            total += recursos[i] * cantidad[i];
    return total;
}

void mostrarResumen(char nombres[][LARGO], float horas[], int recursos[], int cantidad[], int activo[]) {
    printf("\n====== RESUMEN DE PRODUCCION ======\n");
    printf("%-5s %-20s %-8s %-8s %-8s %-10s %-10s\n",
           "Pos", "Producto", "H/U", "R/U", "Cant", "H.Tot", "R.Tot");

    for (int i = 0; i < MAX; i++) {
        if (activo[i] == 1) {
            float hTot = horas[i] * cantidad[i];
            int rTot = recursos[i] * cantidad[i];

            printf("%-5d %-20s %-8.2f %-8d %-8d %-10.2f %-10d\n",
                   i, nombres[i], horas[i], recursos[i], cantidad[i], hTot, rTot);
        }
    }

    printf("---------------------------------------------\n");
    printf("Total horas necesarias: %.2f\n", totalHoras(horas, cantidad, activo));
    printf("Total recursos necesarios: %d\n", totalRecursos(recursos, cantidad, activo));
}

void verificarCapacidad(float horas[], int recursos[], int cantidad[], int activo[]) {
    float hNec = totalHoras(horas, cantidad, activo);
    int rNec = totalRecursos(recursos, cantidad, activo);

    printf("\nHoras necesarias: %.2f\n", hNec);
    printf("Recursos necesarios: %d\n", rNec);

    float hDisp = leerFloatPositivo("Ingrese las horas disponibles: ");
    int rDisp = leerEnteroPositivo("Ingrese los recursos disponibles: ");

    printf("\n--- RESULTADO ---\n");
    if (hNec <= hDisp && rNec <= rDisp) {
        printf("La fabrica SI puede cumplir con la demanda.\n");
    } else {
        printf("La fabrica NO puede cumplir con la demanda.\n");

        if (hNec > hDisp)
            printf("- Faltan %.2f horas de produccion.\n", hNec - hDisp);

        if (rNec > rDisp)
            printf("- Faltan %d recursos.\n", rNec - rDisp);
    }
}

int main() {
    char nombres[MAX][LARGO];
    float horas[MAX];
    int recursos[MAX], cantidad[MAX], activo[MAX] = {0};

    int opcion, pos;

    do {
        printf("\n======== MENU PRINCIPAL ========\n");
        printf("1) Ingresar producto (seleccionando posicion)\n");
        printf("2) Editar producto\n");
        printf("3) Eliminar producto\n");
        printf("4) Mostrar resumen\n");
        printf("5) Verificar capacidad\n");
        printf("0) Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {

        case 1:
            pos = leerPosicion();
            if (pos != -1)
                ingresarProducto(nombres, horas, recursos, cantidad, activo, pos);
            break;

        case 2:
            pos = leerPosicion();
            if (pos != -1)
                editarProducto(nombres, horas, recursos, cantidad, activo, pos);
            break;

        case 3:
            pos = leerPosicion();
            if (pos != -1)
                eliminarProducto(activo, pos);
            break;

        case 4:
            mostrarResumen(nombres, horas, recursos, cantidad, activo);
            break;

        case 5:
            verificarCapacidad(horas, recursos, cantidad, activo);
            break;

        case 0:
            printf("Saliendo del sistema...\n");
            break;

        default:
            printf("Error: opcion no valida.\n");
        }

    } while (opcion != 0);

    return 0;
}
