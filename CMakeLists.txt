cmake_minimum_required(VERSION 3.10)
project(audioFlux VERSION 1.0.0 LANGUAGES C CXX)

# -----------------------------------------------------------------------------
# Опции сборки
# -----------------------------------------------------------------------------
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
option(BUILD_EXAMPLES "Build example applications" ON)
option(ENABLE_SSE "Enable SSE optimizations" ON)
option(ENABLE_AVX "Enable AVX optimizations" OFF)

# -----------------------------------------------------------------------------
# Стандарт C++
# -----------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# -----------------------------------------------------------------------------
# Установка путей
# -----------------------------------------------------------------------------
set(AUDIOFLUX_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(AUDIOFLUX_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# -----------------------------------------------------------------------------
# Компиляторные флаги
# -----------------------------------------------------------------------------
if(MSVC)
    add_compile_options(/W3 /O2 /MP)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wextra -O2 -fPIC -pthread)
    
    if(ENABLE_SSE)
        add_compile_options(-msse -msse2 -msse3)
    endif()
    
    if(ENABLE_AVX)
        add_compile_options(-mavx -mavx2)
    endif()
endif()

# -----------------------------------------------------------------------------
# Поиск зависимостей
# -----------------------------------------------------------------------------
find_package(OpenMP QUIET)
if(OpenMP_CXX_FOUND)
    add_compile_definitions(HAVE_OPENMP)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

# -----------------------------------------------------------------------------
# Сборка статической библиотеки audioFlux
# -----------------------------------------------------------------------------
file(GLOB_RECURSE AUDIOFLUX_SOURCES 
    ${AUDIOFLUX_SRC_DIR}/*.c
    ${AUDIOFLUX_SRC_DIR}/*.cpp
)

# Исключаем тесты и примеры из библиотеки
list(FILTER AUDIOFLUX_SOURCES EXCLUDE REGEX ".*test.*")
list(FILTER AUDIOFLUX_SOURCES EXCLUDE REGEX ".*example.*")

add_library(audioFlux STATIC ${AUDIOFLUX_SOURCES})

target_include_directories(audioFlux PUBLIC
    ${AUDIOFLUX_INCLUDE_DIR}
    ${AUDIOFLUX_INCLUDE_DIR}/vector
    ${AUDIOFLUX_INCLUDE_DIR}/classic
    ${AUDIOFLUX_INCLUDE_DIR}/dsp
    ${AUDIOFLUX_INCLUDE_DIR}/feature
    ${AUDIOFLUX_INCLUDE_DIR}/filterbank
    ${AUDIOFLUX_INCLUDE_DIR}/mir
    ${AUDIOFLUX_INCLUDE_DIR}/track
    ${AUDIOFLUX_INCLUDE_DIR}/util
)

target_compile_definitions(audioFlux PUBLIC
    AUDIOFLUX_STATIC
)

if(OpenMP_CXX_FOUND)
    target_link_libraries(audioFlux PUBLIC OpenMP::OpenMP_CXX)
endif()

# -----------------------------------------------------------------------------
# Установка библиотеки и заголовков
# -----------------------------------------------------------------------------
install(TARGETS audioFlux
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${AUDIOFLUX_INCLUDE_DIR}/
    DESTINATION include/audioFlux
    PATTERN "*.h" 
    PATTERN "*.hpp"
)

# -----------------------------------------------------------------------------
# Сборка примеров (опционально)
# -----------------------------------------------------------------------------
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# -----------------------------------------------------------------------------
# Тестирование (опционально)
# -----------------------------------------------------------------------------
enable_testing()
add_subdirectory(tests)