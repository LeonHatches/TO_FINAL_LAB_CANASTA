# Cuestionario del Laboratorio 11

## ¿Qué resultados responden directamente la pregunta de investigación?

Las medianas humanas y la exactitud frente a la clave por método responderían la pregunta. [FALTA AGREGAR tiempos de la evaluación manual]. Con las pruebas ejecutadas se observa corrección técnica en los casos de aceptación. La comparación secuencial/paralela responde a una pregunta de rendimiento del programa por lotes.

## ¿Qué evidencia demuestra el beneficio y el costo de cada patrón?

Builder hace obligatoria la receta válida con un constructor privado. La prueba cubre ausencia, cero, exceso y estabilidad del objeto construido. Adapter convierte un archivo a inventario de forma verificable con QBuffer y preserva el estado al fallar. Strategy ejecuta el cálculo común en dos modos. Los resultados equivalentes permiten comparar tiempos y observar el costo de gestionar tareas. Los dos primeros patrones añaden una fase de construcción y otra de traducción, respectivamente.

## ¿Cómo se controlaron sesgos, errores de medición y condiciones de carrera?

Se usaron entradas idénticas, calentamiento, orden alternado y el mismo reloj monotónico para ambos modos. Se excluyó la preparación de datos y la escritura. Las tareas leen entradas inmutables. Cada tarea escribe en una porción distinta del vector y los futuros se esperan antes de leerlo. Para el ensayo humano se definieron variantes, secuencias contrabalanceadas y criterios de puntuación previa.

## ¿Qué mejoras de calidad se aplicaron y cómo se comprobó su efecto?

Se movió la validación de la receta al punto de construcción, con pruebas de invariantes y regresión. También se aisló el CSV de los widgets y se aplicó de forma atómica a los campos. Las pruebas de memoria y de interfaz comprueban conversión, error y recuperación.

## ¿Qué limitaciones impiden generalizar los resultados?

Se trabajó con tres productos y escenarios simulados, en un equipo y una configuración. Los resultados de lotes cambian con hardware, carga y tamaño. Falta observación de participantes y evidencia directa sobre el proceso de una campaña específica en Arequipa.
