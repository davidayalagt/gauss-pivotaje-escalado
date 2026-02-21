#include <stdio.h>
#define N 4

void InicializarMatriz(float matriz[N][N]);
void LeerMatriz(float matriz[N][N]);
void CalcularFactoresDeEscala(float matriz[N][N], float factoresDeEscala[N]);
void CalcularMatrizTriangularSuperior(float matriz[N][N], float factoresDeEscala[N]);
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

    // PASO 4: Calcular la matriz triangular superior
    CalcularMatrizTriangularSuperior(matrizDeCoeficientes, factoresDeEscala);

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

// SUB-RUTINA
// Calcula el factor de escala para cada fila.
// El factor de escala es el valor absoluto máximo en esa fila.
// Esto se utiliza para normalizar las filas antes de comparar elementos para el pivotaje.
//
// ¿POR QUÉ NECESITAMOS FACTORES DE ESCALA?
// Considere dos filas:
//   Fila 1: [ 0.001,  0.002,  0.003 ]  → Factor de escala = 0.003
//   Fila 2: [ 100,    200,    300   ]  → Factor de escala = 300
//
// Sin escalado, el elemento 100 de la Fila 2 parecería mucho más grande que 0.001 de la Fila 1,
// aunque en términos relativos a sus propias filas, ambos elementos tienen la misma magnitud.
// El escalado nos permite comparar elementos de forma más justa, considerando la magnitud
// relativa de cada fila.
//
// Recibe: matrizDeCoeficientes (matriz)
//         factoresDeEscala (vector que almacenará los factores de escala)
// Devuelve: Nada (modifica el vector de factores de escala)

void CalcularFactoresDeEscala(float matriz[N][N], float factoresDeEscala[N]) {
    // Recorrer cada fila de la matriz
    for (int fila = 0; fila < N; fila++) {
        
        // Inicializar el factor de escala con el primer elemento de la fila
        factoresDeEscala[fila] = Absoluto(matriz[fila][0]);
        
        // Buscar el valor absoluto máximo en la fila
        for (int columna = 1; columna < N; columna++) {
            
            float valorAbsoluto = Absoluto(matriz[fila][columna]);
            
            // Si encontramos un valor mayor, actualizamos el factor de escala
            if (valorAbsoluto > factoresDeEscala[fila]) {
                factoresDeEscala[fila] = valorAbsoluto;
            }
        }
        
        // Validación: verificar que el factor de escala no sea cero
        // Si una fila es completamente cero, la matriz es singular
        if (factoresDeEscala[fila] == 0) {
            printf("Error: Fila %d es completamente cero. Matriz singular.\n", fila);
            return;
        }
    }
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
// Transforma la matriz en una matriz triangular superior mediante operaciones de fila.
// Utiliza pivotaje parcial escalado para mejorar la estabilidad numérica.
//
// Recibe: matrizDeCoeficientes (matriz que será modificada in-place)
//         factoresDeEscala (vector con los factores de escala de cada fila)
// Devuelve: Nada (modifica la matriz directamente)

void CalcularMatrizTriangularSuperior(float matriz[N][N], float factoresDeEscala[N]) {
    // Definir el último índice de filas y columnas para mayor claridad semántica.
    int ultimaFila = N - 1;
    int ultimaColumna = N - 1;
    
    // El bucle principal itera sobre las columnas que usaremos como pivote.
    // La variable 'columnaPivote' representa la columna que estamos procesando.
    // Procesamos desde la columna 0 hasta ultimaColumna - 1,
    // porque la última columna no necesita ser eliminada.
    
    for (int columnaPivote = 0; columnaPivote < ultimaColumna; columnaPivote++) {

        // En cada iteración, estamos en la posición diagonal de la matriz.
        int filaPivote = columnaPivote;
        
        // PASO 1: Promover la fila con el máximo valor escalado a la posición del pivote
        PromoverFilaConMaximoValorEscalado(matriz, factoresDeEscala, filaPivote, columnaPivote);
        
        // PASO 2: Hacer ceros en todos los elementos debajo del pivote
        HacerCerosLosElementosBajoElPivote(matriz, filaPivote, columnaPivote);
    }
}
