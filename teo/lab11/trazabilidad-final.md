# Matriz final de trazabilidad

| Objetivo y requisito | Aceptación y componente | Casos o evidencia | Indicador y estado |
|---|---|---|---|
| OE1 · RF-01 Entradas enteras | Modelo limita stock y meta a 0–10⁹. TemplateBuilder entrega receta de 1–10⁹ por producto. | CP-04, CP-07 y CP-11. Modelo. | I3. Verificación técnica. |
| OE2 · RF-02 Capacidad y empate | calculate obtiene el mínimo y la lista de productos que lo alcanzan. | CP-01 a CP-03. Modelo e Interfaz. | I2. Claves definidas. |
| OE2 · RF-03 Faltantes | calculate obtiene las diferencias positivas por producto. Window ordena la presentación mediante lambda. | CP-01, CP-05, CP-06 y CP-07. Modelo e Interfaz. | I2. Verificación técnica. |
| OE3 · RF-04 Validación y corrección | Controller presenta el campo inválido y permite corregir. | CP-04, CP-07. Modelo e Interfaz. | I3. Verificación técnica. |
| OE3 · RF-05 Carga CSV | CsvInventoryAdapter acepta el inventario completo y preserva los campos al fallar. | CP-08 a CP-10. InventarioCsv e Interfaz. | I3. Verificación técnica. |
| OE3 · RNF-01 Diseño y pruebas | Qt Core y Widgets en objetivos CMake separados. | CTest. `canastas_model`, `canastas_ui`, `canastas_batch`. | Cuatro suites de aceptación. |
| OE4 · RNF-02 Evaluación de usuarios | Ventana local y comparación con la clave previa. | Protocolo, plan y CSV de usuarios. | I1 e I2. [FALTA AGREGAR tiempos de la evaluación manual]. |
| OE4 · RNF-03 Lotes reproducibles | Strategy ejecuta entradas idénticas y preserva el orden. | CP-12. EquivalenciaLotes, CSV y script CMake. | Equivalencia y medianas técnicas. |

| Código | Escenario adicional | Criterio esperado |
|---|---|---|
| CP-08 | CSV reordenado con valores 24, 17 y 42 y valores previos en la ventana. | Actualizar los stocks correctos y preservar meta y receta. Calcular 17 con la plantilla estándar y meta 20. |
| CP-09 | CSV mal formado, duplicado, con producto ausente/desconocido, stock inválido o codificación incorrecta. | Error de encabezado, fila, formato o codificación. Conservar el inventario anterior. |
| CP-10 | Archivo inaccesible o mayor de 4096 bytes. | Mensaje de lectura o tamaño y campos conservados. |
| CP-11 | Builder con plantilla parcial, cero, fuera de rango y completa. | Rechazar las tres inválidas. La válida se mantiene estable al editar el Builder. |
| CP-12 | Lote vacío, unitario, particiones irregulares y escenarios mezclados con error. | Estrategias con resultado idéntico en el mismo orden. |

| Criterio de práctica | Evidencia de entrega |
|---|---|
| Producto y arquitectura | Código MVC, UML, captura y demostración CP-01 a CP-10. |
| POO avanzada y patrones | Tabla de patrones, plantilla, genérico Result, jerarquía Strategy, lambda e igualdad de resultados. |
| Pruebas y experimentación | CTest, Qt Test, CSV originales, resumen, script CMake y estado de comparación humana. |
| Calidad y mejora | Builder y Adapter con verificación de regresión, RAII y partición concurrente. |
| Informe y defensa | Informe académico, manual, memoria, presentación y guiones. Los videos quedan indicados como pendientes. |
