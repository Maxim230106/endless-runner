#include "Game.h"
#include "Resources.h"
#include <string>
#include <algorithm>

#ifndef APP_VERSION
#define APP_VERSION "???"
#endif

static const int SCORE_PER_SECOND = 200, COIN_SCORE = 1000;

static std::string FormatNumber(int value) {
    unsigned int v = (unsigned int)value;
    std::string s = std::to_string(v);
    std::string out;
    int cnt = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        out.push_back(s[i]);
        ++cnt;
        if (cnt == 3 && i != 0) {
            out.push_back('.');
            cnt = 0;
        }
    }
    std::reverse(out.begin(), out.end());
    return out;
}

Game::Game()
: screenWidth(900), screenHeight(600), state(GameState::MENU),
  menuSelected(0), musicOn(true), sfxOn(true), darkTheme(false),
  pauseSelected(0), gameoverSelected(0),
  score(0), lives(3), accumulator(0.0f),
  prevMenuSelected(-1), prevPauseSelected(-1), prevGameoverSelected(-1)
{}

void Game::Init(int screenW, int screenH) {
    screenWidth = screenW;
    screenHeight = screenH;
    RecalcLayout();

    float groundY = (float)(screenHeight - (screenHeight / 8));
    player.Init(laneCenters[1], laneCenters, 1, groundY, 48, 72);

    obstacles.Init(screenWidth, screenHeight, laneCenters);

    // resources (audio)
    res.Init();
    res.PlayMusicForState(GameState::MENU, musicOn);

    score = 0;
    lives = 3;
    state = GameState::MENU;
}

void Game::RecalcLayout() {
    screenWidth = GetScreenWidth();
    screenHeight = GetScreenHeight();

    laneCenters[0] = screenWidth * (1.0f/6.0f);
    laneCenters[1] = screenWidth * (3.0f/6.0f);
    laneCenters[2] = screenWidth * (5.0f/6.0f);

    int btnW = (int)(screenWidth * 0.28f);
    int btnH = (int)(screenHeight * 0.08f);
    float cx = screenWidth / 2.0f;

    btnStartRect = { cx - btnW/2.0f, screenHeight/2.0f - btnH - 12.0f, (float)btnW, (float)btnH };
    btnExitRect  = { cx - btnW/2.0f, screenHeight/2.0f + 4.0f, (float)btnW, (float)btnH };
    btnMusicRect = { cx - btnW/2.0f, screenHeight/2.0f + btnH + 20.0f, (float)btnW, (float)btnH };
    btnSfxRect   = { cx - btnW/2.0f, screenHeight/2.0f + btnH*2 + 28.0f, (float)btnW, (float)btnH };
    btnThemeRect = { cx - btnW/2.0f, screenHeight/2.0f + btnH*3 + 36.0f, (float)btnW, (float)btnH };

    float groundY = (float)(screenHeight - (screenHeight / 8));
    player.UpdateLayout(laneCenters, groundY);
    obstacles.UpdateLayout(screenWidth, screenHeight, laneCenters);
}

std::string Game::GetVersionString() const {
    std::string v = "v";
    v += APP_VERSION;
    return v;
}

void Game::HandleInput() {
    if (IsWindowResized()) RecalcLayout();

    Vector2 mpos = GetMousePosition();

    if (state == GameState::MENU) {
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            menuSelected = std::min(4, menuSelected + 1);
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            menuSelected = std::max(0, menuSelected - 1);
        }

        // mouse hover detection (which sets the selected index)
        if (CheckCollisionPointRec(mpos, btnStartRect)) menuSelected = 0;
        else if (CheckCollisionPointRec(mpos, btnExitRect)) menuSelected = 1;
        else if (CheckCollisionPointRec(mpos, btnMusicRect)) menuSelected = 2;
        else if (CheckCollisionPointRec(mpos, btnSfxRect)) menuSelected = 3;
        else if (CheckCollisionPointRec(mpos, btnThemeRect)) menuSelected = 4;

        // hover sound on selection change
        if (menuSelected != prevMenuSelected) {
            res.PlayHover(sfxOn);
            prevMenuSelected = menuSelected;
        }

        // mouse click: play click only if clicked inside a button
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mpos, btnStartRect)) {
                res.PlayClick(sfxOn);
                state = GameState::PLAY; score = 0; lives = 3; obstacles.Reset(); player.Reset();
                res.PlayMusicForState(GameState::PLAY, musicOn);
            } else if (CheckCollisionPointRec(mpos, btnExitRect)) {
                res.PlayClick(sfxOn);
                CloseWindow();
            } else if (CheckCollisionPointRec(mpos, btnMusicRect)) {
                res.PlayClick(sfxOn);
                musicOn = !musicOn;
                if (musicOn) res.PlayMusicForState(GameState::MENU, musicOn);
                else res.SetMusicEnabled(false);
            } else if (CheckCollisionPointRec(mpos, btnSfxRect)) {
                res.PlayClick(sfxOn);
                sfxOn = !sfxOn;
            } else if (CheckCollisionPointRec(mpos, btnThemeRect)) {
                res.PlayClick(sfxOn);
                darkTheme = !darkTheme;
            }
        }

        // Enter or Space activates selection
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            if (menuSelected == 0) {
                res.PlayClick(sfxOn);
                state = GameState::PLAY; score = 0; lives = 3; obstacles.Reset(); player.Reset(); res.PlayMusicForState(GameState::PLAY, musicOn);
            } else if (menuSelected == 1) {
                res.PlayClick(sfxOn);
                CloseWindow();
            } else if (menuSelected == 2) {
                res.PlayClick(sfxOn);
                musicOn = !musicOn;
                if (musicOn) res.PlayMusicForState(GameState::MENU, musicOn);
                else res.SetMusicEnabled(false);
            } else if (menuSelected == 3) {
                res.PlayClick(sfxOn);
                sfxOn = !sfxOn;
            } else if (menuSelected == 4) {
                res.PlayClick(sfxOn);
                darkTheme = !darkTheme;
            }
        }

        // Esc in menu -> exit app
        if (IsKeyPressed(KEY_ESCAPE)) CloseWindow();
    }
    else if (state == GameState::PLAY) {
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) { player.MoveLeft(); res.PlayHover(sfxOn); }
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) { player.MoveRight(); res.PlayHover(sfxOn); }

        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_SPACE)) {
            if (player.Jump()) res.PlayJump(sfxOn);
        }

        // Pause on Escape
        if (IsKeyPressed(KEY_ESCAPE)) {
            state = GameState::PAUSE;
            pauseSelected = 0;
            res.PlayMusicForState(GameState::PAUSE, musicOn);
        }
    }
    else if (state == GameState::PAUSE) {
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) pauseSelected = std::min(2, pauseSelected + 1);
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) pauseSelected = std::max(0, pauseSelected - 1);

        int bw = (int)(screenWidth * 0.26f);
        int bh = (int)(screenHeight * 0.08f);
        Rectangle rContinue = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 - bh - 10), (float)bw, (float)bh};
        Rectangle rRestart  = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2), (float)bw, (float)bh};
        Rectangle rMenu     = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 + bh + 10), (float)bw, (float)bh};

        Vector2 mpos = GetMousePosition();
        if (CheckCollisionPointRec(mpos, rContinue)) pauseSelected = 0;
        if (CheckCollisionPointRec(mpos, rRestart))  pauseSelected = 1;
        if (CheckCollisionPointRec(mpos, rMenu))     pauseSelected = 2;

        if (pauseSelected != prevPauseSelected) { res.PlayHover(sfxOn); prevPauseSelected = pauseSelected; }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mpos, rContinue)) {
                res.PlayClick(sfxOn);
                state = GameState::PLAY;
                res.PlayMusicForState(GameState::PLAY, musicOn);
            } else if (CheckCollisionPointRec(mpos, rRestart)) {
                res.PlayClick(sfxOn);
                state = GameState::PLAY; score = 0; lives = 3; obstacles.Reset(); player.Reset(); res.PlayMusicForState(GameState::PLAY, musicOn);
            } else if (CheckCollisionPointRec(mpos, rMenu)) {
                res.PlayClick(sfxOn);
                state = GameState::MENU; res.PlayMusicForState(GameState::MENU, musicOn);
            }
        }

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            res.PlayClick(sfxOn);
            if (pauseSelected == 0) { state = GameState::PLAY; res.PlayMusicForState(GameState::PLAY, musicOn); }
            else if (pauseSelected == 1) { state = GameState::PLAY; score = 0; lives = 3; obstacles.Reset(); player.Reset(); res.PlayMusicForState(GameState::PLAY, musicOn); }
            else if (pauseSelected == 2) { state = GameState::MENU; res.PlayMusicForState(GameState::MENU, musicOn); }
        }

        // Esc -> resume
        if (IsKeyPressed(KEY_ESCAPE)) {
            state = GameState::PLAY;
            res.PlayMusicForState(GameState::PLAY, musicOn);
        }
    }
    else if (state == GameState::GAMEOVER) {
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) gameoverSelected = std::min(1, gameoverSelected + 1);
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) gameoverSelected = std::max(0, gameoverSelected - 1);

        int bw = (int)(screenWidth * 0.26f);
        int bh = (int)(screenHeight * 0.08f);
        Rectangle rRestart  = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 + 40), (float)bw, (float)bh};
        Rectangle rMenu     = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 + 40 + bh + 10), (float)bw, (float)bh};

        Vector2 mpos = GetMousePosition();
        if (CheckCollisionPointRec(mpos, rRestart)) gameoverSelected = 0;
        if (CheckCollisionPointRec(mpos, rMenu))     gameoverSelected = 1;

        if (gameoverSelected != prevGameoverSelected) { res.PlayHover(sfxOn); prevGameoverSelected = gameoverSelected; }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mpos, rRestart)) {
                res.PlayClick(sfxOn);
                state = GameState::PLAY; score = 0; lives = 3; obstacles.Reset(); player.Reset(); res.PlayMusicForState(GameState::PLAY, musicOn);
            } else if (CheckCollisionPointRec(mpos, rMenu)) {
                res.PlayClick(sfxOn);
                state = GameState::MENU; res.PlayMusicForState(GameState::MENU, musicOn);
            }
        }

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            res.PlayClick(sfxOn);
            if (gameoverSelected == 0) { state = GameState::PLAY; score = 0; lives = 3; obstacles.Reset(); player.Reset(); res.PlayMusicForState(GameState::PLAY, musicOn); }
            else if (gameoverSelected == 1) { state = GameState::MENU; res.PlayMusicForState(GameState::MENU, musicOn); }
        }

        if (IsKeyPressed(KEY_ESCAPE)) {
            state = GameState::MENU;
            res.PlayMusicForState(GameState::MENU, musicOn);
        }
    }
}

void Game::Update() {
    float frameTime = GetFrameTime();
    accumulator += frameTime;
    while (accumulator >= FIXED_DT) {
        if (state == GameState::PLAY) UpdatePhysics(FIXED_DT);
        accumulator -= FIXED_DT;
    }

    // update music stream
    res.Update();
}

void Game::UpdatePhysics(float dt) {
    player.Update(dt);
    obstacles.Update(dt);

    float groundY = (float)(screenHeight - (screenHeight / 8));

    for (auto &o : obstacles.pool) {
        if (!o.active) continue;

        // check only if above platform
        bool abovePlatform = (o.rect.y + o.rect.height) <= groundY;

        if (!abovePlatform) continue;

        if (o.isCoin) {
            if (CheckCollisionRecs(player.GetHitbox(), o.GetHitbox())) {
                o.active = false;
                score += COIN_SCORE;
                res.PlayCoin(sfxOn);
            }
        } else {
            if (CheckCollisionRecs(player.GetHitbox(), o.GetHitbox())) {
                if (!player.IsInvulnerable()) {
                    o.active = false;
                    lives--;
                    res.PlayHit(sfxOn);
                    if (lives <= 0) {
                        state = GameState::GAMEOVER;
                        gameoverSelected = 0;
                        prevGameoverSelected = -1;
                        res.PlayGameOver(sfxOn);
                        // stop background music so gameover doesn't auto-restart music
                        res.SetMusicEnabled(false);
                    }
                } else {
                    // invulnerable: ignore collision, DO NOT deactivate obstacle
                }
            }
        }
    }

    // score by time
    score += (int)(dt * (float)SCORE_PER_SECOND + 0.5f);

    obstacles.TrySpawn(dt);
}

void Game::Draw() {
    BeginDrawing();

    // choose background based on theme
    Color bg = darkTheme ? (Color){18,18,18,255} : RAYWHITE;
    ClearBackground(bg);

    switch (state) {
        case GameState::MENU: DrawMenu(); break;
        case GameState::PLAY: DrawPlay(); break;
        case GameState::PAUSE: DrawPlay(); DrawPauseOverlay(); break;
        case GameState::GAMEOVER: DrawPlay(); DrawGameOver(); break;
    }

    // Version only in menu
    if (state == GameState::MENU) {
        std::string ver = GetVersionString() + ", Maxim Bakhtin, 2025";
        int fontSize = std::max(20, screenHeight / 36);
        int tx = MeasureText(ver.c_str(), fontSize);
        DrawText(ver.c_str(), screenWidth - tx - 12, screenHeight - fontSize - 10, fontSize, DARKGRAY);
    }

    EndDrawing();
}

void Game::DrawMenu() {
    // colors depend on theme
    Color bg = darkTheme ? (Color){18,18,18,255} : RAYWHITE;
    Color txt = darkTheme ? RAYWHITE : BLACK;
    Color normal = darkTheme ? (Color){70,70,70,255} : LIGHTGRAY;
    Color hover  = darkTheme ? (Color){100,100,150,255} : SKYBLUE;
    Color select = ORANGE;

    // title
    int titleSize = std::max(80, screenHeight / 16);
    const char* title = "Endless Runner";
    int tw = MeasureText(title, titleSize);
    DrawText(title, screenWidth/2 - tw/2, screenHeight/6, titleSize, txt);

    Vector2 mpos = GetMousePosition();
    bool hStart = CheckCollisionPointRec(mpos, btnStartRect);
    bool hExit  = CheckCollisionPointRec(mpos, btnExitRect);
    bool hMusic = CheckCollisionPointRec(mpos, btnMusicRect);
    bool hSfx   = CheckCollisionPointRec(mpos, btnSfxRect);
    bool hTheme = CheckCollisionPointRec(mpos, btnThemeRect);

    Color cStart = (menuSelected==0) ? select : (hStart ? hover : normal);
    Color cExit  = (menuSelected==1) ? select : (hExit  ? hover : normal);
    Color cMusic = (menuSelected==2) ? select : (hMusic ? hover : normal);
    Color cSfx   = (menuSelected==3) ? select : (hSfx   ? hover : normal);
    Color cTheme = (menuSelected==4) ? select : (hTheme ? hover : normal);

    int btnText = std::max(20, screenHeight / 30);

    DrawRectangleRec(btnStartRect, cStart);
    DrawRectangleLinesEx(btnStartRect, 2, BLACK);
    DrawText("START", (int)(btnStartRect.x + btnStartRect.width/2 - MeasureText("START", btnText)/2),
             (int)(btnStartRect.y + btnStartRect.height/2 - btnText/2), btnText, txt);

    DrawRectangleRec(btnExitRect, cExit);
    DrawRectangleLinesEx(btnExitRect, 2, BLACK);
    DrawText("EXIT", (int)(btnExitRect.x + btnExitRect.width/2 - MeasureText("EXIT", btnText)/2),
             (int)(btnExitRect.y + btnExitRect.height/2 - btnText/2), btnText, txt);

    DrawRectangleRec(btnMusicRect, cMusic);
    DrawRectangleLinesEx(btnMusicRect, 2, BLACK);
    DrawText(musicOn ? "MUSIC: ON" : "MUSIC: OFF",
             (int)(btnMusicRect.x + btnMusicRect.width/2 - MeasureText(musicOn ? "MUSIC: ON" : "MUSIC: OFF", btnText)/2),
             (int)(btnMusicRect.y + btnMusicRect.height/2 - btnText/2), btnText, txt);

    DrawRectangleRec(btnSfxRect, cSfx);
    DrawRectangleLinesEx(btnSfxRect, 2, BLACK);
    DrawText(sfxOn ? "SFX: ON" : "SFX: OFF",
             (int)(btnSfxRect.x + btnSfxRect.width/2 - MeasureText(sfxOn ? "SFX: ON" : "SFX: OFF", btnText)/2),
             (int)(btnSfxRect.y + btnSfxRect.height/2 - btnText/2), btnText, txt);

    // Theme button label
    const char* themeLabel = darkTheme ? "THEME: DARK" : "THEME: LIGHT";
    DrawRectangleRec(btnThemeRect, cTheme);
    DrawRectangleLinesEx(btnThemeRect, 2, BLACK);
    DrawText(themeLabel,
             (int)(btnThemeRect.x + btnThemeRect.width/2 - MeasureText(themeLabel, btnText)/2),
             (int)(btnThemeRect.y + btnThemeRect.height/2 - btnText/2), btnText, txt);
}

void Game::DrawPlay() {
    // colors by theme
    Color laneBg = darkTheme ? (Color){28,28,28,255} : Fade(LIGHTGRAY, 0.06f);
    Color sepCol = darkTheme ? (Color){60,60,60,255} : Fade(LIGHTGRAY, 0.5f);
    Color platformCol = darkTheme ? (Color){45,45,45,255} : LIGHTGRAY;
    Color hudText = darkTheme ? RAYWHITE : BLACK;

    // lane backgrounds
    for (int i = 0; i < 3; ++i) {
        float left = (i==0) ? 0 : laneCenters[i] - (screenWidth/6.0f);
        float right = (i==2) ? (float)screenWidth : laneCenters[i] + (screenWidth/6.0f);
        Rectangle laneRect = { left, 0, right - left, (float)screenHeight };
        DrawRectangleRec(laneRect, laneBg);
    }

    // separators
    for (int i = 1; i < 3; ++i) {
        float x = screenWidth * (float(i)/3.0f);
        DrawLineEx({x, 0}, {x, (float)screenHeight}, 2.0f, sepCol);
    }

    // DRAW obstacles FIRST so that platform can visually cover them when they pass below
    obstacles.Draw();

    // draw platform (opaque) AFTER obstacles so objects appear under it
    float platformH = (float)(screenHeight/8);
    DrawRectangle(0, screenHeight - (int)platformH, screenWidth, (int)platformH, platformCol);

    // draw control help text on platform (bottom-left)
    int ctrlFont = std::max(20, screenHeight / 40); // scaled font size
    float paddingX = 12.0f;
    float paddingY = 8.0f;
    float lineSpacing = (float)(ctrlFont + 6);

    const char* line1 = "Move lane: <-/->, A/D.";
    const char* line2 = "Jump: ^, W, Space";
    const char* line3 = "Pause: Esc";

    float textX = paddingX;
    float textY = (float)(screenHeight - platformH) + paddingY;

    DrawText(line1, (int)textX, (int)textY, ctrlFont, hudText);
    DrawText(line2, (int)textX, (int)(textY + lineSpacing), ctrlFont, hudText);
    DrawText(line3, (int)textX, (int)(textY + lineSpacing * 2), ctrlFont, hudText);

    // draw player ON TOP of platform
    player.Draw();

    // HUD (score, lives)
    int fontSize = std::max(20, screenHeight/32);
    std::string scoreStr = "Score: " + FormatNumber(score);
    DrawText(scoreStr.c_str(), 16, 12, fontSize, hudText);
    DrawText(TextFormat("Lives: %d", lives), 16, 12 + fontSize + 8, fontSize, RED);
}

void Game::DrawPauseOverlay() {
    // colors by theme
    Color overlay = darkTheme ? Fade(BLACK, 0.6f) : Fade(BLACK, 0.5f);
    DrawRectangle(0, 0, screenWidth, screenHeight, overlay);

    int titleSize = std::max(60, screenHeight / 16);
    Color txt = darkTheme ? RAYWHITE : WHITE;
    DrawText("PAUSED", screenWidth/2 - MeasureText("PAUSED", titleSize)/2, screenHeight/4, titleSize, txt);

    int bw = (int)(screenWidth * 0.26f);
    int bh = (int)(screenHeight * 0.08f);
    Rectangle rContinue = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 - bh - 10), (float)bw, (float)bh};
    Rectangle rRestart  = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2), (float)bw, (float)bh};
    Rectangle rMenu     = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 + bh + 10), (float)bw, (float)bh};

    Rectangle arr[3] = {rContinue, rRestart, rMenu};
    const char* labels[3] = {"Continue", "Restart", "Menu"};

    for (int i = 0; i < 3; ++i) {
        Color c = (pauseSelected == i) ? ORANGE : LIGHTGRAY;
        DrawRectangleRec(arr[i], c);
        DrawRectangleLinesEx(arr[i], 2, BLACK);
        int fs = std::max(25, screenHeight / 36);
        DrawText(labels[i], (int)(arr[i].x + arr[i].width/2 - MeasureText(labels[i], fs)/2),
                 (int)(arr[i].y + arr[i].height/2 - fs/2), fs, BLACK);
    }
}

void Game::DrawGameOver() {
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));
    int titleSize = std::max(60, screenHeight / 14);
    DrawText("GAME OVER", screenWidth/2 - MeasureText("GAME OVER", titleSize)/2, screenHeight/6, titleSize, RED);

    int fs = std::max(30, screenHeight / 30);
    std::string finalScore = "Score: " + FormatNumber(score);
    int tx = MeasureText(finalScore.c_str(), fs);
    DrawText(finalScore.c_str(), screenWidth/2 - tx/2, screenHeight/3, fs, WHITE);

    int bw = (int)(screenWidth * 0.26f);
    int bh = (int)(screenHeight * 0.08f);
    Rectangle rRestart  = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 + 40), (float)bw, (float)bh};
    Rectangle rMenu     = {(float)(screenWidth/2 - bw/2), (float)(screenHeight/2 + 40 + bh + 10), (float)bw, (float)bh};

    Color cRestart = (gameoverSelected == 0) ? ORANGE : LIGHTGRAY;
    Color cMenu    = (gameoverSelected == 1) ? ORANGE : LIGHTGRAY;

    DrawRectangleRec(rRestart, cRestart);
    DrawRectangleLinesEx(rRestart, 2, BLACK);
    DrawText("Restart", (int)(rRestart.x + rRestart.width/2 - MeasureText("Restart", fs)/2),
             (int)(rRestart.y + rRestart.height/2 - fs/2), fs, BLACK);

    DrawRectangleRec(rMenu, cMenu);
    DrawRectangleLinesEx(rMenu, 2, BLACK);
    DrawText("Menu", (int)(rMenu.x + rMenu.width/2 - MeasureText("Menu", fs)/2),
             (int)(rMenu.y + rMenu.height/2 - fs/2), fs, BLACK);
}

void Game::Unload() {
    res.Unload();
}
