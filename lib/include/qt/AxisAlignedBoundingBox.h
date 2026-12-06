#pragma once

// This class represents an axis-aligned bounding box
// In a 2D problem, this is simply a rectangle whose sides are
// parallel to the X- and Y-axis
class AxisAlignedBoundingBox
{
public:
    AxisAlignedBoundingBox(double min_x, double min_y, double max_x, double max_y);

    double min_x() const;
    double min_y() const;
    double max_x() const;
    double max_y() const;

    bool contains(const AxisAlignedBoundingBox& other) const;
    bool operator==(const AxisAlignedBoundingBox& other) const;

    // This friend function (A free function that can
    // access private fields) should check if two AABBs overlap
    // It returns true if there is overlap,
    // it returns false if there isn't
    friend bool collides(
        const AxisAlignedBoundingBox& one,
        const AxisAlignedBoundingBox& two
    );

private:
    double min_x_, min_y_, max_x_, max_y_;
};