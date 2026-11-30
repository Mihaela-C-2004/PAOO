# Biblioteca "facturare": clasa Factura
add_library(facturare STATIC
            ${PROJECT_SOURCE_DIR}/inc/facturare/factura.hpp
            factura.cpp)

target_include_directories(facturare PUBLIC ${PROJECT_SOURCE_DIR}/inc)
