# Versiunea minima de CMake
cmake_minimum_required(VERSION 3.10)

# Numele proiectului
project(hotel)

# Standardul C++
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Executabilul se pune direct in folderul build (build/hotel)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Restul proiectului este descris in src/CMakeLists.txt
add_subdirectory(src)
