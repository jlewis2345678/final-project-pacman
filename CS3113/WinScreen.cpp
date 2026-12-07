#include "WinScreen.h"

WinScreen::WinScreen()
    : WinScreen({ 0.0f, 0.0f })
{
}

WinScreen::WinScreen(Vector2 origin)
    : Scene(origin)
{
}

WinScreen::~WinScreen()
{
    shutdown();
}

void WinScreen::initialise()
{
    mNextSceneID = NO_SCENE;
}

void WinScreen::processInput()
{
    if (IsKeyPressed(KEY_Y))
        mNextSceneID = START_SCREEN;
}

void WinScreen::update(float)
{}

void WinScreen::render()
{
    DrawText(
        "YOU WIN!",
        static_cast<int>(
            mOrigin.x - MeasureText("YOU WIN!", 50) / 2
        ),
        static_cast<int>(mOrigin.y - 100.0f),
        50,
        YELLOW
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

void WinScreen::shutdown()
{
}
