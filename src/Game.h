#pragma once
#include "raylib.h"
#include "Player.h"
#include "ObstacleManager.h"
#include "Resources.h"
#include <array>
#include <string>

enum class GameState { MENU, PLAY, PAUSE, GAMEOVER };

class Game {
public:
    Game();
    void Init(int screenW, int screenH);
    void HandleInput();
    void Update();
    void Draw();
    void Unload();

private:
    int screenWidth;
    int screenHeight;

    GameState state;
    Player player;
    ObstacleManager obstacles;
    Resources res;

    std::array<float,3> laneCenters; // X-coordinates of track centers

    int menuSelected; // 0 = Start, 1 = Exit, 2 = Music, 3 = SFX, 4 = Theme
    Rectangle btnStartRect;
    Rectangle btnExitRect;
    Rectangle btnMusicRect;
    Rectangle btnSfxRect;
    Rectangle btnThemeRect;
    bool musicOn;
    bool sfxOn;
    bool darkTheme;

    // remember prev selection for hover sound
    int prevMenuSelected;
    int prevPauseSelected;
    int prevGameoverSelected;

    int pauseSelected; // 0 = Continue, 1 = Restart, 2 = Menu

    int gameoverSelected; // 0 = Restart, 1 = Menu

    int score;
    int lives;

    float accumulator;
    const float FIXED_DT = 1.0f / 60.0f;

    void RecalcLayout();
    void UpdatePhysics(float dt);
    void DrawMenu();
    void DrawPlay();
    void DrawPauseOverlay();
    void DrawGameOver();

    std::string GetVersionString() const;
};
