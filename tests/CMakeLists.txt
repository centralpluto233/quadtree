add_executable(quadtree_tests
        catch_main.cpp
        test_aabb.cpp
        test_quadtree.cpp
)

target_link_libraries(quadtree_tests PRIVATE quadtree)
target_include_directories(quadtree_tests SYSTEM PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if (MSVC)
    target_compile_options(quadtree_tests PRIVATE /W4 /WX)
else()
    target_compile_options(quadtree_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()