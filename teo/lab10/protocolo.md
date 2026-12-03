# Protocolo de investigación

## Planteamiento y contexto

Una campaña que arma canastas con entregas variables debe estimar para cada corte cuántos conjuntos completos puede preparar y cuánto necesita para alcanzar una meta. Llerena Lanza y Sánchez Narváez (2020, p. 3) recogen una observación de Contraloría sobre canastas con cantidad inferior a la prevista en Lambayeque. Morales-Cahuancama et al. (2022, p. 13) señalan registros de productos imprecisos. Akkerman et al. (2023, secc. 4.1 y 4.3) describen los retos de ajustar la oferta a la demanda y preparar paquetes. Ndlovu (2023, §5.4, pp. 93–99) documenta listas de alimentos y ajustes según disponibilidad en Inglaterra. La Defensoría del Pueblo (2025, tablas 14 y 33) reporta retrasos en entregas municipales. Estas evidencias justifican representar cantidades discretas y faltantes explícitos.

La Conferencia Episcopal Peruana (2020, nota «Más de doce mil personas…») documenta entregas, alimentos y participación de parroquias en la campaña «Esperanza en la emergencia» de Cáritas Arequipa. La ficha de Paredes Apaza y Alfaro Tito (2023, resumen) contextualiza un estudio de factibilidad local. La plantilla arroz–aceite–fideos, los stocks, las metas y la secuencia operativa de este trabajo son supuestos de una campaña simulada en Arequipa. Para atribuir un método de cálculo o de control a una iniciativa concreta se requiere [FALTA AGREGAR evidencia local del proceso].

## Pregunta, alcance y objetivos

**Pregunta.** ¿Cómo cambian el tiempo y la exactitud del cálculo de canastas completas y de sus faltantes al usar una aplicación local frente al cálculo manual, en escenarios simulados de una campaña solidaria de Arequipa?

**Unidad de análisis.** Una resolución de un escenario por método. El conjunto de referencia son los escenarios ficticios de la matriz, para una persona en el rol de voluntario. El alcance comprende tres productos, una receta fija por escenario, una meta opcional y un corte de stock. El sistema calcula capacidad y faltantes. La evaluación nutricional, el padrón, los repartos, la asignación a familias y la gestión de almacenes quedan fuera del alcance.

**Justificación.** Un resultado con unidades, limitantes y faltantes explicita las restricciones del stock y permite revisar el cálculo con una clave independiente.

| Código | Objetivo |
|---|---|
| OG | Comparar el cálculo manual y la aplicación local en tiempo y exactitud. |
| OE1 | Modelar el stock y una plantilla de tres cantidades enteras positivas. |
| OE2 | Calcular capacidad, limitantes empatados y faltantes según meta. |
| OE3 | Verificar la validación y documentar la recuperación ante errores. |
| OE4 | Medir ambos métodos con escenarios equivalentes y una clave previa. |

**Proposición.** Para el conjunto simulado, se espera que la aplicación reduzca la mediana del tiempo y mantenga o aumente la proporción de casos correctos frente al método manual. La proposición se contrasta con mediciones observadas.

## Método e indicadores

Diseño comparativo por pares. Para cada participante voluntario y cada tipo de caso, usar variantes de magnitud y dificultad equivalentes, A y B. Contrabalancear condición y variante mediante cuatro secuencias rotativas: manual A → app B, app A → manual B, manual B → app A, app B → manual A. Usar el mismo equipo, instrucciones, tiempo de familiarización y una respuesta de práctica excluida. La condición manual usa papel y lápiz. La aplicación se abre con la receta del caso y campos de stock limpios. Entregar tarjetas con las mismas variables y unidades, con receta también visible en ambas condiciones. Cronometrar desde la presentación simultánea de la tarjeta y la autorización de empezar hasta que se entrega la respuesta de capacidad y faltantes. Incluir digitación y transcripción de resultados. Registrar segundos, respuestas, código anónimo, variante, orden y observaciones. El evaluador coteja después con la clave. El caso inválido se analiza aparte como validación, junto con el caso sin meta, que carece de vector de faltantes. Ambos se excluyen del indicador principal. Registrar abandonos como incompletos para exactitud y declarar cuántos tiempos válidos se incluyeron. No interpolar los tiempos ausentes.

| Indicador | Cálculo |
|---|---|
| I1 Tiempo | Mediana en segundos por método, categoría de caso y total; reportar n y diferencia app menos manual. |
| I2 Exactitud conjunta | Casos con cantidad y tres faltantes correctos / casos válidos asignados; reportar conteos y diferencia en puntos porcentuales. |
| I3 Validación | Entradas inválidas rechazadas con mensaje y recuperación / entradas inválidas ensayadas. |

## Riesgos, ética, licencias y cronograma

Riesgos de aprendizaje, fatiga y diferencias de destreza. Contrabalancear los órdenes, practicar una vez, alternar variantes y mantener el entorno. Para evitar interpretar exactitud lógica como adecuación nutricional, documentar el alcance del cálculo. Para evitar exposición de datos personales, almacenar solo escenarios ficticios y, si se mide con voluntarios, códigos desidentificados y consentimiento previo. El código y materiales originales se entregan bajo MIT. Qt conserva su licencia aplicable. Las fuentes se parafrasean y citan; los PDF ajenos quedan en los insumos.

| Hito | Actividad | Evidencia |
|---|---|---|
| Sesión de Lab 10 | Delimitar pregunta, buscar antecedentes y fijar la clave antes de medir. | Protocolo, matriz y plan. |
| Cierre de Lab 10 | Diseñar y construir el flujo MVC, compilar, probar y exponer. | Informe, etiqueta y capturas. |
| Sesión de Lab 11 | Completar CSV, patrones y módulo de evaluación por lotes. | Código, pruebas y CSV. |
| Cierre de Lab 11 | Comparar tiempos disponibles, analizar y preparar defensa. | Informe final, manual, memoria y guiones. |

Calendario relativo propuesto. [FALTA AGREGAR fechas confirmadas de presentación].
