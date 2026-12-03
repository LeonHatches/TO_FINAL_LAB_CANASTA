# Reporte de pruebas y mediciones

## Verificación funcional

Compilación Release y ejecución local el 3 de diciembre de 2026 en Windows 11, Intel Core i5-12500H, 16 procesadores lógicos, GCC 15.2.0, Qt 6.12.1, CMake 4.5.1 y Ninja 1.13.2. CTest aprobó 4 de 4 suites. Los archivos de Qt Test identifican cada función y fila ejecutada. Las figuras se capturaron con Qt Test en la plataforma gráfica de Windows.

| Suite CTest | Evidencia ejecutada | Resultado |
| --- | --- | --- |
| Modelo | CP-01 a CP-07, CP-11, validación y aritmética de 64 bits. | Aprobada |
| Interfaz | Cálculo, cero, errores y recuperación de importación. | Aprobada |
| InventarioCsv | Reordenamiento, archivo o dispositivo inválido, codificación y tamaño. | Aprobada |
| EquivalenciaLotes | Lotes vacíos, unitarios, irregulares y mezclados con fallos. | Aprobada |

El primer intento registró un fallo de carga del ejecutable de lotes con el código 0xc0000139 al usar `std::async` en el entorno local. Se migró la ejecución a Qt Concurrent con un `QThreadPool` propio y el nuevo recorrido aprobó CTest y Qt Test. El log inicial está en `evidencias/ctest-intento-inicial.txt` y el resultado verificado en `evidencias/ctest.txt`.

## Concurrencia

Se registraron 45 pares válidos, 15 por tamaño y cuatro trabajadores. Hubo equivalencia en 45 de 45 pares. La tabla muestra medianas en milisegundos sobre el mismo equipo y lote. Un valor sec./par. superior a 1 indica una mediana paralela menor.

| Tamaño del lote | Secuencial, ms | Paralela, ms | Sec./par. |
| --- | --- | --- | --- |
| 16 | 0,0014 | 2,8136 | 0,0005× |
| 4 096 | 0,2502 | 3,1981 | 0,0782× |
| 131 072 | 8,6412 | 8,4253 | 1,0256× |

Las dos medianas de los lotes de 16 y 4 096 fueron menores en modo secuencial. En el lote de 131 072, la mediana paralela fue 0,2159 ms menor (2,5 % respecto de la mediana más alta). Los rangos para ese lote fueron 8,1659–9,4767 ms en el modo secuencial y 6,9115–11,1083 ms en el paralelo. La diferencia de medianas describe esta serie y puede cambiar al repetirla. Crear y sincronizar tareas pesa más al dividir un cálculo breve. Los tiempos se conservan en nanosegundos en los CSV originales para evitar pérdidas de precisión.

## Repetición independiente

Una segunda serie con el mismo binario comprobó otros 45 pares equivalentes. El modo secuencial volvió a tener menor mediana en los dos lotes pequeños. Para 131 072 escenarios, la mediana secuencial fue 8,6424 ms y la paralela 8,8336 ms. El orden se invirtió respecto de la primera serie. Las dos ejecuciones sustentan la ventaja secuencial en lotes pequeños y muestran que la pequeña diferencia observada en el lote mayor varía entre series. Los datos originales de la segunda serie se conservan en evidencias/repeticion/. La tabla anterior corresponde a la primera serie de la versión etiquetada.

## Evaluación manual y aplicación

La clave y las tarjetas equivalentes se fijaron antes de medir. El registro de participantes tiene cero filas observadas. [FALTA AGREGAR tiempos de la evaluación manual]. [FALTA AGREGAR respuestas cronometradas manuales y con la aplicación]. La exactitud técnica de los casos se verificó con Qt Test. Los indicadores de desempeño humano permanecen sin estimar.
