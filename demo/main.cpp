//
// Created by maart on 03/12/2026.
//

#include <iostream>
#include "qt/Quadtree.h"

int main()
{
    Quadtree<int> qt(AxisAlignedBoundingBox(0, 0, 100, 100), 4);
    qt.insert(AxisAlignedBoundingBox(10, 10, 12, 12), 1);
    qt.insert(AxisAlignedBoundingBox(11, 11, 13, 13), 2);

    auto hits = qt.query_region(AxisAlignedBoundingBox(0, 0, 20, 20));
    std::cout << "Gevonden: " << hits.size() << '\n';
    return 0;
}