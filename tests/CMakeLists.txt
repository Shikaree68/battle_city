include(FetchContent)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP ON
)
FetchContent_MakeAvailable(googletest)

add_executable(battle_city_tests
    test_collision.cpp
    test_timer.cpp
    test_sprite_animator.cpp
    ${CMAKE_SOURCE_DIR}/src/System/timer.cpp
)

target_include_directories(battle_city_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(battle_city_tests PRIVATE GTest::gtest_main glm::glm)

if(MSVC)
    target_compile_options(battle_city_tests PRIVATE /W4)
else()
    target_compile_options(battle_city_tests PRIVATE -Wall -Wextra -pedantic)
endif()

include(GoogleTest)
gtest_discover_tests(battle_city_tests)
