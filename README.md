# Regresión Lineal con LAPACK

## Descripción
Este proyecto resuelve sistemas de ecuaciones lineales y realiza regresión lineal utilizando la biblioteca LAPACK en C++. El archivo principal es `main.cpp`.

### Resumen de funcionalidades
- Calcula la solución de sistemas de ecuaciones lineales de la forma $X \beta = y$ usando LAPACK (función `LAPACKE_dgesv`).
- Implementa el método de regresión lineal por mínimos cuadrados, resolviendo $\beta = (X^T X)^{-1} X^T y$.
- Muestra los coeficientes obtenidos y verifica los resultados sustituyéndolos en las ecuaciones originales.
- Incluye ejemplos con diferentes tamaños de sistemas para ilustrar el uso de la función.

## Pasos para compilar y ejecutar

1. **Compilar el programa:**
   Desde la carpeta `LinearRegressionLAPACK/` ejecutar:
   ```
   g++ -o main main.cpp -llapacke -llapack -lblas -lm
   ```

2. **Ejecutar el programa:**
   ```
   ./main
   ```
