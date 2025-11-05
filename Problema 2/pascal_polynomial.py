import time
import math


def generar_pascal(n):
    """Genera el triángulo de Pascal hasta la fila n"""
    T = []
    for i in range(n + 1):
        fila = [1] * (i + 1)
        if i >= 2:
            for j in range(1, i):
                fila[j] = T[i - 1][j - 1] + T[i - 1][j]
        T.append(fila)
    return T


def main():
    print("=== CÁLCULO DEL POLINOMIO (x+1)^n ===")

    # Entrada de n
    try:
        n = int(input("Ingrese n (entero >= 0): "))
        if n < 0:
            print("Error: n debe ser un entero no negativo")
            return
    except ValueError:
        print("Error: n debe ser un número entero")
        return

    # Entrada de x
    try:
        x = float(input("Ingrese valor de x (real): "))
    except ValueError:
        print("Error: x debe ser un número real")
        return

    # Generar triángulo de Pascal
    print(f"\nGenerando triángulo de Pascal para n={n}...")
    T = generar_pascal(n)

    # Mostrar coeficientes
    print("\n--- COEFICIENTES DEL POLINOMIO ---")
    coeficientes = [T[n][i] for i in range(n + 1)]
    print(f"Coeficientes para (x+1)^{n}: {coeficientes}")

    # Mostrar polinomio en forma legible
    print("\n--- FORMA DEL POLINOMIO ---")
    print(f"P(x) = (x+1)^{n} = ", end="")
    primer_termino = True
    for i in range(n + 1):
        coef = T[n][i]
        exp = n - i

        if coef == 0:
            continue

        if not primer_termino and coef > 0:
            print(" + ", end="")
        elif coef < 0:
            print(" - ", end="")

        if abs(coef) != 1 or exp == 0:
            if not primer_termino:
                print(abs(coef), end="")
            else:
                print(coef, end="")

        if exp > 0:
            if abs(coef) != 1 or primer_termino:
                print("*", end="")
            print("x", end="")
            if exp > 1:
                print(f"^{exp}", end="")
        primer_termino = False
    print()

    # Cálculo paso a paso
    print("\n--- CÁLCULO PASO A PASO ---")
    print(f"Calculando f({x}) = ({x}+1)^{n}:")

    resultado = 0.0
    for i in range(n + 1):
        coef = T[n][i]
        exp = n - i
        potencia = math.pow(x, exp) if exp > 0 else 1.0
        termino = coef * potencia

        print(f"\nPaso {i + 1}:")
        print(f"  Coeficiente: C({n},{i}) = {coef}")
        print(f"  Potencia: {x}^{exp} = {potencia:.6f}")
        print(f"  Término: {coef} * {potencia:.6f} = {termino:.6f}")

        resultado += termino
        print(f"  Suma acumulada: {resultado:.6f}")

    # Resultado final
    print("\n--- RESULTADO FINAL ---")
    print(f"f({x}) = ({x}+1)^{n} = {resultado:.10f}")

    # Verificación con cálculo directo
    verificacion = math.pow(x + 1, n)
    print(f"Verificación: ({x}+1)^{n} = {verificacion:.10f}")
    print(f"Diferencia: {abs(resultado - verificacion):.10f}")


def medir_tiempo_n100():
    """Función especial para medir tiempo con n=100"""
    print("\n" + "=" * 50)
    print("MEDICIÓN DE TIEMPO PARA n=100")
    print("=" * 50)

    n = 100
    x = 2.0  # Valor de prueba

    # Medir tiempo de generación de Pascal
    inicio_pascal = time.time()
    T = generar_pascal(n)
    fin_pascal = time.time()
    tiempo_pascal = fin_pascal - inicio_pascal

    # Medir tiempo de cálculo del polinomio
    inicio_calculo = time.time()
    resultado = 0.0
    for i in range(n + 1):
        coef = T[n][i]
        exp = n - i
        potencia = math.pow(x, exp) if exp > 0 else 1.0
        resultado += coef * potencia
    fin_calculo = time.time()
    tiempo_calculo = fin_calculo - inicio_calculo

    # Calcular con método directo para verificación
    inicio_directo = time.time()
    resultado_directo = math.pow(x + 1, n)
    fin_directo = time.time()
    tiempo_directo = fin_directo - inicio_directo

    print(f"n = {n}, x = {x}")
    print(f"Tiempo generación Pascal: {tiempo_pascal:.6f} segundos")
    print(f"Tiempo cálculo polinomio: {tiempo_calculo:.6f} segundos")
    print(f"Tiempo cálculo directo: {tiempo_directo:.6f} segundos")
    print(f"Resultado con polinomio: {resultado:.10f}")
    print(f"Resultado directo: {resultado_directo:.10f}")
    print(f"Diferencia: {abs(resultado - resultado_directo):.10e}")

    # Guardar resultados en archivo
    with open("resultados_python.txt", "w", encoding="utf-8") as archivo:
        archivo.write("RESULTADOS EJECUCIÓN PYTHON - n=100\n")
        archivo.write("=" * 50 + "\n")
        archivo.write(f"n = {n}\n")
        archivo.write(f"x = {x}\n")
        archivo.write(f"Tiempo generación Pascal: {tiempo_pascal:.6f} segundos\n")
        archivo.write(f"Tiempo cálculo polinomio: {tiempo_calculo:.6f} segundos\n")
        archivo.write(f"Tiempo cálculo directo: {tiempo_directo:.6f} segundos\n")
        archivo.write(f"Resultado con polinomio: {resultado:.15f}\n")
        archivo.write(f"Resultado directo: {resultado_directo:.15f}\n")
        archivo.write(f"Diferencia: {abs(resultado - resultado_directo):.15e}\n")

        # Escribir primeros y últimos coeficientes (porque son muchos)
        archivo.write("\nCoeficientes (primeros 10 y últimos 10):\n")
        coeficientes = [T[n][i] for i in range(n + 1)]
        archivo.write(f"Primeros 10: {coeficientes[:10]}\n")
        archivo.write(f"Últimos 10: {coeficientes[-10:]}\n")

    print(" ")
    print("Resultados guardados en 'resultados_python.txt'")


if __name__ == "__main__":
    # Ejecutar el programa normal
    main()

    # Preguntar si quiere medir tiempo para n=100
    respuesta = input("\n¿Desea medir el tiempo para n=100? (s/n): ")
    if respuesta.lower() in ["s", "si", "sí", "y", "yes"]:
        medir_tiempo_n100()
