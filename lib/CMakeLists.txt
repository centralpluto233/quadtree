add_library(quadtree STATIC
        src/AxisAlignedBoundingBox.cpp
)

target_include_directories(quadtree PUBLIC include)