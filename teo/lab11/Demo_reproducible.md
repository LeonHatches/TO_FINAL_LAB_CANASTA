# Demostración reproducible

## Entorno y archivos

Abra la ventana desde el ejecutable compilado según el README. Use `teo/lab11/datos/inventario-demo.csv` y `teo/lab11/datos/inventario-duplicado.csv`. Los inventarios son ficticios.

| Paso | Acción | Resultado de referencia |
|---|---|---|
| 1 | Abrir la app. Introducir stock 24, 17 y 42 y meta 20. Dejar receta 1, 1 y 2. | 17 canastas. Aceite limitante. Faltan tres botellas. |
| 2 | Cambiar aceite a 0 y calcular. | 0 canastas. Faltan 20 botellas. |
| 3 | Cambiar aceite a −1 y calcular. | Mensaje de rango, foco en aceite y resultado retirado. |
| 4 | Cargar inventario-demo.csv. Corroborar stock, receta y meta. Calcular. | Stock 24, 17 y 42. La receta y la meta se conservan. Aparece el resultado del paso 1. |
| 5 | Cargar inventario-duplicado.csv. | Mensaje de duplicado con número de fila. La ventana conserva los tres valores del inventario válido. |
| 6 | Probar stock (12,12,28) con meta 14; después meta 10. | 12 canastas, empate arroz y aceite y faltantes (2,2,0). Con meta 10 faltan cero unidades. |
| 7 | Ejecutar CTest y el script de medición del README. | Cuatro suites aprobadas y dos CSV con muestras y medianas del equipo utilizado. |

Las capturas de importación en `evidencias/` se obtuvieron mediante Qt Test invocando la misma operación del controlador que usa el diálogo. La selección en el diálogo puede demostrarse en el paso 4.
