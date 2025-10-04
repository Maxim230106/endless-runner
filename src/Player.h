#pragma once
#include "raylib.h"
#include <array>

class Player {
public:
    Player();

    // centerX = initial center x; lanes = centers for 3 lanes; startLane = 0..2; groundY - base y (foot), w/h size
    void Init(float centerX, const std::array<float,3>& lanes, int startLane, float groundY_, int w, int h);

    // call when window resized or lanes changed
    void UpdateLayout(const std::array<float,3>& lanes, float groundY_);

    void Update(float dt);
    void Draw() const;

    void MoveLeft();
    void MoveRight();
    bool Jump(); // returns true if jump started (for playing sound)
    void Reset();

    Rectangle GetHitbox() const;
    bool IsInvulnerable() const { return invulnerable; }

private:
    std::array<float,3> laneCenters;
    int laneIndex;
    float targetX;
    float x; // current center x
    float y; // baseline (foot y)
    Vector2 velocity;

    int width;
    int height;
    float groundY;

    // jump-as-invulnerability
    bool invulnerable;
    float jumpTimer;
    const float jumpDuration = 0.7f; // seconds of "jump" invulnerability

    // smooth lane move: computed based on lane width so motion time is consistent
    float laneMoveSpeed; // px/sec, computed at layout time

    // desired time to switch lanes (seconds)
    const float laneSwitchTime = 0.12f; // tweak this to make transitions faster/slower

    // clamp speeds
    const float minLaneSpeed = 300.0f;
    const float maxLaneSpeed = 3000.0f;

    // physics (visual)
    float visualYoffset; // not used for height now; kept for future if needed
};
