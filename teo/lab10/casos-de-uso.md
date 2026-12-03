# Casos de uso priorizados

El voluntario opera la ventana. El coordinador de campaña fija la plantilla y la meta de la simulación. El evaluador prepara escenarios y coteja respuestas.

| Caso | Prioridad | Flujo y aceptación |
|---|---|---|
| CU-01 Calcular capacidad | Alta | Ingresar tres stocks y tres cantidades, seleccionar Calcular y ver el mínimo de los cocientes enteros y todos los limitantes. CP-01, CP-02, CP-03, CP-07. |
| CU-02 Consultar faltantes | Alta | Agregar una meta opcional y calcular. Si hay meta, mostrar un faltante para cada producto, incluidos ceros. CP-01, CP-05, CP-06. |
| CU-03 Corregir entradas | Alta | Rechazar datos en blanco requeridos, negativos, decimales, valores fuera del intervalo y requerimientos iguales a cero. Borrar el resultado anterior y dirigir el foco al campo. CP-04, CP-07. |
| CU-04 Importar inventario | Siguiente incremento | Elegir un CSV válido y completar el stock de los tres productos. Mostrar un error recuperable si el archivo es inválido. CP-08 a CP-10. |

La ventana muestra la unidad por producto. La navegación por teclado sigue el orden de entrada, con Alt+C para calcular. El stock queda vacío al abrir y la plantilla empieza en 1, 1 y 2. La meta en blanco representa ausencia. La meta escrita como 0 se evalúa y produce tres faltantes de 0.
