# Diseño orientado a objetos y calidad

| Patrón | Problema y participantes | Beneficio y evidencia | Costo |
|---|---|---|---|
| Builder · creacional | Convertir tres cantidades capturadas en un contrato válido. Controller configura TemplateBuilder; BasketTemplate encapsula cantidades. | `build` rechaza cantidades ausentes, 0 y valores sobre el máximo. El producto ya construido conserva sus cantidades ante cambios del Builder. La prueba `templateBuilder` comprueba esos estados. | Un objeto intermedio y una llamada de construcción. La receta estándar permanece centralizada. |
| Adapter · estructural | Traducir bytes UTF-8 en filas de producto/stock al tipo Quantities. Controller abre QFile; CsvInventoryAdapter usa QIODevice y entrega el inventario ordenado. | QBuffer permite comprobar sin disco el reordenamiento, duplicados y otros errores. La vista actualiza los tres campos juntos tras una carga válida. | Se mantiene un contrato CSV restringido, reglas de codificación y mensajes con número de fila. |
| Strategy · comportamiento | Comparar dos formas de evaluar escenarios sobre el mismo modelo. BatchEvaluator es el contrato. SequentialEvaluator y ParallelEvaluator comparten calculate. | Se intercambia la estrategia por referencia. Las pruebas revisan equivalencia completa, orden, casos inválidos y entradas vacías. El CSV conserva el costo medido. | Interfaz virtual, división de trabajo, reserva de futuros, arranque y sincronización de tareas en la estrategia paralela. |

El tipo genérico `Result<T>` expresa éxito o un `Error` con mensaje mediante `std::variant`. Se emplea con plantilla, inventario y cálculo. La lambda de `Window::showResult` ordena los faltantes de mayor a menor y conserva el orden de productos cuando empatan. Las comparaciones por igualdad de `Calculation` y `Error` representan identidad de los resultados para cotejar estrategias. Los widgets son hijos administrados por Qt. El controlador vive en la pila y se destruye antes que la ventana. QFile, QBuffer y los futuros se administran por RAII.

## Revisión y cambios aplicados desde Lab 10

| Dimensión | Diagnóstico y decisión | Evidencia del efecto |
|---|---|---|
| Cohesión | Lab 10 admitía construir un Scenario con una receta bruta. Lab 11 mueve la validación de completitud y positividad a TemplateBuilder. | El constructor de BasketTemplate es privado. Las pruebas rechazan una plantilla parcial o fuera de rango antes de calcular. Los casos de capacidad y faltantes del incremento siguen pasando. |
| Acoplamiento | La nueva carga podría acoplar la vista a la lectura de archivos y alterar campos mientras se valida. La lectura se concentra en CsvInventoryAdapter con QIODevice y el controlador aplica el resultado completo. | `test_csv` prueba con QBuffer sin Qt Widgets. `importsAndRecovers` confirma que un duplicado o archivo ausente conserva el inventario anterior. |
| Facilidad de cambio | El cálculo común se usa desde Qt Widgets y desde evaluadores por lotes. | Se puede cambiar el modo del experimento sin editar los controles ni duplicar el algoritmo. |
| Facilidad de prueba | El cálculo no depende de una pantalla y la selección de archivos se separa de la importación. | CTest ejecuta modelo, CSV y lotes sin abrir ventanas y una cuarta suite verifica el recorrido de interfaz. |

La comparación de calidad es estructural y funcional. No se asignaron puntuaciones numéricas de mantenibilidad.
