# Пример: реальное использование audioFlux
add_executable(real_spectral real_spectral.cpp)
target_link_libraries(real_spectral audioFlux)
target_include_directories(real_spectral PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Старый пример (заглушка)
add_executable(spectral_features spectral_features.cpp)
target_link_libraries(spectral_features audioFlux)
target_include_directories(spectral_features PRIVATE ${CMAKE_SOURCE_DIR}/include)