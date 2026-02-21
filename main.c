#include <stdio.h>
#define N 4
#define USAR_CASO_PREDEFINIDO 1  // Cambiar a 0 para entrada manual del usuario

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

    // PASO 2: Leer los datos de la matriz desde el usuario o usar caso predefinido
    #if USAR_CASO_PREDEFINIDO
        // Caso predefinido: Primer ejemplo 4x4 del documento de ejemplos
        matrizDeCoeficientes[0][0] = 1.0;  matrizDeCoeficientes[0][1] = 2.0;  matrizDeCoeficientes[0][2] = 3.0;  matrizDeCoeficientes[0][3] = 4.0;
        matrizDeCoeficientes[1][0] = 2.0;  matrizDeCoeficientes[1][1] = 1.0;  matrizDeCoeficientes[1][2] = 2.0;  matrizDeCoeficientes[1][3] = 3.0;
        matrizDeCoeficientes[2][0] = 3.0;  matrizDeCoeficientes[2][1] = 2.0;  matrizDeCoeficientes[2][2] = 1.0;  matrizDeCoeficientes[2][3] = 2.0;
        matrizDeCoeficientes[3][0] = 4.0;  matrizDeCoeficientes[3][1] = 3.0;  matrizDeCoeficientes[3][2] = 2.0;  matrizDeCoeficientes[3][3] = 1.0;
    #else
        LeerMatriz(matrizDeCoeficientes);
    #endif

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

// SUB-RUTINA
// Busca el elemento con mayor valor escalado en la columna actual (desde la fila actual hacia abajo)
// y lo coloca en la posición del pivote mediante intercambio de filas.
//
// El "valor escalado" es el cociente entre el valor absoluto del elemento y el factor de escala de su fila.
// Esto permite comparar elementos de filas con magnitudes diferentes de forma equitativa.
//
// ¿CÓMO FUNCIONA EL PIVOTAJE PARCIAL ESCALADO?
// En cada iteración, buscamos el elemento más grande (en términos relativos a su fila)
// en la columna actual, desde la fila actual hacia abajo.
//
// Para comparar dos elementos de forma justa:
//   - Elemento en Fila 1: 0.001, Factor de escala de Fila 1: 0.003 → Razón = 0.001 / 0.003 ≈ 0.33
//   - Elemento en Fila 2: 100,   Factor de escala de Fila 2: 300   → Razón = 100 / 300 ≈ 0.33
//
// Aunque los valores absolutos son muy diferentes, sus razones son iguales.
// El pivotaje escalado compara estas razones, no los valores absolutos.
//
// Recibe: matrizDeCoeficientes (matriz que será modificada)
//         factoresDeEscala (vector con los factores de escala)
//         filaPivote (fila donde está el pivote)
//         columnaPivote (columna donde está el pivote)
// Devuelve: Nada (modifica la matriz directamente)

void PromoverFilaConMaximoValorEscalado(float matriz[N][N], float factoresDeEscala[N], int filaPivote, int columnaPivote) {
    int ultimaFila = N - 1;
    
    // Inicializar la búsqueda del máximo valor escalado
    int filaDelMaximo = filaPivote;
    
    // Calcular el valor escalado del elemento en la posición del pivote
    // Valor escalado = |elemento| / factor de escala
    float valorEscaladoMaximo = Absoluto(matriz[filaPivote][columnaPivote]) / factoresDeEscala[filaPivote];

    // Recorrer todas las filas debajo de la fila del pivote
    for (int fila = filaPivote + 1; fila <= ultimaFila; fila++) {
        
        // Calcular el valor escalado del elemento en la columna actual
        float valorEscaladoActual = Absoluto(matriz[fila][columnaPivote]) / factoresDeEscala[fila];
        
        // Comparar el valor escalado actual con el máximo encontrado hasta ahora
        if (valorEscaladoActual > valorEscaladoMaximo) {
            valorEscaladoMaximo = valorEscaladoActual;
            filaDelMaximo = fila;
        }
    }

    // Si la fila con el valor escalado máximo no es la fila del pivote, intercambiarlas
    // Esto asegura que el elemento de mayor valor escalado esté en la posición del pivote
    if (filaDelMaximo != filaPivote) {
        IntercambiarFilas(matriz, filaPivote, filaDelMaximo);
        
        // IMPORTANTE: También intercambiar los factores de escala correspondientes
        // Los factores de escala están asociados a las filas, así que deben moverse con ellas
        float factorTemporal = factoresDeEscala[filaPivote];
        factoresDeEscala[filaPivote] = factoresDeEscala[filaDelMaximo];
        factoresDeEscala[filaDelMaximo] = factorTemporal;
    }
    
    // Validación temprana: verificar que el pivote no sea cero
    // Si después de promover la mejor fila el pivote sigue siendo cero,
    // la matriz es singular y no puede ser reducida
    float elementoPivote = matriz[filaPivote][columnaPivote];
    if (elementoPivote == 0) {
        printf("Error: El pivote es cero. Matriz singular. No se puede continuar.\n");
    }
}

// SUB-RUTINA
// Realiza operaciones de fila para hacer cero todos los elementos debajo del pivote.
// Recibe: matrizDeCoeficientes (matriz que será modificada)
//         filaPivote (fila donde está el pivote)
//         columnaPivote (columna donde está el pivote)
// Devuelve: Nada (modifica la matriz directamente)

void HacerCerosLosElementosBajoElPivote(float matriz[N][N], int filaPivote, int columnaPivote) {
    int ultimaFila = N - 1;
    int ultimaColumna = N - 1;
    
    // Recorrer todas las filas debajo del pivote
    for (int filaAModificar = filaPivote + 1; filaAModificar <= ultimaFila; filaAModificar++) {

        // Obtener el elemento pivote y el elemento a eliminar
        float elementoPivote = matriz[filaPivote][columnaPivote];
        float elementoBajoPivote = matriz[filaAModificar][columnaPivote];
        
        // Verificar que el pivote no sea cero
        if (elementoPivote == 0) {
            printf("Error: El pivote es cero. Matriz singular.\n");
            return;
        }

        // Calcular el factor de multiplicación
        // Este factor determina cuántas veces debemos restar la fila del pivote
        // para hacer cero el elemento en la columna actual
        float factorDeMultiplicacion = elementoBajoPivote / elementoPivote;

        // Aplicar la operación a toda la fila
        // Fila_Actual = Fila_Actual - (Factor × Fila_Pivote)
        for (int columna = columnaPivote; columna <= ultimaColumna; columna++) {
            
            float valorDeFilaPivote = matriz[filaPivote][columna];
            float valorDeFilaAModificar = matriz[filaAModificar][columna];

            matriz[filaAModificar][columna] = 
                valorDeFilaAModificar - (factorDeMultiplicacion * valorDeFilaPivote);
        }
    }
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
