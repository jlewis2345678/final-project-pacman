#include "StartScreen.h"

StartScreen::StartScreen()
    : StartScreen({ 0.0f, 0.0f })
{
}

StartScreen::StartScreen(Vector2 origin)
    : Scene(origin)
{
}

StartScreen::~StartScreen()
{
    shutdown();
}

void StartScreen::initialise()
{
    mSelectedDifficulty = getGameDifficulty();

    mNextSceneID = NO_SCENE;
}

void StartScreen::processInput()
{
    if (IsKeyPressed(KEY_ONE))
    {
        mSelectedDifficulty = EASY;
        setGameDifficulty(mSelectedDifficulty);
    }
    else if (IsKeyPressed(KEY_TWO))
    {
        mSelectedDifficulty = NORMAL;
        setGameDifficulty(mSelectedDifficulty);
    }
    else if (IsKeyPressed(KEY_THREE))
    {
        mSelectedDifficulty = HARD;
        setGameDifficulty(mSelectedDifficulty);
    }
    else if (IsKeyPressed(KEY_ENTER))
    {
        setGameDifficulty(mSelectedDifficulty);
        mNextSceneID = mSelectedDifficulty == EASY ? LEVEL_ONE :
            mSelectedDifficulty == HARD ? LEVEL_THREE : LEVEL_TWO;
    }
}

void StartScreen::update(float)
{}

void StartScreen::render()
{
    DrawText(
        "PAC-MAN",
        static_cast<int>(
            mOrigin.x - MeasureText("PAC-MAN", 64) / 2
        ),
        static_cast<int>(mOrigin.y - 190.0f),
        64,
        YELLOW
    );

    const int optionY = static_cast<int>(mOrigin.y - 35.0f);
    const char *easy = "1 - EASY";
    const char *normal = "2 - NORMAL";
    const char *hard = "3 - HARD";

    DrawText(
        easy,
        static_cast<int>(mOrigin.x - 280.0f),
        optionY,
        24,
        mSelectedDifficulty == EASY ? YELLOW : LIGHTGRAY
    );
    DrawText(
        normal,
        static_cast<int>(mOrigin.x - MeasureText(normal, 24) / 2),
        optionY,
        24,
        mSelectedDifficulty == NORMAL ? YELLOW : LIGHTGRAY
    );
    DrawText(
        hard,
        static_cast<int>(mOrigin.x + 150.0f),
        optionY,
        24,
        mSelectedDifficulty == HARD ? YELLOW : LIGHTGRAY
    );

    DrawText(
        "Press 1 / 2 / 3 to select difficulty",
        static_cast<int>(
            mOrigin.x -
            MeasureText("Press 1 / 2 / 3 to select difficulty", 20) / 2
        ),
        static_cast<int>(mOrigin.y + 35.0f),
        20,
        WHITE
    );
    DrawText(
        "Press enter to start",
        static_cast<int>(
            mOrigin.x - MeasureText("Press enter to start", 24) / 2
        ),
        static_cast<int>(mOrigin.y + 70.0f),
        24,
        YELLOW
    );
    DrawText(
        "Move with W / A / S / D",
        static_cast<int>(
            mOrigin.x - MeasureText("Move with W / A / S / D", 24) / 2
        ),
        static_cast<int>(mOrigin.y + 115.0f),
        24,
        LIGHTGRAY
    );
    const char *wipeInstruction = TextFormat(
        "In game: space uses a Wipe"
    );
    DrawText(
        wipeInstruction,
        static_cast<int>(
            mOrigin.x - MeasureText(wipeInstruction, 20) / 2
        ),
        static_cast<int>(mOrigin.y + 160.0f),
        20,
        LIGHTGRAY
    );
}

void StartScreen::shutdown()
{
}