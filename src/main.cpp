#include "raylib.h"
#include "Game.h"

int main() {
    const int screenW = 1024;
    const int screenH = 768;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenW, screenH, "Endless Runner v" APP_VERSION);

    const char* iconPath = "assets/icon.png";
    if (FileExists(iconPath)) {
        Image icon = LoadImage(iconPath);
        if (icon.data && icon.width > 0 && icon.height > 0) {
            SetWindowIcon(icon); // set icon for the window
            UnloadImage(icon);   // free image memory
        } else {
            // load failed
        }
    } else {
        // file not found
    }

    SetExitKey(KEY_NULL);

    InitAudioDevice();
    SetTargetFPS(60);

    Game game;
    game.Init(screenW, screenH);

    while (!WindowShouldClose()) {
        game.HandleInput();
        game.Update();
        game.Draw();
    }

    game.Unload();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
