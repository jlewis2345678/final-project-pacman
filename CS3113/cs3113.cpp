#include "cs3113.h"

#include <stdexcept>

namespace
{
    int gLives = 3;
    GameDifficulty gGameDifficulty = NORMAL;

    Sound gDeathSound{};
    Sound gMunchSounds[2]{};
    Sound gStartSound{};
    Sound gWipeSound{};
    const char *LEVEL_MUSIC_PATHS[] = {
        "assets/game/Audio/take_on_me.mp3",
        "assets/game/Audio/i_run_so_far_away.mp3",
        "assets/game/Audio/the_forest.mp3"};
    Music gGameMusic[3]{};
    Music gWinMusic{};
    int gPlayingGameMusicIndex = -1;
    bool gWinMusicPlaying = false;
    int gNextMunch = 0;

    Sound loadSound(const char *path)
    {
        Sound sound = LoadSound(path);
        if (sound.frameCount == 0)
            throw std::runtime_error(std::string("Failed to load audio: ") + path);
        return sound;
    }

    Music loadMusic(const char *path)
    {
        Music music = LoadMusicStream(path);
        if (music.stream.buffer == nullptr)
            throw std::runtime_error(std::string("Failed to load music: ") + path);
        return music;
    }

    void stopMusic(Music &music, bool &playing)
    {
        if (playing)
        {
            StopMusicStream(music);
            playing = false;
        }
    }

    void stopAllMusic()
    {
        if (gPlayingGameMusicIndex >= 0) {
            StopMusicStream(gGameMusic[gPlayingGameMusicIndex]);
            gPlayingGameMusicIndex = -1;
        }
        stopMusic(gWinMusic, gWinMusicPlaying);
    }
}

GameDifficulty getGameDifficulty()
{
    return gGameDifficulty;
}

void setGameDifficulty(GameDifficulty difficulty)
{
    gGameDifficulty = difficulty;
}

void initialiseGameAudio()
{
    gDeathSound = loadSound("assets/game/Audio/death.mp3");
    gMunchSounds[0] = loadSound("assets/game/Audio/munch_1.wav");
    gMunchSounds[1] = loadSound("assets/game/Audio/munch_2.wav");
    gStartSound = loadSound("assets/game/Audio/start.mp3");
    gWipeSound = loadSound("assets/game/Audio/credit.wav");

    for (int i = 0; i < 3; ++i)
        gGameMusic[i] = loadMusic(LEVEL_MUSIC_PATHS[i]);
    gWinMusic = loadMusic("assets/game/Audio/take_on_me_small.mp3");

    SetSoundVolume(gDeathSound, 0.5f);
    SetSoundVolume(gMunchSounds[0], 0.25f);
    SetSoundVolume(gMunchSounds[1], 0.25f);
    SetSoundVolume(gStartSound, 0.5f);
    SetSoundVolume(gWipeSound, 0.5f);
}

void shutdownGameAudio()
{
    stopAllMusic();
    UnloadSound(gDeathSound);
    UnloadSound(gMunchSounds[0]);
    UnloadSound(gMunchSounds[1]);
    UnloadSound(gStartSound);
    UnloadSound(gWipeSound);
    for (int i = 0; i < 3; ++i)
        UnloadMusicStream(gGameMusic[i]);
    UnloadMusicStream(gWinMusic);
}

void startLevelAudio(int levelNumber)
{
    if (levelNumber < 1 || levelNumber > 3)
        throw std::out_of_range("Invalid level number for game music");

    stopAllMusic();
    gPlayingGameMusicIndex = levelNumber - 1;
    Music &gameMusic = gGameMusic[gPlayingGameMusicIndex];
    gameMusic.looping = true;
    SetMusicVolume(gameMusic, 0.08f);
    PlayMusicStream(gameMusic);

    PlaySound(gStartSound);
}

void startWinAudio()
{
    stopAllMusic();
    gWinMusic.looping = false;
    SetMusicVolume(gWinMusic, 0.7f);
    PlayMusicStream(gWinMusic);
    gWinMusicPlaying = true;
}

void stopGameAudio()
{
    stopAllMusic();
}

void updateGameAudio()
{
    if (gPlayingGameMusicIndex >= 0)
        UpdateMusicStream(gGameMusic[gPlayingGameMusicIndex]);

    if (gWinMusicPlaying)
        UpdateMusicStream(gWinMusic);
}

void playDeathSound()
{
    PlaySound(gDeathSound);
}

void playMunchSound()
{
    PlaySound(gMunchSounds[gNextMunch]);
    gNextMunch = 1 - gNextMunch;
}

void playWipeSound()
{
    PlaySound(gWipeSound);
}

int getLives()
{
    return gLives;
}

void resetLives()
{
    gLives = 3;
}

void loseLife()
{
    if (gLives > 0)
        --gLives;
}
