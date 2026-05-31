cmake_minimum_required(VERSION 4.1)
project(psCernansky CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optimalizácia - dôležité pre férové meranie rýchlosti!
# -O3 = maximálna optimalizácia
# -march=native = využi všetky špeciálne inštrukcie tvojho CPU
if(NOT MSVC)
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")
endif()

# Nájdi OpenMP knižnicu
find_package(OpenMP REQUIRED)

# Nájdi MPI knižnicu (MS-MPI musí byť nainštalované)
find_package(MPI REQUIRED)

# --- Tri executables ---
# Spoločný zdrojový súbor (Image trieda)
set(COMMON_SOURCES src/image.cpp src/filter.cpp)

# 1) Sériová verzia
add_executable(filter_serial src/serial.cpp ${COMMON_SOURCES})
target_include_directories(filter_serial PRIVATE include)

# 2) OpenMP verzia
add_executable(filter_omp src/openmp_filter.cpp ${COMMON_SOURCES})
target_include_directories(filter_omp PRIVATE include)
target_link_libraries(filter_omp PRIVATE OpenMP::OpenMP_CXX)

# 3) MPI verzia
add_executable(filter_mpi src/mpi_filter.cpp ${COMMON_SOURCES})
target_include_directories(filter_mpi PRIVATE include)
target_link_libraries(filter_mpi PRIVATE MPI::MPI_CXX)

# Informačný výpis pri konfigurácii
message(STATUS "OpenMP found: ${OpenMP_CXX_VERSION}")
message(STATUS "MPI found: ${MPI_CXX_VERSION}")