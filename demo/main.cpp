//
// Created by maart on 03/12/2026.
//

#include <iostream>
#include "qt/Quadtree.h"

#include "raylib.h"

#include <algorithm>
#include <chrono>
#include <random>
#include <set>
#include <vector>

#include "qt/Quadtree.h"

namespace
{
constexpr double world_size = 800.0;
constexpr double plane_radius = 6.0;
constexpr unsigned int region_capacity = 4;

struct Plane
{
    int id;
    double x, y, vx, vy;
};

AxisAlignedBoundingBox box_of(const Plane& p)
{
    return {p.x - plane_radius, p.y - plane_radius,
            p.x + plane_radius, p.y + plane_radius};
}

std::vector<Plane> spawn(int count, std::mt19937& rng)
{
    std::uniform_real_distribution<double> pos(plane_radius, world_size - plane_radius);
    std::uniform_real_distribution<double> speed(-60.0, 60.0);
    std::vector<Plane> planes;
    for (int i = 0; i < count; ++i)
        planes.push_back({i, pos(rng), pos(rng), speed(rng), speed(rng)});
    return planes;
}

void step(std::vector<Plane>& planes, double dt)
{
    const double lo = plane_radius;
    const double hi = world_size - plane_radius;
    for (Plane& p : planes)
    {
        p.x += p.vx * dt;
        p.y += p.vy * dt;
        if (p.x < lo) { p.x = lo; p.vx = -p.vx; }
        if (p.x > hi) { p.x = hi; p.vx = -p.vx; }
        if (p.y < lo) { p.y = lo; p.vy = -p.vy; }
        if (p.y > hi) { p.y = hi; p.vy = -p.vy; }
    }
}

void draw_box(const AxisAlignedBoundingBox& b, Color color, bool filled)
{
    const int x = static_cast<int>(b.min_x());
    const int y = static_cast<int>(b.min_y());
    const int w = static_cast<int>(b.max_x() - b.min_x());
    const int h = static_cast<int>(b.max_y() - b.min_y());
    if (filled)
        DrawRectangle(x, y, w, h, color);
    else
        DrawRectangleLines(x, y, w, h, color);
}

using Clock = std::chrono::steady_clock;
}  // namespace

int main()
{
    const int win = static_cast<int>(world_size);
    InitWindow(win, win, "Radar");
    SetTargetFPS(60);

    std::mt19937 rng(42);
    std::vector<Plane> planes = spawn(150, rng);
    bool show_grid = true;
    bool use_brute_force = false;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_G)) show_grid = !show_grid;
        if (IsKeyPressed(KEY_B)) use_brute_force = !use_brute_force;
        if (IsKeyPressed(KEY_UP))
            planes = spawn(std::min(20000, static_cast<int>(planes.size()) * 2), rng);
        if (IsKeyPressed(KEY_DOWN))
            planes = spawn(std::max(2, static_cast<int>(planes.size()) / 2), rng);

        step(planes, static_cast<double>(GetFrameTime()));

        const auto t0 = Clock::now();
        std::set<int> colliding;
        std::vector<AxisAlignedBoundingBox> regions;

        if (use_brute_force)
        {
            for (std::size_t i = 0; i < planes.size(); ++i)
                for (std::size_t j = i + 1; j < planes.size(); ++j)
                    if (collides(box_of(planes[i]), box_of(planes[j])))
                    {
                        colliding.insert(planes[i].id);
                        colliding.insert(planes[j].id);
                    }
        }
        else
        {
            Quadtree<int> qt(AxisAlignedBoundingBox(0, 0, world_size, world_size),
                             region_capacity);
            for (const Plane& p : planes)
                qt.insert(box_of(p), p.id);
            for (const Plane& p : planes)
                for (const auto& hit : qt.query_region(box_of(p)))
                    if (hit.meta != p.id)
                        colliding.insert(p.id);
            regions = qt.regions();
        }
        const double us =
            std::chrono::duration<double, std::micro>(Clock::now() - t0).count();

        BeginDrawing();
        ClearBackground(Color{0, 20, 0, 255});

        if (show_grid)
            for (const auto& r : regions)
                draw_box(r, Color{0, 90, 0, 255}, false);

        for (const Plane& p : planes)
        {
            const Color c = colliding.count(p.id) > 0 ? Color{255, 60, 60, 255}
                                                      : Color{80, 255, 80, 255};
            draw_box(box_of(p), c, true);
        }

        DrawText(TextFormat("%s | planes: %d | in danger: %d | check: %d us",
                            use_brute_force ? "BRUTE FORCE" : "QUADTREE",
                            static_cast<int>(planes.size()),
                            static_cast<int>(colliding.size()),
                            static_cast<int>(us)),
                 10, 10, 20, RAYWHITE);
        DrawText("G: grid | B: brute force | UP/DOWN: planes | ESC: quit",
                 10, win - 30, 18, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}