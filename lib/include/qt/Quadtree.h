#pragma once

#include "qt/AxisAlignedBoundingBox.h"

#include <array>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class Quadtree
{
public:
    struct Entry
    {
        AxisAlignedBoundingBox bounds;
        T value;
    };

    using iterator = typename std::vector<Entry>::iterator;
    using const_iterator = typename std::vector<Entry>::const_iterator;

    Quadtree(const AxisAlignedBoundingBox& bounds, std::size_t capacity)
        : root_(bounds), capacity_(capacity)
    {
        if (capacity_ == 0)
            throw std::invalid_argument("Quadtree capacity must be greater than zero");
    }

    void insert(const AxisAlignedBoundingBox& bounds, const T& value)
    {
        if (!root_.bounds.contains(bounds))
            throw std::out_of_range("Entry is outside the quadtree bounds");

        entries_.push_back({bounds, value});
        insert_index(root_, entries_.size() - 1, 0);
    }

    std::vector<T> query_region(const AxisAlignedBoundingBox& bounds) const
    {
        std::vector<T> result;
        query_node(root_, bounds, result);
        return result;
    }

    std::size_t size() const { return entries_.size(); }

    iterator begin() { return entries_.begin(); }
    iterator end() { return entries_.end(); }
    const_iterator begin() const { return entries_.begin(); }
    const_iterator end() const { return entries_.end(); }

    std::vector<AxisAlignedBoundingBox> regions() const
    {
        std::vector<AxisAlignedBoundingBox> out;
        collect_regions(*root_, out);
        return out;
    }

private:
    struct Node
    {
        explicit Node(const AxisAlignedBoundingBox& node_bounds)
            : bounds(node_bounds) {}

        AxisAlignedBoundingBox bounds;
        std::vector<std::size_t> entries;
        std::array<std::unique_ptr<Node>, 4> children;
    };

    static constexpr std::size_t max_depth_ = 32;

    Node root_;
    std::size_t capacity_;
    std::vector<Entry> entries_;

    static bool is_divided(const Node& node)
    {
        return node.children[0] != nullptr;
    }

    void split(Node& node, std::size_t depth)
    {
        const double mid_x = (node.bounds.min_x() + node.bounds.max_x()) / 2.0;
        const double mid_y = (node.bounds.min_y() + node.bounds.max_y()) / 2.0;
        const double min_x = node.bounds.min_x();
        const double min_y = node.bounds.min_y();
        const double max_x = node.bounds.max_x();
        const double max_y = node.bounds.max_y();

        node.children[0] = std::make_unique<Node>(
            AxisAlignedBoundingBox(min_x, min_y, mid_x, mid_y));
        node.children[1] = std::make_unique<Node>(
            AxisAlignedBoundingBox(mid_x, min_y, max_x, mid_y));
        node.children[2] = std::make_unique<Node>(
            AxisAlignedBoundingBox(min_x, mid_y, mid_x, max_y));
        node.children[3] = std::make_unique<Node>(
            AxisAlignedBoundingBox(mid_x, mid_y, max_x, max_y));

        std::vector<std::size_t> existing = std::move(node.entries);
        for (const std::size_t index : existing)
            insert_index(node, index, depth);
    }

    void insert_index(Node& node, std::size_t index, std::size_t depth)
    {
        if (is_divided(node)) {
            for (auto& child : node.children) {
                if (child->bounds.contains(entries_[index].bounds)) {
                    insert_index(*child, index, depth + 1);
                    return;
                }
            }
        }

        node.entries.push_back(index);
        if (!is_divided(node) && node.entries.size() > capacity_ &&
            depth < max_depth_) {
            split(node, depth);
        }
    }

    void query_node(const Node& node, const AxisAlignedBoundingBox& bounds,
                    std::vector<T>& result) const
    {
        if (!collides(node.bounds, bounds))
            return;

        for (const std::size_t index : node.entries) {
            const Entry& entry = entries_[index];
            if (collides(entry.bounds, bounds))
                result.push_back(entry.value);
        }

        if (is_divided(node)) {
            for (const auto& child : node.children)
                query_node(*child, bounds, result);
        }
    }

    static void collect_regions(const Node& node, std::vector<AxisAlignedBoundingBox>& out)
    {
        if (node.is_leaf())
        {
            out.push_back(node.bounds);
            return;
        }
        for (const auto& child : node.children)
            collect_regions(*child, out);
    }
};
