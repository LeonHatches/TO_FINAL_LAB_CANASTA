# Trazabilidad inicial y plan de pruebas

R, A y F representan bolsas de arroz, botellas de aceite y paquetes de fideos. La plantilla estándar es (1, 1, 2). La capacidad es el mínimo de las tres divisiones enteras. Para cada producto el faltante es el máximo entre cero y la diferencia de unidades requeridas para la meta y las unidades en stock.

| Objetivo y requisito | Criterio de aceptación | Clases y funciones | Casos e indicador |
|---|---|---|---|
| OE1 · RF-01 Ingresar cantidades | Stock de 0 a 10⁹, receta de 1 a 10⁹ por producto. | Window, Controller, Scenario, parseQuantity | CP-04 y CP-07 · I3 |
| OE2 · RF-02 Calcular capacidad | Mostrar el mínimo entero y todos los productos que lo alcanzan. | calculate, Calculation, Window | CP-01 a CP-03 · I2 |
| OE2 · RF-03 Mostrar faltantes | Con meta de 0 a 10⁹, informar los tres faltantes. Sin meta, omitir vector. | Scenario, calculate, Window | CP-01, CP-05 y CP-06 · I2 |
| OE3 · RF-04 Validar | Mostrar el campo inválido y retirar el resultado previo. | Controller, Window, calculate | CP-04 y CP-07 · I3 |
| OE3 · RF-05 Importar stock, Lab 11 | Cambiar los tres valores juntos si el archivo es válido. Ante error preservar campos. | CsvInventoryAdapter, Controller | CP-08 a CP-10 · I3 |
| OE3 · RNF-01 Separar responsabilidades | Permitir pruebas del cálculo con Qt Core y Qt Test sin widgets. | canastas_model, canastas_ui | Modelo en CTest · I3 |
| OE4 · RNF-02 Evaluar localmente | Aplicación en una ventana, uso por teclado y sin conexión. | Window, Controller, CMake | Recorrido de interfaz · I1 e I2 |

| Caso | Datos simulados (stock, receta, meta) | Respuesta de referencia |
|---|---|---|
| CP-01 Demostración | (24,17,42), (1,1,2), 20 | 17, A, faltan (0,3,0). |
| CP-02 Stock cero | (24,0,42), (1,1,2), 20 | 0, A, faltan (0,20,0). |
| CP-03 Empate | (12,12,28), (1,1,2), 14 | 12, R y A, faltan (2,2,0). |
| CP-04 Inválido | (24,−1,42), (1,1,2), 20. Repetir con decimal, campo vacío o receta 0. | Mensaje de entrada inválida, foco correcto y resultado sin valor. |
| CP-05 Meta cubierta | (24,17,42), (1,1,2), 12 | 17, A, faltan (0,0,0). |
| CP-06 Sin meta o meta cero | (24,17,42), (1,1,2), vacío o 0 | 17, A, sin faltantes mostrados si está vacía y (0,0,0) al escribir 0. |
| CP-07 Límites | Stock 10⁹+1; luego (0,0,0), (10⁹,1,1), 10⁹. | Primero rechazo. Después 0, los tres limitantes, faltan (10¹⁸,10⁹,10⁹). |

**Procedimiento.** Ejecutar cada fila desde campos limpios. Luego probar recuperación, modificando una entrada de un caso válido para comprobar que desaparece el resultado anterior. Para reglas y casos límite, ejecutar Qt Test desde CTest. Comparar capacidad, lista de limitantes, presencia de faltantes y cantidades con la tabla. Capturar CP-01, CP-02 y CP-04. Conservar salida real de consola.
