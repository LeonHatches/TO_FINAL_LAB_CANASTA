cmake_minimum_required(VERSION 3.21)

if(NOT DEFINED BENCHMARK OR NOT EXISTS "${BENCHMARK}")
    message(FATAL_ERROR "Defina BENCHMARK con la ruta al ejecutable canastas_bench compilado.")
endif()
if(NOT DEFINED OUTPUT_DIR OR OUTPUT_DIR STREQUAL "")
    message(FATAL_ERROR "Defina OUTPUT_DIR con el directorio de salida para los CSV.")
endif()

file(MAKE_DIRECTORY "${OUTPUT_DIR}")
execute_process(
    COMMAND "${BENCHMARK}" "${OUTPUT_DIR}/lotes-muestras.csv" "${OUTPUT_DIR}/lotes-resumen.csv"
    COMMAND_ECHO STDOUT
    RESULT_VARIABLE status
)
if(NOT status STREQUAL "0")
    message(FATAL_ERROR "La medición terminó con estado ${status}.")
endif()
message(STATUS "CSV guardados en ${OUTPUT_DIR}")
