#include "CS3113/Scene.h"
#include "CS3113/LevelOne.h"
#include "CS3113/LevelTwo.h"
#include "CS3113/LevelThree.h"
#include "CS3113/StartScreen.h"
#include "CS3113/LoseScreen.h"
#include "CS3113/WinScreen.h"


Camera2D gCamera = {};

Scene *gCurrentScene = nullptr;
SceneID gCurrentSceneID = NO_SCENE;

std::map<SceneID, Scene *> gScenes = {};

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN           = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();
bool isLevelScene(SceneID sceneID);

void switchToScene(SceneID newSceneID)
{
    if(gCurrentScene) gCurrentScene->shutdown();

    gCurrentSceneID = newSceneID;
    gCurrentScene = gScenes[newSceneID];
    gCurrentScene->initialise();
    gCamera.target = gCurrentScene->getCameraTarget();

    if (isLevelScene(newSceneID)) {
        const int levelNumber = newSceneID == LEVEL_ONE ? 1
                                : newSceneID == LEVEL_TWO ? 2
                                                          : 3;
        startLevelAudio(levelNumber);
    } else if (newSceneID == WIN_SCREEN)
        startWinAudio();
    else
        stopGameAudio();
}

bool isLevelScene(SceneID sceneID)
{
    return sceneID == LEVEL_ONE ||
           sceneID == LEVEL_TWO ||
           sceneID == LEVEL_THREE;
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pac-Man");
    InitAudioDevice();
    initialiseGameAudio();
    SetMasterVolume(1.0f);

    gScenes[LEVEL_ONE] =
        new LevelOne(ORIGIN);

    gScenes[LEVEL_TWO] =
        new LevelTwo(ORIGIN);

    gScenes[START_SCREEN] =
        new StartScreen(ORIGIN);

    gScenes[LOSE_SCREEN] =
        new LoseScreen(ORIGIN);

    gScenes[WIN_SCREEN] =
        new WinScreen(ORIGIN);

    gScenes[LEVEL_THREE] =
        new LevelThree(ORIGIN);


    switchToScene(START_SCREEN);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    gCurrentScene->processInput();

    if (IsKeyPressed(KEY_N) &&
        (gCurrentSceneID == WIN_SCREEN || gCurrentSceneID == LOSE_SCREEN))
        gAppStatus = TERMINATED;

    if (IsKeyPressed(KEY_Q) || WindowShouldClose())
        gAppStatus = TERMINATED;
}

void update()
{
    // Delta time
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;
    updateGameAudio();

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        const Vector2 target = gCurrentScene->getCameraTarget();
        gCamera.target.x += (target.x - gCamera.target.x) * 0.15f;
        gCamera.target.y += (target.y - gCamera.target.y) * 0.15f;
    }

    gTimeAccumulator = deltaTime;

}

void render()
{
    BeginDrawing();
    ClearBackground(BLACK);

    BeginMode2D(gCamera);

    gCurrentScene->render();

    EndMode2D();

    gCurrentScene->renderOverlay(gCamera);

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gScenes)
        delete entry.second;

    gScenes.clear();

    shutdownGameAudio();

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        if (isLevelScene(gCurrentSceneID) && IsKeyPressed(KEY_ONE))
            switchToScene(LEVEL_ONE);
        else if (isLevelScene(gCurrentSceneID) && IsKeyPressed(KEY_TWO))
            switchToScene(LEVEL_TWO);
        else if (isLevelScene(gCurrentSceneID) && IsKeyPressed(KEY_THREE))
            switchToScene(LEVEL_THREE);
        else if (gCurrentScene->getNextSceneID() != NO_SCENE)
            switchToScene(gCurrentScene->getNextSceneID());

        render();
    }

    shutdown();

    return 0;
}
