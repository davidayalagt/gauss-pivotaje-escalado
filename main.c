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
