# Método de evaluación

## Comparación manual frente a la aplicación

Se mantuvo la pregunta del protocolo del Lab 10. Las claves en `datos/claves-variantes.csv` definen previamente dos versiones de los casos CP-01, CP-02, CP-03 y CP-05. Cada par conserva la naturaleza del resultado y modifica magnitudes de stock y meta. Los dos métodos se aplican a tarjetas con las mismas variables y a una hoja de respuesta común. Se prevé contrabalancear el orden, separar la práctica del registro y evaluar con una clave independiente. Los indicadores son la mediana en segundos y la proporción de coincidencia conjunta de capacidad y los tres faltantes. El control de errores de entrada se informa como I3 y se verifica técnicamente.

El archivo `datos/evaluacion-manual.csv` contiene la estructura de registro y cero observaciones. [FALTA AGREGAR tiempos de la evaluación manual]. [FALTA AGREGAR respuestas cronometradas manuales y con la aplicación]. No se calculan medianas ni diferencias de exactitud entre participantes. Los casos de Qt Test son verificación técnica.

## Experimento técnico de concurrencia

Comparación dentro de un mismo proceso en Release, entre recorridos secuenciales y paralelos de escenarios independientes. Se generan de forma determinista lotes de 16, 4 096 y 131 072 escenarios. Ambas estrategias leen el mismo lote, incluida la receta válida y las metas opcionales. Se realiza un calentamiento por estrategia y tamaño. Se registran 15 pares por tamaño y se alterna qué estrategia se mide primero. Se mide con `steady_clock` el intervalo de la llamada a cada estrategia, incluidas la asignación del vector y la puesta en marcha y espera de las tareas. La generación del lote, la comparación de resultados y la escritura a disco van fuera del intervalo. Los datos de cada ejecución y las medianas salen en CSV.

La estrategia paralela acota los trabajadores al número disponible y usa como máximo cuatro. Cada tarea recibe una vista inmutable de sus entradas y una porción disjunta de salida. La colección conserva su tamaño durante la evaluación. Cada futuro se espera antes de consumir el vector. La equivalencia compara cantidad, limitantes, faltantes y errores, en el mismo orden. La herramienta termina con error si detecta una discrepancia. El script CMake reproduce la serie mediante la herramienta compilada.

## Sesgos y límites

Las diferencias entre participantes, el aprendizaje, la fatiga y la familiaridad con teclado o aritmética pueden afectar el ensayo humano. Aplicar las secuencias del protocolo y registrar abandonos e incidencias. La evaluación técnica usa un solo equipo, un perfil de compilación y lotes deterministas. La carga de fondo, el estado térmico, la caché y la planificación de hilos pueden cambiar los tiempos. Las 15 repeticiones por tamaño permiten un resumen descriptivo por mediana. La prueba de equivalencia y el diseño por particiones ofrecen evidencia de consistencia. No se realizó una prueba con sanitizador de concurrencia.
