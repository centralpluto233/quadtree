add_library(catch2 INTERFACE)
target_include_directories(catch2 SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(quadtree_tests
        catch_main.cpp
        test_aabb.cpp
        test_quadtree.cpp
)

target_link_libraries(quadtree_tests PRIVATE quadtree catch2)

if (MSVC)
    target_compile_options(quadtree_tests PRIVATE /W4 /WX)
else()
    target_compile_options(quadtree_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
