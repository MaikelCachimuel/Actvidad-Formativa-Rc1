#include <stdio.h>
#define MAX_PROD 5
#define MAX_NAME 40

void ingresarProducto(char n[][MAX_NAME], int d[], float t[], float r[], int *c);
void listarProductos (char n[][MAX_NAME], int d[], float t[], float r[], int  c);
void editarProducto  (char n[][MAX_NAME], int d[], float t[], float r[], int  c);
void eliminarProducto(char n[][MAX_NAME], int d[], float t[], float r[], int *c);
void calcularYVerificar(int d[], float t[], float r[], int c);

int main() {
    char  nombres[MAX_PROD][MAX_NAME];
    int   demanda[MAX_PROD];
    float tiempoU[MAX_PROD];
    float recursoU[MAX_PROD];

    int count = 0;
    int opcion;

    do {
        printf("\n--- MENU PRODUCCION ---\n");
        printf("1. Ingresar producto\n");
        printf("2. Listar productos\n");
        printf("3. Calcular tiempo/recursos y verificar demanda\n");
        printf("4. Editar producto (por numero)\n");
        printf("5. Eliminar producto (por numero)\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1: ingresarProducto(nombres, demanda, tiempoU, recursoU, &count); break;
            case 2: listarProductos(nombres, demanda, tiempoU, recursoU, count); break;
            case 3: calcularYVerificar(demanda, tiempoU, recursoU, count); break;
            case 4: editarProducto(nombres, demanda, tiempoU, recursoU, count); break;
            case 5: eliminarProducto(nombres, demanda, tiempoU, recursoU, &count); break;
            case 0: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida.\n");
        }

    } while (opcion != 0);

    return 0;
}

void ingresarProducto(char n[][MAX_NAME], int d[], float t[], float r[], int *c) {
    if (*c >= MAX_PROD) {
        printf("Ya se ingresaron %d productos.\n", MAX_PROD);
        return;
    }

    printf("\nProducto %d\n", *c + 1);
    printf("Nombre (sin espacios): ");
    scanf("%39s", n[*c]);

    printf("Demanda: ");
    scanf("%d", &d[*c]);

    printf("Tiempo por unidad (horas): ");
    scanf("%f", &t[*c]);

    printf("Recurso por unidad: ");
    scanf("%f", &r[*c]);

    (*c)++;
    printf("Producto agregado.\n");
}

void listarProductos(char n[][MAX_NAME], int d[], float t[], float r[], int c) {
    if (c == 0) {
        printf("No hay productos.\n");
        return;
    }

    printf("\n#  Producto            Demanda   Tiempo/U   Recurso/U\n");
    for (int i = 0; i < c; i++) {
        printf("%d  %-18s  %-8d  %-8.2f  %-8.2f\n",
               i + 1, n[i], d[i], t[i], r[i]);
    }
}
void editarProducto(char n[][MAX_NAME], int d[], float t[], float r[], int c) {
    if (c == 0) {
        printf("No hay productos para editar.\n");
        return;
    }

    int pos;
    listarProductos(n, d, t, r, c);

    printf("\nNumero del producto a editar: ");
    scanf("%d", &pos);
    pos--; 

    if (pos < 0 || pos >= c) {
        printf("Numero invalido.\n");
        return;
    }

    printf("Nuevo nombre (sin espacios): ");
    scanf("%39s", n[pos]);

    printf("Nueva demanda: ");
    scanf("%d", &d[pos]);

    printf("Nuevo tiempo por unidad: ");
    scanf("%f", &t[pos]);

    printf("Nuevo recurso por unidad: ");
    scanf("%f", &r[pos]);

    printf("Producto editado.\n");
}

void eliminarProducto(char n[][MAX_NAME], int d[], float t[], float r[], int *c) {
    if (*c == 0) {
        printf("No hay productos para eliminar.\n");
        return;
    }

    int pos;
    listarProductos(n, d, t, r, *c);

    printf("\nNumero del producto a eliminar: ");
    scanf("%d", &pos);
    pos--;

    if (pos < 0 || pos >= *c) {
        printf("Numero invalido.\n");
        return;
    }

    for (int i = pos; i < *c - 1; i++) {
        for (int j = 0; j < MAX_NAME; j++) {
            n[i][j] = n[i + 1][j];
        }
        d[i] = d[i + 1];
        t[i] = t[i + 1];
        r[i] = r[i + 1];
    }

    (*c)--;
    printf("Producto eliminado.\n");
}
void calcularYVerificar(int d[], float t[], float r[], int c) {
    if (c == 0) {
        printf("No hay productos para calcular.\n");
        return;
    }

    float tiempoDisponible, recursosDisponibles;
    printf("\nTiempo disponible total: ");
    scanf("%f", &tiempoDisponible);

    printf("Recursos disponibles totales: ");
    scanf("%f", &recursosDisponibles);

    float tiempoTotal = 0, recursosTotales = 0;

    for (int i = 0; i < c; i++) {
        tiempoTotal += d[i] * t[i];
        recursosTotales += d[i] * r[i];
    }

    printf("\nTiempo total requerido: %.2f\n", tiempoTotal);
    printf("Recursos totales requeridos: %.2f\n", recursosTotales);

    if (tiempoTotal <= tiempoDisponible && recursosTotales <= recursosDisponibles)
        printf("SI puede cumplir demanda.\n");
    else
        printf("NO puede cumplir demanda.\n");
}

