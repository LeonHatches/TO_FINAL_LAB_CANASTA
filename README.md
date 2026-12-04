# Canastas Solidarias Arequipa

Calculadora local para una campaña simulada. Ingrese el stock de bolsas de arroz, botellas de aceite y paquetes de fideos. La receta inicial pide una bolsa de arroz, una botella de aceite y dos paquetes de fideos por canasta. Puede editarla. Con stock de 24, 17 y 42, receta de 1, 1 y 2, y meta de 20, aparecen 17 canastas completas, aceite como limitante y tres botellas faltantes.

## Compilar y ejecutar

Se requiere un compilador C++20, Qt 6.4 o superior con Widgets, Concurrent y Test, CMake 3.21 o superior y un generador compatible. Use un kit de Qt y un compilador del mismo entorno. En Windows con MSYS2, abra la terminal UCRT64 con los paquetes de GCC, Qt 6 Base, CMake y Ninja de la familia `mingw-w64-ucrt-x86_64`. Si utiliza un kit independiente, agregue `-DCMAKE_PREFIX_PATH=<raíz del kit Qt>` a la configuración y sus binarios a PATH.

~~~sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/canastas
~~~

En Windows use `build/canastas.exe` desde la misma terminal. Si ejecuta pruebas sin escritorio, establezca `QT_QPA_PLATFORM=offscreen`. Para construir sin pruebas, configure con `-DBUILD_TESTING=OFF`. El árbol `build` queda separado del código fuente. La entrega se verificó en un Intel Core i5-12500H con Windows 11, GCC 15.2.0, Qt 6.12.1, CMake 4.5.1 y Ninja 1.13.2.

## Cargar un inventario

Seleccione **Cargar CSV** y elija un archivo UTF-8 de hasta 4096 bytes. Debe empezar por `producto,stock` y contener exactamente una fila para cada identificador `arroz`, `aceite`, `fideos`. Los productos pueden aparecer en cualquier orden. Use coma como separador y enteros de 0 a 1 000 000 000 para el stock. Se permiten espacios exteriores, saltos CRLF, BOM y filas vacías. El formato de intercambio es de dos columnas sin comillas. La carga sustituye los tres stocks juntos y conserva la receta y la meta. En caso de error se conservan todos los campos.

La capacidad es el mínimo de los cocientes enteros stock/receta. Se conservan los empates. Cada faltante es la diferencia positiva entre lo requerido por la meta y el stock. La meta vacía omite los faltantes y la meta cero produce tres faltantes de cero. La ventana presenta los faltantes en orden descendente, con empate estable, y requiere calcular de nuevo tras editar entradas.

## Medir los lotes

~~~sh
cmake -DBENCHMARK=build/canastas_bench -DOUTPUT_DIR=build/mediciones -P cmake/MedirLotes.cmake
~~~

En Windows, defina `-DBENCHMARK=build/canastas_bench.exe`. El script escribe `lotes-muestras.csv` y `lotes-resumen.csv`. Usa los mismos lotes deterministas para ambas estrategias y verifica la equivalencia de resultados en cada par. Los datos originales de esta evaluación están en `teo/lab11/evidencias/`.

## Código y entregas

| Ruta | Contenido |
|---|---|
| `src/model.*`, `src/result.hpp` | Reglas de cálculo, Builder y resultado genérico. |
| `src/csv_inventory.*` | Adapter de un dispositivo CSV a un inventario en memoria. |
| `src/window.*`, `src/controller.*` | Vista de una ventana y coordinación de cálculo e importación. |
| `src/batch.*`, `src/benchmark.cpp` | Strategy secuencial/paralela y medición. |
| `tests/` | Qt Test para modelo, inventario, interfaz y equivalencia. |
| `teo/lab10/` | Informe, presentación, diagramas y capturas. |
| `teo/lab11/` | Informe, manual, memoria descriptiva, presentación, diagramas, capturas y CSV. |

Las etiquetas anotadas `lab10-v0.1.0` y `lab11-v1.0.0` identifican las versiones evaluadas. Para consultar el commit y su resumen de cambios, use `git show --stat <etiqueta>`. La revisión del historial puede hacerse con `git log --graph --decorate --all`.

## Licencia y datos

Código y material original bajo MIT. Los documentos de terceros, los logotipos institucionales y Qt mantienen las licencias de sus titulares. El repositorio entrega fuentes y referencias bibliográficas. Qt se instala como dependencia del entorno. Los CSV del proyecto contienen únicamente datos ficticios y una plantilla de registro vacía para la evaluación humana.
