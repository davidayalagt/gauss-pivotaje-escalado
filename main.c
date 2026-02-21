#include <stdio.h>
#define N 4

void InicializarMatriz(float matriz[N][N]);
void LeerMatriz(float matriz[N][N]);
void CalcularFactoresDeEscala(float matriz[N][N], float factoresDeEscala[N]);
void EliminacionGaussianaConPivoteoEscalado(float matriz[N][N], float factoresDeEscala[N]);
void PromoverFilaConMaximoValorEscalado(float matriz[N][N], float factoresDeEscala[N], int filaPivote, int columnaPivote);
void HacerCerosLosElementosBajoElPivote(float matriz[N][N], int filaPivote, int columnaPivote);
void IntercambiarFilas(float matriz[N][N], int fila1, int fila2);
float Absoluto(float valor);
void MostrarMatriz(float matriz[N][N], const char* mensaje);

int main() {
    // variables/declaraciones
    float matrizDeCoeficientes[N][N];
    float factoresDeEscala[N];

    // PASO 1: Inicializar la matriz con ceros
    InicializarMatriz(matrizDeCoeficientes);

    // PASO 2: Leer los datos de la matriz desde el usuario
    LeerMatriz(matrizDeCoeficientes);

    // Mostrar la matriz ingresada
    MostrarMatriz(matrizDeCoeficientes, "\nMatriz Ingresada:\n");

    // PASO 3: Calcular los factores de escala para cada fila
    CalcularFactoresDeEscala(matrizDeCoeficientes, factoresDeEscala);

    // PASO 4: Aplicar la eliminacion Gaussiana con pivotaje parcial escalado
    EliminacionGaussianaConPivoteoEscalado(matrizDeCoeficientes, factoresDeEscala);

    // Mostrar la matriz triangular superior resultante
    MostrarMatriz(matrizDeCoeficientes, "\nMatriz Triangular Superior:\n");

    return 0;
}

// SUB-RUTINA
// Inicializa todos los elementos de la matriz con el valor 0.
// Recibe: matriz (matriz que será inicializada)
// Devuelve: Nada (modifica la matriz directamente)

void InicializarMatriz(float matriz[N][N]) {
    // Recorrer cada fila de la matriz
    for (int fila = 0; fila < N; fila++) {
        // Recorrer cada columna de la fila actual
        for (int columna = 0; columna < N; columna++) {
            // Asignar el valor 0 a cada elemento
            matriz[fila][columna] = (float)0.0;
        }
    }
}

// SUB-RUTINA
// Lee los elementos de la matriz desde la entrada estándar.
// El usuario ingresa los valores de cada fila separados por espacios,
// y presiona Enter al final de cada fila.
// Recibe: matriz (matriz que será llenada con los datos del usuario)
// Devuelve: Nada (modifica la matriz directamente)

void LeerMatriz(float matriz[N][N]) {
    printf("Ingrese los valores de cada fila para la matriz de 4x4.\n\n");
    // Recorrer cada fila de la matriz
    for (int fila = 0; fila < N; fila++) {
        // Mostrar instrucción al usuario
        printf("Fila %d: ", fila);

        // Recorrer cada columna de la fila actual
        for (int columna = 0; columna < N; columna++) {
            // Leer el valor desde la entrada estándar
            scanf("%f", &matriz[fila][columna]);
        }
    }
    printf("\n");
}

// SUB-RUTINA AUXILIAR
// Retorna el valor absoluto de un número.
// Recibe: valor (número)
// Devuelve: Valor absoluto

float Absoluto(float valor) {
    if (valor < 0) {
        return -valor;
    } else {
        return valor;
    }
}

// SUB-RUTINA
// Muestra la matriz en la consola.
// Recibe: matriz (matriz a mostrar)
//         mensaje (mensaje descriptivo a mostrar antes de la matriz)
// Devuelve: Nada

void MostrarMatriz(float matriz[N][N], const char* mensaje) {
    printf("%s", mensaje);
    printf("============================\n\n");
    
    for (int fila = 0; fila < N; fila++) {
        for (int columna = 0; columna < N; columna++) {
            printf("%10.4f ", matriz[fila][columna]);
        }
        printf("\n");
    }
    
    printf("\n");
}

// SUB-RUTINA AUXILIAR
// Intercambia dos filas de la matriz.
// Recibe: matriz (matriz)
//         fila1, fila2 (filas a intercambiar)
// Devuelve: Nada (modifica la matriz directamente)

void IntercambiarFilas(float matriz[N][N], int fila1, int fila2) {
    int ultimaColumna = N - 1;
    
    for (int columna = 0; columna <= ultimaColumna; columna++) {
        // Guardar los valores de ambas filas en la columna actual
        float valorFila1 = matriz[fila1][columna];
        float valorFila2 = matriz[fila2][columna];
        
        // Realizar el intercambio explícito
        matriz[fila1][columna] = valorFila2;
        matriz[fila2][columna] = valorFila1;
    }
}
