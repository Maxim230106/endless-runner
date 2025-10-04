#include "Player.h"
#include <cmath>
#include <algorithm>

Player::Player()
: laneIndex(1), targetX(0), x(0), y(0), velocity{0,0},
  width(48), height(48), groundY(0),
  invulnerable(false), jumpTimer(0), visualYoffset(0),
  laneMoveSpeed(1200.0f) // default; will be recomputed in Init/UpdateLayout
{
    laneCenters = {0.0f, 0.0f, 0.0f};
}

static int ComputePlayerSizeFromLanes(const std::array<float,3>& lanes) {
    // lane spacing (distance between neighboring centers) ~ screenWidth/3
    float laneWidth = std::fabs(lanes[1] - lanes[0]);
    // choose player size as 35..45% of lane width
    int s = (int)std::round(laneWidth * 0.40f);
    // clamp to reasonable bounds
    s = std::max(20, std::min(s, 256));
    return s;
}

static float ComputeLaneMoveSpeedFromLanes(const std::array<float,3>& lanes, float laneSwitchTime, float minSpeed, float maxSpeed) {
    float laneWidth = std::fabs(lanes[1] - lanes[0]);
    if (laneSwitchTime <= 0.0f) laneSwitchTime = 0.12f;
    float speed = laneWidth / laneSwitchTime;
    if (speed < minSpeed) speed = minSpeed;
    if (speed > maxSpeed) speed = maxSpeed;
    return speed;
}

void Player::Init(float centerX, const std::array<float,3>& lanes, int startLane, float groundY_, int w, int h) {
    laneCenters = lanes;
    laneIndex = std::clamp(startLane, 0, 2);
    targetX = laneCenters[laneIndex];
    x = targetX;
    groundY = groundY_;
    y = groundY;
    // compute size dynamically from lanes (ignore supplied w/h to enable responsive scaling)
    int s = ComputePlayerSizeFromLanes(lanes);
    width = s;
    height = s;
    velocity = {0,0};
    invulnerable = false;
    jumpTimer = 0.0f;
    visualYoffset = 0.0f;
    // compute lane move speed so switching time is approximately constant
    laneMoveSpeed = ComputeLaneMoveSpeedFromLanes(lanes, laneSwitchTime, minLaneSpeed, maxLaneSpeed);
}

void Player::UpdateLayout(const std::array<float,3>& lanes, float groundY_) {
    laneCenters = lanes;
    targetX = laneCenters[laneIndex];
    x = targetX;
    groundY = groundY_;
    y = groundY;
    // recompute size when layout changes (window resize)
    int s = ComputePlayerSizeFromLanes(lanes);
    width = s;
    height = s;
    // recompute laneMoveSpeed to keep travel time consistent
    laneMoveSpeed = ComputeLaneMoveSpeedFromLanes(lanes, laneSwitchTime, minLaneSpeed, maxLaneSpeed);
}

void Player::Reset() {
    laneIndex = 1;
    targetX = laneCenters[laneIndex];
    x = targetX;
    y = groundY;
    velocity = {0,0};
    invulnerable = false;
    jumpTimer = 0.0f;
    visualYoffset = 0.0f;
    // recompute size and speed in case lanes changed since last init
    int s = ComputePlayerSizeFromLanes(laneCenters);
    width = s;
    height = s;
    laneMoveSpeed = ComputeLaneMoveSpeedFromLanes(laneCenters, laneSwitchTime, minLaneSpeed, maxLaneSpeed);
}

void Player::MoveLeft() {
    if (laneIndex > 0) {
        laneIndex--;
        targetX = laneCenters[laneIndex];
    }
}

void Player::MoveRight() {
    if (laneIndex < 2) {
        laneIndex++;
        targetX = laneCenters[laneIndex];
    }
}

bool Player::Jump() {
    // jump: set temporary invulnerability, no vertical movement
    if (!invulnerable) {
        invulnerable = true;
        jumpTimer = jumpDuration;
        return true;
    }
    return false;
}

void Player::Update(float dt) {
    // smooth move in X to targetX using laneMoveSpeed (px/sec)
    float dx = targetX - x;
    if (std::fabs(dx) > 0.5f) {
        float move = std::copysign(std::min(std::fabs(dx), laneMoveSpeed * dt), dx);
        x += move;
    } else {
        x = targetX;
    }

    if (invulnerable) {
        jumpTimer -= dt;
        if (jumpTimer <= 0.0f) {
            invulnerable = false;
            jumpTimer = 0.0f;
        }
    }

    visualYoffset = 0.0f;
}

void Player::Draw() const {
    float drawY = y; // no vertical offset
    Rectangle r = { x - width/2.0f, drawY - height, (float)width, (float)height };

    Color fill = invulnerable ? GREEN : BLUE;
    DrawRectangleRec(r, fill);
    DrawRectangleLinesEx(r, 2, BLACK);

    Rectangle hb = GetHitbox();
    DrawRectangleLinesEx(hb, 1, invulnerable ? LIME : RED);
}

Rectangle Player::GetHitbox() const {
    return { x - width/2.0f, y - height, (float)width, (float)height };
}
