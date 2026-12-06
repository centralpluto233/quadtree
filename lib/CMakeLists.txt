add_library(quadtree STATIC
        src/AxisAlignedBoundingBox.cpp
        include/qt/AxisAlignedBoundingBox.h
        include/qt/AxisAlignedBoundingBox.h
        include/qt/Quadtree.h
)

target_include_directories(quadtree PUBLIC include)