#pragma once
#include "raylib.h"

struct Obstacle {
    Rectangle rect;
    bool active;
    float speed; // vertical speed (px/sec)
    bool isCoin; // true -> coin collectible
    bool belowGround; // true if already passed the floor line (under the platform)

    Obstacle();
    void Init(float centerX, float topY, float w, float h, float spd, bool coin=false);
    void Update(float dt);
    void Draw() const;
    Rectangle GetHitbox() const;
};
