#include "PacmanLevel.h"

#include <algorithm>
#include <stdexcept>

using namespace std;

namespace
{
    const Rectangle WALL_TILE_SOURCE = {40.0f, 40.0f, 180.0f, 170.0f};
    const Rectangle DOT_SOURCE = {222.0f, 810.0f, 50.0f, 50.0f};
    const Rectangle POWER_PELLET_SOURCE = {348.0f, 795.0f, 76.0f, 80.0f};
    constexpr float EASY_LEVEL_ONE_GHOST_SPEED = 67.5f;
    const char *DEATH_ANIMATION_PATHS[] = {
        "assets/game/sprites/pac/deathAnim/death1.png", "assets/game/sprites/pac/deathAnim/death2.png", "assets/game/sprites/pac/deathAnim/death3.png",
        "assets/game/sprites/pac/deathAnim/death4.png", "assets/game/sprites/pac/deathAnim/death5.png",
        "assets/game/sprites/pac/deathAnim/death6.png",
        "assets/game/sprites/pac/deathAnim/death7.png",
        "assets/game/sprites/pac/deathAnim/death8.png",
        "assets/game/sprites/pac/deathAnim/death9.png",
        "assets/game/sprites/pac/deathAnim/death10.png",
        "assets/game/sprites/pac/deathAnim/death11.png"};
    const char *GHOST_SPRITE_PATHS[] = {"assets/game/sprites/ghosts/blinky.png",
                                        "assets/game/sprites/ghosts/pinky.png",
                                        "assets/game/sprites/ghosts/inky.png",
                                        "assets/game/sprites/ghosts/clyde.png"};
    const char *GHOST_ALTERNATE_SPRITE_PATHS[] = {
        "assets/game/sprites/ghosts/blinky1.png","assets/game/sprites/ghosts/pinky1.png",
        "assets/game/sprites/ghosts/inky1.png",
        "assets/game/sprites/ghosts/clyde1.png"};

    int wipesPerLevel(GameDifficulty difficulty)
    {
        if (difficulty == EASY)
            return 1;
        if (difficulty == HARD)
            return 3;
        return 2;
    }

    Texture2D loadSprite(const char *path)
    {
        Texture2D sprite = LoadTexture(path);
        return sprite;
    }

    void unloadSprite(Texture2D &sprite)
    {
        if (sprite.id != 0) {
            UnloadTexture(sprite);
            sprite = {};
        }
    }
} //namespace

PacmanLevel::PacmanLevel(Vector2 origin, int levelNumber, SceneID nextLevel,
                         const vector<string> &maze)
    : Scene{origin}, mMazeTemplate{maze}, mLevelNumber{levelNumber},
      mGhostSpeed{EASY_LEVEL_ONE_GHOST_SPEED}, mNextLevelScene{nextLevel}
{
    if (mMazeTemplate.size() != MAZE_HEIGHT)
        throw invalid_argument("Pacman maze has an invalid height");

    for (const string &row : mMazeTemplate)
        if (row.size() != MAZE_WIDTH)
            throw invalid_argument("Pacman maze has an invalid width");
}

PacmanLevel::~PacmanLevel()
{
    shutdown();
}

void PacmanLevel::processInput()
{
    if (IsKeyPressed(KEY_SPACE) && mWipesRemaining > 0) {
        mWipesRemaining--;
        mWipeDurationRemaining = 5.0f;
        playWipeSound();
    }

    if (mIsDying)
        return;

    if (IsKeyDown(KEY_UP) ||IsKeyDown(KEY_W))
        mRequestedDirection = UP;
    else if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        mRequestedDirection = DOWN;
    else if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        mRequestedDirection = LEFT;
    else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        mRequestedDirection = RIGHT;
}


void PacmanLevel::collectPellet()
{
    //clear collected tiles so each pellet only counts once
    char &tile = mCurrentMaze[mPlayerTileY][mPlayerTileX];
    if (tile == '.' || tile == 'o'){
        const bool isPowerPellet = tile == 'o';

        if (isPowerPellet)
            mPowerPelletTimer = 7.0f;

        tile = ' ';
        mPelletsRemaining--;

        if (isPowerPellet)
            playMunchSound();
    }
}

void PacmanLevel::initialise()
{
    // load the level's assets and reset its actors and pellet count.
    mNextSceneID = NO_SCENE;

    mCurrentMaze = mMazeTemplate;
    mWipeDurationRemaining = 0.0f;
    resetLives();
    mWipesRemaining = wipesPerLevel(getGameDifficulty());
    mGhostSpeed = EASY_LEVEL_ONE_GHOST_SPEED;
    if (mLevelNumber >= 2) {
        mDarknessShader = LoadShader(nullptr, "assets/shaders/darkness.fs");

        mLightPositionUniformLocation =
            GetShaderLocation(mDarknessShader, "lightPosition");
        mLightRadiusUniformLocation =
            GetShaderLocation(mDarknessShader, "lightRadius");
        if (mLightPositionUniformLocation < 0 || mLightRadiusUniformLocation < 0) {
            UnloadShader(mDarknessShader);
            mDarknessShader = {};
        }
    }

    mMazeSpriteSheet = loadSprite("assets/game/spritesheet.png");
    mPacmanClosedMouthSprite =
        loadSprite("assets/game/sprites/pac/pacNarrow1.png");
    mPacmanOpenMouthSprite = loadSprite("assets/game/sprites/pac/pacWide1.png");
    for (int i = 0; i < 4; ++i) {
        mGhostSprites[i] = loadSprite(GHOST_SPRITE_PATHS[i]);
        mAlternateGhostSprites[i] = loadSprite(GHOST_ALTERNATE_SPRITE_PATHS[i]);
    }
    for (int i = 0; i < 11; ++i)
        mPacmanDeathFrames[i] = loadSprite(DEATH_ANIMATION_PATHS[i]);

    mFrightenedGhostSprite =
        loadSprite("assets/game/sprites/ghosts/frightened.png");
    mFlashingFrightenedGhostSprite =
        loadSprite("assets/game/sprites/ghosts/frightenedwhite.png");
    mGhostEyesSprite = loadSprite("assets/game/sprites/ghosts/eyes.png");

    resetActors();

    mPelletsRemaining = 0;
    const char pelletTypes[] = {'.', 'o'};
    for (string &row : mCurrentMaze) {
        for (char tile : row) {
            for (char pelletType : pelletTypes) {
                if (tile == pelletType &&
                    (pelletType == '.' || pelletType == 'o'))
                    ++mPelletsRemaining;
            }
        }
    }

    collectPellet();
}

void PacmanLevel::update(float deltaTime)
{
    // tick timers, move everyone, then resolve collisions and level completion
    if (mNextSceneID != NO_SCENE)
        return;

    mWipeDurationRemaining = fmaxf(0.0f, mWipeDurationRemaining - deltaTime);

    if (mIsDying) {
        mDeathAnimationTimer += deltaTime;
        if (mDeathAnimationTimer >= 1.1f) {
            loseLife();
            if (getLives() == 0)
                mNextSceneID = LOSE_SCREEN;
            else
                resetActors();
        }
        return;
    }

    mPowerPelletTimer = fmaxf(0.0f, mPowerPelletTimer - deltaTime);
    mPacmanAnimationTimer += deltaTime;
    while (mPacmanAnimationTimer >= 0.12f) {
        mPacmanAnimationTimer -= 0.12f;
        mUseWidePacmanSprite = !mUseWidePacmanSprite;
        mUseAlternateGhostSprites = !mUseAlternateGhostSprites;
    }

    advancePlayer(deltaTime);

    for (Ghost &ghost : mGhosts) {
        if (ghost.eatenTimer > 0.0f)
            ghost.eatenTimer = fmaxf(0.0f, ghost.eatenTimer - deltaTime);

        if (mWipeDurationRemaining > 0.0f || ghost.eatenTimer > 0.0f)
            continue;

        advanceGhost(ghost, deltaTime);
    }

    handleGhostCollisions();
    if (mIsDying)
        return;

    if (mPelletsRemaining == 0)
        mNextSceneID = mNextLevelScene;
}

void PacmanLevel::render()
{
    const float left = mOrigin.x - MAZE_WIDTH * TILE_SIZE / 2.0f;
    const float top = mOrigin.y - MAZE_HEIGHT * TILE_SIZE / 2.0f;

    for (int rowIndex = 0; rowIndex < MAZE_HEIGHT; ++rowIndex) {
        for (int columnIndex = 0; columnIndex < MAZE_WIDTH; ++columnIndex) {
            const char tileType = mCurrentMaze[rowIndex][columnIndex];
            const float tileCenterX = left + (columnIndex + 0.5f) * TILE_SIZE;
            const float tileCenterY = top + (rowIndex + 0.5f) * TILE_SIZE;

            const Rectangle tileDestination = {left + columnIndex * TILE_SIZE,
                                               top + rowIndex * TILE_SIZE,
                                               TILE_SIZE, TILE_SIZE};

            if (tileType == '#') {
                DrawTexturePro(mMazeSpriteSheet, WALL_TILE_SOURCE,
                               tileDestination, {0.0f, 0.0f}, 0.0f, WHITE);
            } else if (tileType == '.') {
                DrawTexturePro(
                    mMazeSpriteSheet, DOT_SOURCE,
                    {tileCenterX - 6.0f, tileCenterY - 6.0f, 12.0f, 12.0f},
                    {0.0f, 0.0f}, 0.0f, WHITE);
            } else if (tileType == 'o') {
                DrawTexturePro(
                    mMazeSpriteSheet, POWER_PELLET_SOURCE,
                    {tileCenterX - 10.0f, tileCenterY - 10.0f, 20.0f, 20.0f},
                    {0.0f, 0.0f}, 0.0f, WHITE);
            }
        }
    }

    float rotation = 270.0f;
    if (mPlayerDirection == RIGHT)
        rotation = 0.0f;
    else if (mPlayerDirection == DOWN)
        rotation = 90.0f;
    else if (mPlayerDirection == LEFT)
        rotation = 180.0f;

    const Vector2 pacman = playerPosition();
    const Texture2D *pacmanSprite = &mPacmanClosedMouthSprite;
    if (mIsDying) {
        const int frame = min(
            static_cast<int>(mDeathAnimationTimer / 0.1f), 10);
        pacmanSprite = &mPacmanDeathFrames[frame];
    } else if (mUseWidePacmanSprite) {
        pacmanSprite = &mPacmanOpenMouthSprite;
    }

    DrawTexturePro(*pacmanSprite,
                {0.0f, 0.0f, static_cast<float>(pacmanSprite->width),
                static_cast<float>(pacmanSprite->height)},
                {pacman.x, pacman.y, TILE_SIZE, TILE_SIZE},
                {TILE_SIZE / 2.0f, TILE_SIZE / 2.0f}, rotation, WHITE);

    for (const Ghost &ghost : mGhosts) {
        const Vector2 position = ghostPosition(ghost);
        const Texture2D *ghostSprite = nullptr;
        if (mWipeDurationRemaining > 0.0f || ghost.eatenTimer > 0.0f) {
            ghostSprite = &mGhostEyesSprite;

        } else if (mPowerPelletTimer > 0.0f) {

            if (mPowerPelletTimer < 2.0f && mUseAlternateGhostSprites)
                ghostSprite = &mFlashingFrightenedGhostSprite;
            else
                ghostSprite = &mFrightenedGhostSprite;

        } else if (mUseAlternateGhostSprites) {
            ghostSprite = &mAlternateGhostSprites[ghost.spriteIndex];

        } else {
            ghostSprite = &mGhostSprites[ghost.spriteIndex];
        }

        DrawTexturePro(*ghostSprite,
                       {0.0f, 0.0f, static_cast<float>(ghostSprite->width),
                        static_cast<float>(ghostSprite->height)},
                       {position.x, position.y, TILE_SIZE, TILE_SIZE},
                       {TILE_SIZE / 2.0f, TILE_SIZE / 2.0f}, 0.0f, WHITE);
    }
}

Vector2 PacmanLevel::getCameraTarget() const
{
    return playerPosition();
}

void PacmanLevel::renderOverlay(Camera2D camera)
{
    if (mDarknessShader.id != 0) {
        const Vector2 screenPosition =
            GetWorldToScreen2D(playerPosition(), camera);
        // The shader uses bottom up coordinates, so flip the screen Y value
        const Vector2 lightPosition = {screenPosition.x,
                                       GetScreenHeight() - screenPosition.y};
        const float lightRadius = 132.0f;

        SetShaderValue(mDarknessShader, mLightPositionUniformLocation,
                       &lightPosition, SHADER_UNIFORM_VEC2);
                       
        SetShaderValue(mDarknessShader, mLightRadiusUniformLocation,
                       &lightRadius, SHADER_UNIFORM_FLOAT);

        BeginShaderMode(mDarknessShader);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), WHITE);
        EndShaderMode();
    }

    const int hudColumnWidth = GetScreenWidth() / 4;
    const int hudLeft = 20;

    DrawText(TextFormat("LEVEL %d", mLevelNumber), hudLeft, 18, 22, YELLOW);
    DrawText(TextFormat("GHOSTS %d", static_cast<int>(mGhosts.size())),
             hudLeft + hudColumnWidth, 18, 22, WHITE);
    DrawText(TextFormat("LIVES %d", getLives()),
             hudLeft + hudColumnWidth * 2, 18, 22, WHITE);
    DrawText(TextFormat("WIPE (SPACE) %d", mWipesRemaining),
             hudLeft + hudColumnWidth * 3, 18, 22, YELLOW);
}

void PacmanLevel::shutdown()
{
    unloadSprite(mMazeSpriteSheet);
    unloadSprite(mPacmanClosedMouthSprite);
    unloadSprite(mPacmanOpenMouthSprite);

    for (int i = 0; i < 4; ++i) {
        unloadSprite(mGhostSprites[i]);
        unloadSprite(mAlternateGhostSprites[i]);
    }

    for (int i = 0; i < 11; ++i)
        unloadSprite(mPacmanDeathFrames[i]);
    unloadSprite(mFrightenedGhostSprite);
    unloadSprite(mFlashingFrightenedGhostSprite);
    unloadSprite(mGhostEyesSprite);

    if (mDarknessShader.id != 0) {
        UnloadShader(mDarknessShader);
        mDarknessShader = {};
        mLightPositionUniformLocation = -1;
        mLightRadiusUniformLocation = -1;
    }
}

bool PacmanLevel::canMove(int tileX, int tileY, Direction direction) const
{
    const Vector2 offset = directionOffset(direction);
    const int nextTileX = tileX + static_cast<int>(offset.x);
    const int nextTileY = tileY + static_cast<int>(offset.y);

    return (nextTileX >= 0 && nextTileX < MAZE_WIDTH && nextTileY >= 0 && nextTileY < MAZE_HEIGHT && mCurrentMaze[nextTileY][nextTileX] != '#');
}

void PacmanLevel::resetActors()
{
    // Set pacman back to the start and rebuild the level's ghost lineup
    mPlayerTileX = 1;
    mPlayerTileY = 1;
    mIsDying = false;
    mDeathAnimationTimer = 0.0f;
    mPlayerMovementProgress = 0.0f;
    mPlayerDirection = RIGHT;
    mRequestedDirection = RIGHT;
    mPowerPelletTimer = 0.0f;

    mGhosts.clear();
    const int wandererCount = mLevelNumber;
    const int predictorCount = mLevelNumber;
    const int ghostCount = wandererCount + 1 + predictorCount;
    const int ghostSpawnTiles[][2] = {{18, 7}, {19, 7}, {20, 7}, {21, 7}, {22, 7}, {23, 7}, {24, 7}};

    for (int i = 0; i < ghostCount; ++i) {
        const int spawnTileX = ghostSpawnTiles[i][0];
        const int spawnTileY = ghostSpawnTiles[i][1];
        GhostAIType aiType;

        if (i < wandererCount)
            aiType = GhostAIType::WANDERER;
        else if (i == wandererCount)
            aiType = GhostAIType::FOLLOWER;
        else
            aiType = GhostAIType::PREDICTOR;

        mCurrentMaze[spawnTileY][spawnTileX] = ' ';
        mGhosts.push_back({spawnTileX, spawnTileY, spawnTileX, spawnTileY, 0.0f,
                           0.0f, i % 2 == 0 ? LEFT : RIGHT, aiType, i % 4,
                           i % 4});
    }
}


void PacmanLevel::advancePlayer(float deltaTime)
{
    // Move tile by tile so pacman can turn cleanly at intersections.
    float remainingDistance = mPlayerSpeed * deltaTime;
    int iterations = 0;

    while (remainingDistance > 0.001f && iterations++ < 8) {
        if (mPlayerMovementProgress < 0.001f) {
            if (canMove(mPlayerTileX, mPlayerTileY, mRequestedDirection))
                mPlayerDirection = mRequestedDirection;
            else if (!canMove(mPlayerTileX, mPlayerTileY, mPlayerDirection))
                return;
        }

        const float distanceToNextTile =
            fminf(remainingDistance, TILE_SIZE - mPlayerMovementProgress);
        mPlayerMovementProgress += distanceToNextTile;
        remainingDistance -= distanceToNextTile;

        if (mPlayerMovementProgress >= TILE_SIZE - 0.001f) {
            const Vector2 offset = directionOffset(mPlayerDirection);
            mPlayerTileX += static_cast<int>(offset.x);
            mPlayerTileY += static_cast<int>(offset.y);
            mPlayerMovementProgress = 0.0f;
            collectPellet();
        }
    }
}

void PacmanLevel::advanceGhost(Ghost &ghost, float deltaTime)
{
    // Keep ghost movement aligned to the same tile grid as pacman's.
    float remainingDistance = mGhostSpeed * deltaTime;
    int iterations = 0;

    while (remainingDistance > 0.001f && iterations++ < 8) {
        if (ghost.movementProgress < 0.001f)
            chooseGhostDirection(ghost);

        if (!canMove(ghost.tileX, ghost.tileY, ghost.direction))
            return;

        const float distanceToNextTile =
            fminf(remainingDistance, TILE_SIZE - ghost.movementProgress);
        ghost.movementProgress += distanceToNextTile;
        remainingDistance -= distanceToNextTile;

        if (ghost.movementProgress >= TILE_SIZE - 0.001f) {
            const Vector2 offset = directionOffset(ghost.direction);
            ghost.tileX += static_cast<int>(offset.x);
            ghost.tileY += static_cast<int>(offset.y);
            ghost.movementProgress = 0.0f;
        }
    }
}

// had some major help with this function, but I did a lot of debugging and testing to get it working correctly
void PacmanLevel::chooseGhostDirection(Ghost &ghost)
{
    // Choose a target for this ghost, then find the first step along a shortest path.
    static const int CORNERS[4][2] = {{1, 1}, {MAZE_WIDTH - 2, 1}, {MAZE_WIDTH - 2, MAZE_HEIGHT - 2},{1, MAZE_HEIGHT - 2}};

    int targetTileX = mPlayerTileX;
    int targetTileY = mPlayerTileY;

    if (ghost.aiType == GhostAIType::WANDERER) {
        if (ghost.tileX == CORNERS[ghost.targetCornerIndex][0] &&
            ghost.tileY == CORNERS[ghost.targetCornerIndex][1]) {
            ghost.targetCornerIndex = (ghost.targetCornerIndex + 1) % 4;
        }

        targetTileX = CORNERS[ghost.targetCornerIndex][0];
        targetTileY = CORNERS[ghost.targetCornerIndex][1];
    } else if (ghost.aiType == GhostAIType::PREDICTOR) {
        const Vector2 offset = directionOffset(mPlayerDirection);
        for (int step = 0; step < 3; ++step) {
            const int nextTileX = targetTileX + static_cast<int>(offset.x);
            const int nextTileY = targetTileY + static_cast<int>(offset.y);
            if (nextTileX < 0 || nextTileX >= MAZE_WIDTH || nextTileY < 0 ||
                nextTileY >= MAZE_HEIGHT ||
                mCurrentMaze[nextTileY][nextTileX] == '#')
                break;

            targetTileX = nextTileX;
            targetTileY = nextTileY;
        }
    }

    const int cellCount = MAZE_WIDTH * MAZE_HEIGHT;
    const int startCellIndex = ghost.tileY * MAZE_WIDTH + ghost.tileX;
    const int targetCellIndex = targetTileY * MAZE_WIDTH + targetTileX;
    if (startCellIndex == targetCellIndex)
        return;

    vector<int> previousCellIndices(cellCount, -1);
    vector<Direction> firstDirectionToCell(cellCount, ghost.direction);
    vector<int> cellsToVisit;

    cellsToVisit.push_back(startCellIndex);
    previousCellIndices[startCellIndex] = startCellIndex;

    const Direction directions[] = {LEFT, UP, RIGHT, DOWN};

    for (size_t queueIndex = 0; queueIndex < cellsToVisit.size();
         ++queueIndex) {
        const int currentCellIndex = cellsToVisit[queueIndex];
        const int currentTileX = currentCellIndex % MAZE_WIDTH;
        const int currentTileY = currentCellIndex / MAZE_WIDTH;
        for (Direction direction : directions) {
            if (!canMove(currentTileX, currentTileY, direction))
                continue;

            const Vector2 offset = directionOffset(direction);
            const int nextTileX = currentTileX + static_cast<int>(offset.x);
            const int nextTileY = currentTileY + static_cast<int>(offset.y);
            const int nextCellIndex = nextTileY * MAZE_WIDTH + nextTileX;
            if (previousCellIndices[nextCellIndex] != -1)
                continue;

            previousCellIndices[nextCellIndex] = currentCellIndex;
            firstDirectionToCell[nextCellIndex] =
                currentCellIndex == startCellIndex
                    ? direction
                    : firstDirectionToCell[currentCellIndex];
            cellsToVisit.push_back(nextCellIndex);
        }
    }

    if (previousCellIndices[targetCellIndex] != -1)
        ghost.direction = firstDirectionToCell[targetCellIndex];
}


Vector2 PacmanLevel::playerPosition() const
{
    Vector2 position = tilePosition(mPlayerTileX, mPlayerTileY);
    const Vector2 offset = directionOffset(mPlayerDirection);

    position.x =  position.x + offset.x * mPlayerMovementProgress;
    position.y = position.y + offset.y * mPlayerMovementProgress;

    return position;
}

Vector2 PacmanLevel::ghostPosition(const Ghost &ghost) const
{
    Vector2 position = tilePosition(ghost.tileX, ghost.tileY);
    const Vector2 offset = directionOffset(ghost.direction);

    position.x += offset.x * ghost.movementProgress;
    position.y += offset.y * ghost.movementProgress;

    return position;
}

Vector2 PacmanLevel::tilePosition(int tileX, int tileY) const
{
    return {mOrigin.x - MAZE_WIDTH * TILE_SIZE / 2.0f +
                (tileX + 0.5f) * TILE_SIZE,
            mOrigin.y - MAZE_HEIGHT * TILE_SIZE / 2.0f +
                (tileY + 0.5f) * TILE_SIZE};
}

Vector2 PacmanLevel::directionOffset(Direction direction)
{
    switch (direction) {
    case LEFT:
        return {-1.0f, 0.0f};
    case UP:
        return {0.0f, -1.0f};
    case RIGHT:
        return {1.0f, 0.0f};
    case DOWN:
        return {0.0f, 1.0f};
    default:
        return {0.0f, 0.0f};
    }
}

void PacmanLevel::handleGhostCollisions()
{
    // Power lets pacman send ghosts home; otherwise a hit starts the death animation.
    if (mWipeDurationRemaining > 0.0f)
        return;

    const Vector2 player = playerPosition();
    for (Ghost &ghost : mGhosts) {
        if (ghost.eatenTimer > 0.0f)
            continue;

        if (Vector2Distance(player, ghostPosition(ghost)) >= TILE_SIZE * 0.65f)
            continue;

        if (mPowerPelletTimer > 0.0f) {
            ghost.tileX = ghost.spawnTileX;
            ghost.tileY = ghost.spawnTileY;
            ghost.movementProgress = 0.0f;
            ghost.eatenTimer = 0.8f;
            ghost.direction = LEFT;
            continue;
        }

        playDeathSound();

        mIsDying = true;
        mDeathAnimationTimer = 0.0f;
        return;
    }
}
