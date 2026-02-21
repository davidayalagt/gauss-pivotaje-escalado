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
    float matrizDeCoeficientes[N][N];
    float factoresDeEscala[N];
    
    return 0;
}
