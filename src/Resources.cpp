#include "Resources.h"
#include "Game.h"
#include <cstring>

Resources::Resources()
: musicMenu{}, musicGame{}, musicPause{}, currentMusic(nullptr),
  musicLoadedMenu(false), musicLoadedGame(false), musicLoadedPause(false),
  sfxClick{}, sfxHover{}, sfxJump{}, sfxHit{}, sfxCoin{}, sfxGameOver{},
  sfxLoadedClick(false), sfxLoadedHover(false), sfxLoadedJump(false),
  sfxLoadedHit(false), sfxLoadedCoin(false), sfxLoadedGameOver(false)
{}

Resources::~Resources() {
    Unload();
}

static bool fileExists(const char* path) {
    return FileExists(path) != 0;
}

void Resources::safeLoadMusic(Music &m, const char* path, bool &loadedFlag) {
    if (fileExists(path)) {
        m = LoadMusicStream(path);
        loadedFlag = true;
    } else {
        loadedFlag = false;
    }
}

void Resources::safeLoadSound(Sound &s, const char* path, bool &loadedFlag) {
    if (fileExists(path)) {
        s = LoadSound(path);
        loadedFlag = true;
    } else {
        loadedFlag = false;
    }
}

void Resources::Init() {
    // music and sfx files (paths relative to exec)
    safeLoadMusic(musicMenu, "assets/music/menu.ogg", musicLoadedMenu);
    safeLoadMusic(musicGame, "assets/music/game.ogg", musicLoadedGame);
    safeLoadMusic(musicPause, "assets/music/pause.ogg", musicLoadedPause);

    safeLoadSound(sfxClick, "assets/sfx/click.mp3", sfxLoadedClick);
    safeLoadSound(sfxHover, "assets/sfx/hover.mp3", sfxLoadedHover);
    safeLoadSound(sfxJump,  "assets/sfx/jump.mp3",  sfxLoadedJump);
    safeLoadSound(sfxHit,   "assets/sfx/hit.mp3",   sfxLoadedHit);
    safeLoadSound(sfxCoin,  "assets/sfx/coin.mp3",  sfxLoadedCoin);
    safeLoadSound(sfxGameOver, "assets/sfx/gameover.mp3", sfxLoadedGameOver);

    currentMusic = nullptr;
}

void Resources::Unload() {
    if (musicLoadedMenu) { StopMusicStream(musicMenu); UnloadMusicStream(musicMenu); musicLoadedMenu = false; }
    if (musicLoadedGame) { StopMusicStream(musicGame); UnloadMusicStream(musicGame); musicLoadedGame = false; }
    if (musicLoadedPause){ StopMusicStream(musicPause); UnloadMusicStream(musicPause); musicLoadedPause = false; }
    currentMusic = nullptr;

    if (sfxLoadedClick) UnloadSound(sfxClick);
    if (sfxLoadedHover) UnloadSound(sfxHover);
    if (sfxLoadedJump) UnloadSound(sfxJump);
    if (sfxLoadedHit) UnloadSound(sfxHit);
    if (sfxLoadedCoin) UnloadSound(sfxCoin);
    if (sfxLoadedGameOver) UnloadSound(sfxGameOver);

    sfxLoadedClick = sfxLoadedHover = sfxLoadedJump = sfxLoadedHit = sfxLoadedCoin = sfxLoadedGameOver = false;
}

Music* Resources::getMusicForState(GameState state) {
    switch (state) {
        case GameState::MENU:  return (musicLoadedMenu ? &musicMenu : nullptr);
        case GameState::PLAY:  return (musicLoadedGame ? &musicGame : nullptr);
        case GameState::PAUSE: return (musicLoadedPause? &musicPause: nullptr);
        default: return nullptr;
    }
}

void Resources::stopCurrentMusic() {
    if (currentMusic) {
        PauseMusicStream(*currentMusic);
        StopMusicStream(*currentMusic);
        currentMusic = nullptr;
    }
}

void Resources::PlayMusicForState(GameState state, bool musicOn) {
    stopCurrentMusic();
    if (!musicOn) return;

    Music* m = getMusicForState(state);
    if (m) {
        currentMusic = m;
        StopMusicStream(*currentMusic); // ensure reset
        PlayMusicStream(*currentMusic);
        // correctly pass Music and volume to SetMusicVolume
        SetMusicVolume(*currentMusic, 1.0f);
    } else {
        currentMusic = nullptr;
    }
}

void Resources::SetMusicEnabled(bool enabled) {
    if (!enabled) {
        stopCurrentMusic();
    } else {
        // caller should call PlayMusicForState to resume the correct track
    }
}

void Resources::Update() {
    if (currentMusic) {
        UpdateMusicStream(*currentMusic);
    }
}

void Resources::PlayClick(bool sfxOn) { if (sfxOn && sfxLoadedClick) PlaySound(sfxClick); }
void Resources::PlayHover(bool sfxOn) { if (sfxOn && sfxLoadedHover) PlaySound(sfxHover); }
void Resources::PlayJump(bool sfxOn)  { if (sfxOn && sfxLoadedJump)  PlaySound(sfxJump);  }
void Resources::PlayHit(bool sfxOn)   { if (sfxOn && sfxLoadedHit)   PlaySound(sfxHit);   }
void Resources::PlayCoin(bool sfxOn)  { if (sfxOn && sfxLoadedCoin)  PlaySound(sfxCoin);  }
void Resources::PlayGameOver(bool sfxOn) { if (sfxOn && sfxLoadedGameOver) PlaySound(sfxGameOver); }
