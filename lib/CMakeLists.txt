add_library(quadtree STATIC
        src/AxisAlignedBoundingBox.cpp
        include/qt/AxisAlignedBoundingBox.h
        include/qt/Quadtree.h
)

target_include_directories(quadtree PUBLIC include)

if (MSVC)
    target_compile_options(quadtree PRIVATE /W4 /WX)
else()
    target_compile_options(quadtree PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
