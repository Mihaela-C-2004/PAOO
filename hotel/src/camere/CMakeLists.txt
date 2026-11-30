# Biblioteca "camere": interfata IAfisabil si ierarhia de camere
add_library(camere STATIC
            ${PROJECT_SOURCE_DIR}/inc/interfete/afisabil.hpp
            ${PROJECT_SOURCE_DIR}/inc/camere/camera.hpp
            ${PROJECT_SOURCE_DIR}/inc/camere/camera_single.hpp
            ${PROJECT_SOURCE_DIR}/inc/camere/apartament.hpp
            ${PROJECT_SOURCE_DIR}/inc/camere/fabrica_camere.hpp
            camera.cpp
            camera_single.cpp
            apartament.cpp
            fabrica_camere.cpp)

# PUBLIC: cine foloseste biblioteca primeste si calea spre headere
target_include_directories(camere PUBLIC ${PROJECT_SOURCE_DIR}/inc)
