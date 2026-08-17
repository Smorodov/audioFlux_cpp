# -----------------------------------------------------------------------------
# Тесты для audioFlux
# -----------------------------------------------------------------------------

# Простые тесты без внешних зависимостей
add_executable(test_audioFlux test_main.cpp)
target_link_libraries(test_audioFlux audioFlux)
target_include_directories(test_audioFlux PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Включаем тесты в CTest
enable_testing()
add_test(NAME audioFlux_test COMMAND test_audioFlux)

# -----------------------------------------------------------------------------
# Если позже понадобится Google Test, раскомментируйте:
# -----------------------------------------------------------------------------
# find_package(GTest REQUIRED)
# target_link_libraries(test_audioFlux GTest::GTest)
# include(GoogleTest)
# gtest_discover_tests(test_audioFlux)