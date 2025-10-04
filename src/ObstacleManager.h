#pragma once
#include <vector>
#include <array>
#include "Obstacle.h"

class ObstacleManager {
public:
    std::vector<Obstacle> pool;
    void Init(int screenW, int screenH, const std::array<float,3>& lanes);
    void Update(float dt);
    void Draw() const;
    void TrySpawn(float dt);
    void Reset();

    // update on resize
    void UpdateLayout(int screenW, int screenH, const std::array<float,3>& lanes);

private:
    int screenWidth;
    int screenHeight;
    std::array<float,3> laneCenters;
    float spawnCooldown;
    float spawnTimer;
    float baseSpeed;
    int maxPool;
    float timeSinceStart;
    float groundY; // y-coordinate of the platform (upper boundary of the floor)
    Obstacle* GetFreeObstacle();
};
