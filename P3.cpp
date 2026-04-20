#include <iostream>
#include <vector>
#include <algorithm>    // std::max
#include <limits>       // std::numeric_limits
#include <cassert>
#include <chrono>
#include <random>
#include <iomanip>
#include <string>

// Renombrando para usarlos mas facil
using Vec  = std::vector<int>;
using lld  = long long;
using Clock = std::chrono::high_resolution_clock;

constexpr lld NEG_INF = std::numeric_limits<lld>::min() / 2;


/**
 Calcula la mayor suma parcial acumulando desde 'mid' hacia la izquierda
 hasta 'izq', de forma RECURSIVA.
 
 parametro A    arreglo de enteros
 parametro izq  límite izquierdo
 parametro mid  índice de arranque (inclusivo)
 return     mejor suma de sufijo A[k..mid], con k ≥ izq
 */
lld sumaMaxIzq(const Vec& A, int izq, int mid)
{
    if (izq > mid)                  // caso base= segmento vacío
        return NEG_INF;

    lld resto = sumaMaxIzq(A, izq, mid - 1);
    return std::max((lld)A[mid], (lld)A[mid] + resto);
}

/**
 Calcula la mayor suma parcial acumulando desde 'mid1' hacia la derecha
 hasta 'der', de forma RECURSIVA.
 
 param A    arreglo de enteros
 param mid1 índice de arranque (inclusivo)
 param der  límite derecho
 return     mejor suma de prefijo A[mid1..k], con k ≤ der
 */
lld sumaMaxDer(const Vec& A, int mid1, int der)
{
    if (mid1 > der)                 // caso base: segmento vacío
        return NEG_INF;

    lld resto = sumaMaxDer(A, mid1 + 1, der);
    return std::max((lld)A[mid1], (lld)A[mid1] + resto);
}

/**
 Calcula la suma máxima de un subarreglo que CRUZA el punto medio.
 
 El subarreglo cruzante contiene al menos A[mid] y A[mid+1], y se puede
 extender libremente hacia izq y hacia der.
 
   suma_cruce = (mejor sufijo en A[izq..mid])
            + (mejor prefijo en A[mid+1..der])

 Ambas direcciones se calculan recursivamente.
 
 parametro A    arreglo de enteros
 parametro izq  límite izquierdo del segmento actual
 parametro mid  punto medio  ( floor((izq + der) / 2) )
 parametro der  límite derecho del segmento actual
 return     suma máxima del subarreglo que cruza mid
 */
lld maxCruce(const Vec& A, int izq, int mid, int der)
{
    lld mejorIzq = sumaMaxIzq(A, izq, mid);         // mejor sufijo en A[izq..mid]
    lld mejorDer = sumaMaxDer(A, mid + 1, der);     // mejor prefijo en A[mid+1..der]
    return mejorIzq + mejorDer;
}

/**
 Calcula la suma máxima de cualquier subarreglo contiguo NO vacío
 en A[izq..der] con el paradigma Divide y Vencerás.

 Recurrencia : T(n) = 2·T(n/2) + O(n)
 Temporal    : Θ(n log n)   (Teorema Maestro, caso 2)
 Espacial    : O(log n)     (pila de recursión)
 
 parametro A    arreglo de enteros
 parametro izq  límite izquierdo (inclusivo)
 parametro der  límite derecho   (inclusivo)
 return     suma máxima del subarreglo contiguo no vacío en A[izq..der]
 */
lld maxSubarrayDaC(const Vec& A, int izq, int der)
{
    if (izq == der)
        return A[izq];

    int mid = (izq + der) / 2;

    lld sumaIzq   = maxSubarrayDaC(A, izq,   mid);      // caso 1
    lld sumaDer   = maxSubarrayDaC(A, mid+1, der);      // caso 2
    lld sumaCruce = maxCruce(A, izq, mid, der);         // caso 3

    return std::max({sumaIzq, sumaDer, sumaCruce});
}

lld sumaMaxima(const Vec& A)
{
    if (A.empty())
        throw std::invalid_argument("El arreglo no puede estar vacío (n >= 1).");
    return maxSubarrayDaC(A, 0, (int)A.size() - 1);
}

lld fuerzaBruta(const Vec& A)
{
    lld mejor = A[0];
    for (int i = 0; i < (int)A.size(); ++i) {
        lld acum = 0;
        for (int j = i; j < (int)A.size(); ++j) {
            acum += A[j];
            mejor = std::max(mejor, acum);
        }
    }
    return mejor;
}

static const std::string SEP(66, '-');

void imprimirEncabezado(const std::string& titulo)
{
    std::cout << SEP << "\n  " << titulo << "\n" << SEP << "\n";
}

void verificar(const Vec& A, lld esperado, const std::string& etiqueta)
{
    lld obtenido = sumaMaxima(A);
    bool ok = (obtenido == esperado);
    std::cout << "  " << (ok ? "[PASS]" : "[FAIL]") << "  " << etiqueta << "\n"
              << "         Esperado = " << esperado
              << "  |  Obtenido = "    << obtenido << "\n\n";
}

void verificarConRef(const Vec& A, const std::string& etiqueta)
{
    lld ref      = fuerzaBruta(A);
    lld obtenido = sumaMaxima(A);
    bool ok = (obtenido == ref);
    std::cout << "  " << (ok ? "[PASS]" : "[FAIL]") << "  " << etiqueta
              << "  ->  " << obtenido << "  (ref = " << ref << ")\n";
}

void imprimirAnalisis()
{
    std::cout << R"(
+======================================================================+
|            ANÁLISIS DE COMPLEJIDAD                                   |
+======================================================================+
|                                                                      |
|  Recurrencia de maxSubarrayDaC:                                      |
|    T(1) = O(1)                                                       |
|    T(n) = 2·T(n/2) + O(n)        <- maxCruce cuesta O(n)             |
|                                                                      |
|  Por el Teorema Maestro (caso 2):                                    |
|    a=2, b=2, f(n)=O(n), log_b(a)=log2(2)=1                           |
|    f(n) = Theta(n^1)  =>  T(n) = Theta(n log n)                      |
|                                                                      |
|  +------------------------------------------------------------------+|
|  |  Complejidad temporal : Theta(n log n)                            |
|  |  Complejidad espacial : O(log n)  (pila de recursion)             |
|  +------------------------------------------------------------------+|
|                                                                      |
+======================================================================+
)" << "\n";
}

void correrPruebas()
{
    imprimirEncabezado("PRUEBAS BÁSICAS OBLIGATORIAS");

    verificar({-2, 1, -3, 4, -1, 2, 1, -5, 4},  6,  "Caso 1 — mezcla clasica");
    verificar({-1, -2, -3, -4},                 -1,  "Caso 2 — todos negativos");
    verificar({5, 4, -1, 7, 8},                 23,  "Caso 3 — todos positivos salvo uno");
    verificar({1},                               1,   "Caso 4 — arreglo unitario");
    verificar({2, -1, 2, 3, 4, -1},            10,   "Caso 5 — maximo al inicio");

    imprimirEncabezado("CASOS EXTREMOS / BORDE");

    verificar({0},                   0,      "Solo cero");
    verificar({10000,10000,10000,10000,10000}, 50000, "Todos al maximo");
    verificar({-10000,-10000,-10000},         -10000, "Todos al minimo");
    verificar({0, 0, 0, 1, 0, 0},   1,      "Un pico de 1 entre ceros");
    verificar({-5, 8, -3, 6, -2},   11,     "Pico central");
    verificar({3, -1, -1, -1, 3},   3,      "Extremos iguales");

    imprimirEncabezado("PRUEBAS DE ESCALA (verificadas contra fuerza bruta)");

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(-10000, 10000);

    for (int n : {10, 100, 1000}) {
        Vec A(n);
        std::generate(A.begin(), A.end(), [&]{ return dist(rng); });
        verificarConRef(A, "n = " + std::to_string(n));
    }
    std::cout << "\n";

    imprimirEncabezado("PRUEBA DE RENDIMIENTO  (n = 10 000)");

    {
        int n = 10000;
        Vec A(n);
        std::generate(A.begin(), A.end(), [&]{ return dist(rng); });

        auto t0  = Clock::now();
        lld  res = sumaMaxima(A);
        auto t1  = Clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

        std::cout << "  n = " << n
                  << "  ->  suma max = " << res
                  << "  |  tiempo = " << std::fixed << std::setprecision(2)
                  << ms << " ms\n\n";
    }

    imprimirEncabezado("PRUEBA DE RENDIMIENTO  (n = 100 000)");

    {
        int n = 100000;
        Vec A(n);
        std::generate(A.begin(), A.end(), [&]{ return dist(rng); });

        auto t0  = Clock::now();
        lld  res = sumaMaxima(A);
        auto t1  = Clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

        std::cout << "  n = " << n
                  << "  ->  suma max = " << res
                  << "  |  tiempo = " << std::fixed << std::setprecision(2)
                  << ms << " ms\n\n";
    }

    std::cout << SEP << "\n";
}

int main()
{
    imprimirAnalisis();
    correrPruebas();
    return 0;
}