#include <iostream>
#include <vector>
#include <omp.h>

#define N 1000000    // Tamaño de los arreglos
#define chunk 1000   // Tamaño del bloque para schedule(static, chunk)
#define mostrar 10   // Cuántos elementos mostrar al imprimir

// Prototipo de la función que imprime los primeros elementos de un vector
void imprimeArreglo(const std::vector<float>& d);

int main() {
    // Mensaje inicial
    std::cout << "Sumando arreglos en paralelo\n";

    // Declaración de los vectores de tamaño N
    std::vector<float> a(N), b(N), c(N);

    // Variable de control (se reutiliza más abajo dentro de for)
    int i;

    // Inicialización secuencial de los vectores 'a' y 'b'
    for (int i = 0; i < N; ++i) {
        // a toma valores crecientes multiplicados por 10.0
        a[i] = i * 10;
        // b toma valores basados en i+3 multiplicados por 3.7
        b[i] = (i + 3) * 3.7;
    }

    // Número de iteraciones por bloque para la planificación estática
    int pedazos = chunk;

    // Región paralela: la suma elemento a elemento se realiza en paralelo
    // - shared(a,b,c,pedazos): estas variables son visibles por todos los hilos
    // - private(i): cada hilo tiene su propia variable 'i' para el bucle
    // - schedule(static, pedazos): divide las iteraciones en bloques de tamaño 'pedazos'
    #pragma omp parallel for \
    shared(a,b,c,pedazos) private(i) \
    schedule(static, pedazos)
    for (int i = 0; i < N; ++i) {
        // Operación independiente por índice: segura para paralelizar
        c[i] = a[i] + b[i];
    }

    // Imprimir una porción de los arreglos para verificar resultados
    imprimeArreglo(a);
    imprimeArreglo(b);
    imprimeArreglo(c);

    return 0;
}

// Función que imprime los primeros 'mostrar' elementos del vector 'd'
void imprimeArreglo(const std::vector<float>& d)
{
    for (int x = 0; x < mostrar; x++)
    {
        std::cout << d[x] << " - ";
    }
        
    std::cout << std::endl;
}
