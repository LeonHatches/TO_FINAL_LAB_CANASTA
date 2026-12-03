# Canastas Solidarias Arequipa

Calculadora local de una ventana para una campaña simulada. Ingrese bolsas de arroz, botellas de aceite y paquetes de fideos. La plantilla inicial pide una bolsa de arroz, una botella de aceite y dos paquetes de fideos por canasta. Puede editar las tres cantidades. Con stock de 24, 17 y 42, y meta de 20, la ventana debe mostrar 17 canastas completas, aceite como limitante y un faltante de tres botellas. El archivo de pruebas fija los casos antes de ejecutar.

## Compilación y uso

Se requiere un compilador C++20, Qt 6.4 o superior con Qt Widgets y Qt Test, CMake 3.21 o superior y un generador compatible, por ejemplo Ninja. Use un kit de Qt y un compilador del mismo entorno. En Windows con MSYS2 UCRT64, ejecute desde su terminal UCRT64 con los paquetes `mingw-w64-ucrt-x86_64-gcc`, `mingw-w64-ucrt-x86_64-qt6-base`, `mingw-w64-ucrt-x86_64-cmake` y `mingw-w64-ucrt-x86_64-ninja`. Para un kit independiente agregue `-DCMAKE_PREFIX_PATH=<raíz del kit Qt>` a la configuración y su directorio de binarios a PATH.

~~~sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/canastas
~~~

En Windows use `build/canastas.exe` desde la misma terminal. Para construir solo la app, configure con `-DBUILD_TESTING=OFF`. `build` es un árbol de compilación independiente del código fuente.

## Estructura

- `src/model.*` valida cantidades y calcula capacidad, limitantes y faltantes. Usa enteros de 64 bits y acota cada entrada.
- `src/window.*` define los controles y presenta los resultados. `src/controller.*` traduce los eventos y coordina el modelo.
- `tests/` contiene Qt Test para reglas y recorrido de ventana.
- `teo/lab10/` conserva el protocolo, las pruebas, las figuras y el informe del incremento. Los logs de ese directorio registran las versiones realmente ejecutadas.

El cálculo toma el mínimo de los cocientes enteros stock/receta. Se conservan los empates. Cada faltante es la diferencia positiva entre la cantidad de la meta y la cantidad disponible. La meta vacía omite los faltantes y la meta cero produce tres faltantes de cero. Una edición invalida el resultado mostrado hasta el siguiente cálculo.

## Licencia

MIT para el código, diagramas y material original. Qt mantiene la licencia aplicable a la distribución elegida. Las fuentes bibliográficas, los logotipos institucionales y la plantilla académica conservan su autoría. Los datos de este proyecto son ficticios. No se gestionan datos de beneficiarios.

Git y las etiquetas de evaluación son locales. La bitácora de cada laboratorio registra el SHA de la versión correspondiente.
