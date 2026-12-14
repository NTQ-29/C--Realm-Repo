#include "raylib.h"
#include <vector>
#include <cmath>

struct Body {
    Vector2 pos;
    Vector2 vel;
    Vector2 acc;
    float mass;
    float radius;
    Color color;
};

int main() {
    const int screenWidth = 1000;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "2D N-Body Orbital Simulation");
    SetTargetFPS(60);

    // Simulation constants (scaled for visual stability)
    const float G = 150.0f;
    const float softening = 25.0f; // Prevents infinite force on close encounters
    const float dt = 0.016f;       // Fixed time step (~60 FPS)

    std::vector<Body> bodies;

    // 1. Create a massive central star
    Vector2 center = { screenWidth / 2.0f, screenHeight / 2.0f };
    bodies.push_back({ center, {0.0f, 0.0f}, {0.0f, 0.0f}, 2000.0f, 14.0f, GOLD });

    // 2. Spawn 150 orbiting bodies in a disk
    for (int i = 0; i < 150; i++) {
        float angle = GetRandomValue(0, 360) * DEG2RAD;
        float dist = GetRandomValue(80, 350);

        Vector2 pos = {
            center.x + cosf(angle) * dist,
            center.y + sinf(angle) * dist
        };

        // Calculate orbital speed: v = sqrt(G * M / r)
        float speed = sqrtf((G * bodies[0].mass) / dist);

        // Velocity vector perpendicular to the radius vector for circular orbit
        Vector2 vel = {
            -sinf(angle) * speed,
             cosf(angle) * speed
        };

        float mass = GetRandomValue(1, 5);
        float radius = 1.5f + (mass * 0.4f);
        Color color = (i % 2 == 0) ? SKYBLUE : RAYWHITE;

        bodies.push_back({ pos, vel, {0.0f, 0.0f}, mass, radius, color });
    }

    while (!WindowShouldClose()) {
        // --- PHYSICS UPDATE ---
        // Reset accelerations
        for (auto& b : bodies) {
            b.acc = { 0.0f, 0.0f };
        }

        // Calculate pairwise gravitational forces (O(N^2) complexity)
        for (size_t i = 0; i < bodies.size(); i++) {
            for (size_t j = i + 1; j < bodies.size(); j++) {
                float dx = bodies[j].pos.x - bodies[i].pos.x;
                float dy = bodies[j].pos.y - bodies[i].pos.y;
                float distSq = dx * dx + dy * dy + softening;
                float dist = sqrtf(distSq);

                // Force magnitude divided by distance to normalize direction vector
                float forceOverDist = (G * bodies[i].mass * bodies[j].mass) / (distSq * dist);

                float fx = forceOverDist * dx;
                float fy = forceOverDist * dy;

                // Newton's 3rd Law: equal and opposite acceleration (a = F / m)
                bodies[i].acc.x += fx / bodies[i].mass;
                bodies[i].acc.y += fy / bodies[i].mass;

                bodies[j].acc.x -= fx / bodies[j].mass;
                bodies[j].acc.y -= fy / bodies[j].mass;
            }
        }

        // Integrate velocity and position (Symplectic Euler)
        for (auto& b : bodies) {
            b.vel.x += b.acc.x * dt;
            b.vel.y += b.acc.y * dt;

            b.pos.x += b.vel.x * dt;
            b.pos.y += b.vel.y * dt;
        }

        // --- RENDER ---
        BeginDrawing();
        ClearBackground(BLACK);

        for (const auto& b : bodies) {
            DrawCircleV(b.pos, b.radius, b.color);
        }

        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

