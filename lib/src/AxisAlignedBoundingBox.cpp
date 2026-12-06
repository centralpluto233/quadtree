//
// Created by maart on 03/12/2026.
//
//
// This class represents an axis-aligned bounding box
// In a 2D problem, this is simply a rectangle whose sides are
// parallel to the X- and Y-axis

#include "qt/AxisAlignedBoundingBox.h"

AxisAlignedBoundingBox::AxisAlignedBoundingBox(double min_x, double min_y,
                                               double max_x, double max_y)
    : min_x_(min_x), min_y_(min_y), max_x_(max_x), max_y_(max_y) {}

double AxisAlignedBoundingBox::min_x() const { return min_x_; }
double AxisAlignedBoundingBox::min_y() const { return min_y_; }
double AxisAlignedBoundingBox::max_x() const { return max_x_; }
double AxisAlignedBoundingBox::max_y() const { return max_y_; }

bool AxisAlignedBoundingBox::contains(const AxisAlignedBoundingBox& o) const
{
    return o.min_x_ >= min_x_ && o.max_x_ <= max_x_ &&
           o.min_y_ >= min_y_ && o.max_y_ <= max_y_;
}

bool AxisAlignedBoundingBox::operator==(const AxisAlignedBoundingBox& o) const
{
    return min_x_ == o.min_x_ && min_y_ == o.min_y_ &&
           max_x_ == o.max_x_ && max_y_ == o.max_y_;
}

bool collides(const AxisAlignedBoundingBox& a, const AxisAlignedBoundingBox& b)
{
    return a.min_x_ <= b.max_x_ && a.max_x_ >= b.min_x_ &&
           a.min_y_ <= b.max_y_ && a.max_y_ >= b.min_y_;
}