#pragma once
#include "raylib.h"
#include <string>

enum class GameState;

class Resources {
public:
    Resources();
    ~Resources();

    // load assets (call once)
    void Init();

    // unload all
    void Unload();

    // play music for state (stops current and starts relevant one)
    void PlayMusicForState(GameState state, bool musicOn);

    // toggles music mute/unmute (if currently playing)
    void SetMusicEnabled(bool enabled);

    // play SFX by name (null-safe)
    void PlayClick(bool sfxOn);
    void PlayHover(bool sfxOn);
    void PlayJump(bool sfxOn);
    void PlayHit(bool sfxOn);
    void PlayCoin(bool sfxOn);
    void PlayGameOver(bool sfxOn);

    // needs to be called every frame to update music streaming
    void Update();

private:
    // music
    Music musicMenu;
    Music musicGame;
    Music musicPause;
    Music *currentMusic; // pointer to currently playing, or nullptr
    bool musicLoadedMenu;
    bool musicLoadedGame;
    bool musicLoadedPause;

    Sound sfxClick;
    Sound sfxHover;
    Sound sfxJump;
    Sound sfxHit;
    Sound sfxCoin;
    Sound sfxGameOver;
    bool sfxLoadedClick;
    bool sfxLoadedHover;
    bool sfxLoadedJump;
    bool sfxLoadedHit;
    bool sfxLoadedCoin;
    bool sfxLoadedGameOver;

    Music* getMusicForState(GameState state);
    void stopCurrentMusic();
    void safeLoadMusic(Music &m, const char* path, bool &loadedFlag);
    void safeLoadSound(Sound &s, const char* path, bool &loadedFlag);
};
