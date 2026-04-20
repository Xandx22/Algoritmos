import random
import time

def _suma_max_izq(A: list[int], izq: int, mid: int) -> int:
    if izq > mid:                              # caso base: segmento vacío
        return float('-inf')

    # La suma que incluye A[mid] vs. lo que aporta extendernos un paso más
    resto = _suma_max_izq(A, izq, mid - 1)
    return max(A[mid], A[mid] + resto)


def _suma_max_der(A: list[int], mid1: int, der: int) -> int:
    if mid1 > der:                             # caso base: segmento vacío
        return float('-inf')

    resto = _suma_max_der(A, mid1 + 1, der)
    return max(A[mid1], A[mid1] + resto)

def max_cruce(A: list[int], izq: int, mid: int, der: int) -> int:
    mejor_izq = _suma_max_izq(A, izq, mid)          # mejor sufijo en A[izq..mid]
    mejor_der = _suma_max_der(A, mid + 1, der)       # mejor prefijo en A[mid+1..der]
    return mejor_izq + mejor_der

def max_subarray_dac(A: list[int], izq: int, der: int) -> int:

    if izq == der:
        return A[izq]

    mid = (izq + der) // 2

    suma_izq   = max_subarray_dac(A, izq,   mid)          # caso 1
    suma_der   = max_subarray_dac(A, mid+1, der)          # caso 2
    suma_cruce = max_cruce(A, izq, mid, der)              # caso 3

    return max(suma_izq, suma_der, suma_cruce)

def suma_maxima(A: list[int]) -> int:
    if not A:
        raise ValueError("El arreglo no puede estar vacío (n ≥ 1).")
    return max_subarray_dac(A, 0, len(A) - 1)

def _referencia_fuerza_bruta(A: list[int]) -> int:
    """O(n²) — sólo para verificar correctitud en pruebas pequeñas."""
    mejor = A[0]
    for i in range(len(A)):
        acum = 0
        for j in range(i, len(A)):
            acum += A[j]
            if acum > mejor:
                mejor = acum
    return mejor

def correr_pruebas() -> None:
    sep = "─" * 66

    casos_basicos = [
        ([-2, 1, -3, 4, -1, 2, 1, -5, 4],  6,  "Caso 1 — mezcla clásica"),
        ([-1, -2, -3, -4],                 -1,  "Caso 2 — todos negativos"),
        ([5, 4, -1, 7, 8],                 23,  "Caso 3 — todos positivos salvo uno"),
        ([1],                               1,  "Caso 4 — arreglo unitario"),
        ([2, -1, 2, 3, 4, -1],            10,  "Caso 5 — máximo al inicio"),
    ]

    print(sep)
    print("  PRUEBAS BÁSICAS OBLIGATORIAS")
    print(sep)
    todos_ok = True
    for A, esperado, etiqueta in casos_basicos:
        obtenido = suma_maxima(A)
        estado   = "✓ PASS" if obtenido == esperado else "✗ FAIL"
        if obtenido != esperado:
            todos_ok = False
        print(f"  {estado}  {etiqueta}")
        print(f"         A        = {A}")
        print(f"         Esperado = {esperado}  |  Obtenido = {obtenido}")
        print()

    print(sep)
    print(f"  Resultado básico: {'TODOS CORRECTOS ✓' if todos_ok else 'ALGÚN FALLO ✗'}")

    print(sep)
    print("  PRUEBAS DE ESCALA (verificadas contra fuerza bruta)")
    print(sep)

    random.seed(42)
    casos_escala = [
        (10,    "n = 10"),
        (100,   "n = 100"),
        (1_000, "n = 1 000"),
    ]

    for n, etiqueta in casos_escala:
        A = [random.randint(-10_000, 10_000) for _ in range(n)]
        ref      = _referencia_fuerza_bruta(A)
        obtenido = suma_maxima(A)
        estado   = "✓ PASS" if obtenido == ref else "✗ FAIL"
        print(f"  {estado}  {etiqueta}  →  suma máx = {obtenido}  (ref = {ref})")

    print(sep)
    print("  PRUEBA DE RENDIMIENTO  (n = 10 000)")
    print(sep)

    import sys
    sys.setrecursionlimit(300_000)   # necesario para la recursión en _suma_max_izq/_der

    n   = 10_000
    A   = [random.randint(-10_000, 10_000) for _ in range(n)]
    t0  = time.perf_counter()
    res = suma_maxima(A)
    t1  = time.perf_counter()
    print(f"  n = {n:,}  →  suma máx = {res}  |  tiempo = {(t1-t0)*1000:.1f} ms")

    print(sep)
    print("  CASOS EXTREMOS / BORDE")
    print(sep)

    extras = [
        ([0],                              0,   "Solo cero"),
        ([10_000] * 5,                50_000,   "Todos iguales al máximo"),
        ([-10_000] * 5,              -10_000,   "Todos iguales al mínimo"),
        ([0, 0, 0, 1, 0, 0],               1,   "Un pico de 1 entre ceros"),
        (list(range(-50, 51)),          1275,   "Range -50..50 (suma 1+…+50)"),
    ]

    for A, esperado, etiqueta in extras:
        obtenido = suma_maxima(A)
        ref      = _referencia_fuerza_bruta(A)
        estado   = "✓ PASS" if obtenido == esperado else "✗ FAIL"
        print(f"  {estado}  {etiqueta}  →  {obtenido}  (ref = {ref})")

    print(sep)

def imprimir_analisis() -> None:
    print("""
╔══════════════════════════════════════════════════════════════════════╗
║            ANÁLISIS DE COMPLEJIDAD                                   ║
╠══════════════════════════════════════════════════════════════════════╣
║                                                                      ║
║  Recurrencia de max_subarray_dac:                                    ║
║    T(1) = O(1)                                                       ║
║    T(n) = 2·T(n/2) + O(n)           max_cruce cuesta O(n)            ║
║                                                                      ║
║  Por el Teorema Maestro (caso 2):                                    ║
║    a=2, b=2, f(n)=O(n), log_b(a)=log_2(2)=1                          ║
║    f(n) = Θ(n^1)  ⟹  T(n) = Θ(n log n)                              ║
║                                                                      ║
║  ┌──────────────────────────────────────────────────────────────┐    ║
║  │  Complejidad temporal : Θ(n log n)                           │    ║
║  │  Complejidad espacial : O(log n)  (pila de recursión)        │    ║
║  └──────────────────────────────────────────────────────────────┘    ║
║                                                                      ║        
╚══════════════════════════════════════════════════════════════════════╝
""")
    
if __name__ == "__main__":
    imprimir_analisis()
    correr_pruebas()