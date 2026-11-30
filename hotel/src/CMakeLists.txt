# Cele 3 biblioteci, fiecare cu propriul CMakeLists.txt
add_subdirectory(camere)
add_subdirectory(rezervari)
add_subdirectory(facturare)

# Executabilul aplicatiei
add_executable(${PROJECT_NAME} main.cpp)

# Legam executabilul de biblioteci
target_link_libraries(${PROJECT_NAME} PRIVATE camere rezervari facturare)
