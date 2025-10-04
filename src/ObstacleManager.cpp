#include "ObstacleManager.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

void ObstacleManager::Init(int screenW, int screenH, const std::array<float,3>& lanes) {
    screenWidth = screenW;
    screenHeight = screenH;
    laneCenters = lanes;
    std::srand((unsigned)time(nullptr));
    baseSpeed = (float)std::max(160.0f, screenHeight * 0.36f / 1.0f);
    spawnCooldown = 1.2f;
    spawnTimer = spawnCooldown;
    maxPool = 36;
    pool.clear();
    pool.resize(maxPool);
    timeSinceStart = 0.0f;
    groundY = (float)(screenHeight - (screenHeight / 8));
}

void ObstacleManager::UpdateLayout(int screenW, int screenH, const std::array<float,3>& lanes) {
    screenWidth = screenW;
    screenHeight = screenH;
    laneCenters = lanes;
    baseSpeed = (float)std::max(160.0f, screenHeight * 0.36f / 1.0f);
    groundY = (float)(screenHeight - (screenHeight / 8));
}

void ObstacleManager::Reset() {
    for (auto &o : pool) { o.active = false; o.belowGround = false; }
    spawnTimer = spawnCooldown;
    timeSinceStart = 0.0f;
}

Obstacle* ObstacleManager::GetFreeObstacle() {
    for (auto &o : pool) if (!o.active) return &o;
    return nullptr;
}

void ObstacleManager::TrySpawn(float dt) {
    spawnTimer -= dt;
    timeSinceStart += dt;

    float difficultyFactor = 1.0f + timeSinceStart / 45.0f;
    float curCooldown = spawnCooldown / difficultyFactor;
    if (curCooldown < 0.35f) curCooldown = 0.35f;

    if (spawnTimer <= 0.0f) {
        Obstacle* o = GetFreeObstacle();
        if (o) {
            int lane = std::rand() % 3;
            float laneWidth = (float)(screenWidth) / 3.0f;

            // width ~90% of the track (fixed)
            float w = laneWidth * 0.9f;

            // height - a little less, with slight variation:
            // base 5% of screen height + random part up to ~6% => total ~5..11%
            float hFactor = 0.05f + (std::rand() % 7) / 100.0f; // 0.05 .. 0.12 (approximately)
            float h = (float)(screenHeight) * hFactor;
            // protection against too low height
            h = std::max(h, laneWidth * 0.12f);

            float topY = -h - 10.0f;
            float centerX = laneCenters[lane];
            float spd = baseSpeed * difficultyFactor * (0.9f + (std::rand() % 21) / 100.0f);

            bool coin = (std::rand() % 10 == 0);
            if (coin) {
                float cw = laneWidth * 0.35f;
                float ch = cw;
                o->Init(centerX, topY, cw, ch, spd * 0.8f, true);
            } else {
                o->Init(centerX, topY, w, h, spd, false);
            }
        }
        spawnTimer = curCooldown;
    }
}

void ObstacleManager::Update(float dt) {
    for (auto &o : pool) {
        if (!o.active) continue;

        o.Update(dt);

        // set belowGround flag when object crosses top of platform (visual pass under)
        if (o.rect.y >= groundY) {
            o.belowGround = true;
        } else {
            o.belowGround = false;
        }

        // safety deactivation (when far below screen)
        if (o.rect.y > screenHeight + 80) o.active = false;
    }
}

void ObstacleManager::Draw() const {
    for (const auto &o : pool) if (o.active) o.Draw();
}
