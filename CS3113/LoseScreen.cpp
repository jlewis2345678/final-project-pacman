#include "LoseScreen.h"

LoseScreen::LoseScreen()
    : LoseScreen({ 0.0f, 0.0f })
{
}

LoseScreen::LoseScreen(Vector2 origin)
    : Scene(origin)
{
}

LoseScreen::~LoseScreen()
{
    shutdown();
}

void LoseScreen::initialise()
{
    mNextSceneID = NO_SCENE;
}

void LoseScreen::processInput()
{
    if (IsKeyPressed(KEY_Y))
        mNextSceneID = START_SCREEN;
}

void LoseScreen::update(float)
{}

void LoseScreen::render()
{
    DrawText(
        "GAME OVER",
        static_cast<int>(
            mOrigin.x - MeasureText("Game Over", 50) / 2
        ),
        static_cast<int>(mOrigin.y - 100.0f),
        50,
        WHITE
    );
    const char *instruction = "Press y to replay or n to quit";
    DrawText(
        instruction,
        static_cast<int>(
            mOrigin.x - MeasureText(instruction, 20) / 2
        ),
        static_cast<int>(mOrigin.y + 25.0f),
        20,
        LIGHTGRAY
    );
}

void LoseScreen::shutdown()
{
}
