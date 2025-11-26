include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(tests
    main_test.cpp
    test_factory.cpp
    test_battle.cpp
    test_save_load.cpp
)

target_link_libraries(tests gtest_main)

# Подключаем исходники проекта
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_sources(tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src/NPC.cpp
    ${CMAKE_SOURCE_DIR}/src/Factory.cpp
    ${CMAKE_SOURCE_DIR}/src/DungeonEditor.cpp
    ${CMAKE_SOURCE_DIR}/src/Observer.cpp
)

# Копируем тестовый файл
configure_file(test_data.txt ${CMAKE_CURRENT_BINARY_DIR}/test_data.txt COPYONLY)

include(GoogleTest)
gtest_discover_tests(tests)