# Entrega de Canastas Solidarias Arequipa

El proyecto usa una sola aplicación C++20, Qt 6 Widgets y CMake. Los datos corresponden a la campaña simulada y el repositorio es local.

## Laboratorio 10

**Etiqueta anotada** `lab10-v0.1.0` · **SHA evaluado** `17109b3a273d807e73a4fffbb93162d193770209`

- [Informe del Lab 10](teo/lab10/Informe_Lab10.docx), [protocolo](teo/lab10/protocolo.md), [antecedentes](teo/lab10/matriz-de-antecedentes.md), [casos de uso](teo/lab10/casos-de-uso.md) y [trazabilidad inicial](teo/lab10/trazabilidad.md).
- [UML](teo/lab10/uml.mmd), [MVC](teo/lab10/mvc.mmd), [prototipo inicial](teo/lab10/prototipo-inicial.png) y [prototipo con resultado](teo/lab10/prototipo-resultado.png).
- [Presentación](teo/lab10/Presentacion_Lab10.pdf) y [guion de siete minutos](teo/lab10/Exposicion_7_minutos.md).
- [Bitácora](teo/lab10/bitacora.md) y [evidencias de ejecución](teo/lab10/evidencias/), con **2 de 2 suites CTest** aprobadas y detalles de Qt Test.

## Laboratorio 11

**Etiqueta anotada** `lab11-v1.0.0` · **SHA evaluado** `a002db1cd7bb1d434150939642578aa27e9e70da`

- [Informe de investigación](teo/lab11/Informe_Investigacion_Lab11.docx), [manual de usuario](teo/lab11/Manual_de_Usuario_Lab11.pdf) y [memoria descriptiva](teo/lab11/Memoria_Descriptiva_Lab11.pdf). Los cuatro documentos formales siguen la plantilla de laboratorio.
- [Reporte de pruebas y mediciones](teo/lab11/reporte-de-pruebas-y-mediciones.md), [matriz final](teo/lab11/trazabilidad-final.md), [diseño y calidad](teo/lab11/diseno-y-calidad.md), [UML](teo/lab11/uml.mmd) y [MVC](teo/lab11/mvc.mmd).
- [Presentación](teo/lab11/Presentacion_Lab11.pdf), [demostración reproducible](teo/lab11/Demo_reproducible.md) y [guion de videos](teo/lab11/Guion_videos.md).
- [Bitácora](teo/lab11/bitacora.md), [datos](teo/lab11/datos/) y [evidencias](teo/lab11/evidencias/), con **4 de 4 suites CTest** aprobadas, salidas Qt Test y seis capturas.
- [Muestras de lotes](teo/lab11/evidencias/lotes-muestras.csv), [medianas](teo/lab11/evidencias/lotes-resumen.csv) y [script CMake](cmake/MedirLotes.cmake). Se comprobaron resultados equivalentes en 45 de 45 pares de la serie inicial y en 45 de 45 pares de la [repetición](teo/lab11/evidencias/repeticion/), con 15 repeticiones por tamaño y serie. El orden de las medianas del lote mayor cambió al repetir la medición.
- **Copia local de Windows** en `build/CanastasSolidarias/canastas.exe`. Se verificó el arranque con las DLL contiguas y el PATH del sistema. `build/` contiene productos de compilación y se ignora en Git. El SHA-256 de esa copia es `F6285CD76A63A52841F6BA5DAFACA8EE954D9457067F25BC47E6377F0572F738`.

## Evidencia y datos pendientes

- `[FALTA AGREGAR tiempos de la evaluación manual]` y las respuestas cronometradas de participantes con ambos métodos. Se entrega la clave previa y una planilla vacía.
- `[FALTA AGREGAR video de demostración y defensa individual]`. La demostración y los guiones están en el repositorio.
- Información académica por confirmar en los informes: periodo, semestre, fechas, horas, docente y nombres completos de Paola y LeonHatches. La nota y la retroalimentación quedan reservadas al docente.
- Evidencia de procesos de una campaña concreta de Arequipa y texto completo de la tesis de la UCSP. Se usó su ficha para contextualizar.
- `[FALTA AGREGAR URL del commit evaluado si el docente la requiere]`. Las etiquetas y los SHAs están verificados localmente.

El campo autor de Git identifica el bloque asignado por el equipo. Cada commit individual usa la misma identidad en los campos autor y committer. El historial local conserva las fechas y los cambios registrados.
