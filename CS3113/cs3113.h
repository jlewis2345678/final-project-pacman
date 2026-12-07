#ifndef CS3113_H
#define CS3113_H

#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include <iostream>
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <map>
#include <vector>
#include <string>

#define LOG(argument) std::cout << argument << '\n'

enum AppStatus   { TERMINATED, RUNNING };
enum GameDifficulty { EASY, NORMAL, HARD };
enum Direction { LEFT, UP, RIGHT, DOWN };

int  getLives();
void resetLives();
void loseLife();
GameDifficulty getGameDifficulty();
void setGameDifficulty(GameDifficulty difficulty);

void initialiseGameAudio();
void shutdownGameAudio();
void startLevelAudio(int levelNumber);
void startWinAudio();
void stopGameAudio();
void updateGameAudio();
void playDeathSound();
void playMunchSound();
void playWipeSound();

#endif // CS3113_H
