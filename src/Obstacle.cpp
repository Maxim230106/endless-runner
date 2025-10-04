#include "Obstacle.h"
#include <algorithm>

Obstacle::Obstacle() : rect{0,0,0,0}, active(false), speed(200.0f), isCoin(false), belowGround(false) {}

void Obstacle::Init(float centerX, float topY, float w, float h, float spd, bool coin) {
    rect.width = w;
    rect.height = h;
    rect.x = centerX - w/2.0f;
    rect.y = topY;
    speed = spd;
    active = true;
    isCoin = coin;
    belowGround = false;
}

void Obstacle::Update(float dt) {
    if (!active) return;
    rect.y += speed * dt;
}

void Obstacle::Draw() const {
    if (!active) return;

    if (isCoin) {
        Vector2 center = { rect.x + rect.width*0.5f, rect.y + rect.height*0.5f };
        float r = std::min(rect.width, rect.height) * 0.5f;
        DrawCircleV(center, r, (Color){255,215,0,255});
        DrawCircleLines((int)center.x, (int)center.y, r, (Color){200,140,0,255});
    } else {
        Rectangle r = rect;

        DrawRectangleRec(r, (Color){220,30,30,255});
        DrawRectangleLinesEx(r, 2.0f, (Color){10,10,10,255});
    }
}

Rectangle Obstacle::GetHitbox() const {
    return rect;
}
