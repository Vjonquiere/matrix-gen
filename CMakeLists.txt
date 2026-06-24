cmake_minimum_required(VERSION 3.10)
project(STARS-H-GENERATION C)

# Find MPI, BLAS, OpenMP, and LAPACKE packages
find_package(MPI REQUIRED)
find_package(OpenMP REQUIRED)
find_library(LAPACKE_LIBRARY lapacke REQUIRED)
set(BLA_VENDOR OpenBLAS)
find_package(BLAS REQUIRED)
find_package(CHAMELEON REQUIRED)

add_executable(main main.c visualize.c)

target_link_libraries(main PRIVATE MPI::MPI_C BLAS::BLAS)

add_executable(chameleon_facto chameleon-facto.c)
target_link_libraries(chameleon_facto PRIVATE CHAMELEON::chameleon BLAS::BLAS MPI::MPI_C)

# Setup stars-h with customizable install path
set(STARSH_DIR "" CACHE PATH "Path to stars-h installation directory")

if(STARSH_DIR)
    find_path(STARSH_INCLUDE_DIR NAMES starsh.h HINTS ${STARSH_DIR}/include)
    find_library(STARSH_LIBRARY NAMES starsh HINTS ${STARSH_DIR}/lib ${STARSH_DIR}/lib64)
else()
    # Fallback to local submodule build if STARSH_DIR is not set
    find_path(STARSH_INCLUDE_DIR NAMES starsh.h HINTS ${CMAKE_CURRENT_SOURCE_DIR}/stars-h/include)
    find_library(STARSH_LIBRARY NAMES starsh HINTS ${CMAKE_CURRENT_SOURCE_DIR}/stars-h/build/src)
endif()

if(STARSH_INCLUDE_DIR AND STARSH_LIBRARY)
    message(STATUS "Found stars-h include: ${STARSH_INCLUDE_DIR}")
    message(STATUS "Found stars-h library: ${STARSH_LIBRARY}")
    target_include_directories(main PRIVATE ${STARSH_INCLUDE_DIR})
    target_link_libraries(main PRIVATE ${STARSH_LIBRARY} OpenMP::OpenMP_C ${LAPACKE_LIBRARY} m)
    target_include_directories(chameleon_facto PRIVATE ${STARSH_INCLUDE_DIR})
    target_link_libraries(chameleon_facto PRIVATE ${STARSH_LIBRARY} OpenMP::OpenMP_C ${LAPACKE_LIBRARY} m)
else()
    message(WARNING "stars-h not found. Please set STARSH_DIR to its installation path.")
endif()
