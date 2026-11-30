# Biblioteca "rezervari": clasele care gestioneaza ocuparea camerelor
add_library(rezervari STATIC
            ${PROJECT_SOURCE_DIR}/inc/rezervari/rezervare.hpp
            ${PROJECT_SOURCE_DIR}/inc/rezervari/rezervare_grup.hpp
            rezervare.cpp
            rezervare_grup.cpp)

target_include_directories(rezervari PUBLIC ${PROJECT_SOURCE_DIR}/inc)

# Rezervarile folosesc clasa Camera
target_link_libraries(rezervari PUBLIC camere)
