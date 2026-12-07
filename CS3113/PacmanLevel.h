#ifndef PACMAN_LEVEL_H
#define PACMAN_LEVEL_H

#include "Scene.h"

class PacmanLevel : public Scene
{
private:
    enum class GhostAIType
    {
        WANDERER,
        FOLLOWER,
        PREDICTOR
    };

    struct Ghost
    {
        int tileX;
        int tileY;
        int spawnTileX;
        int spawnTileY;
        float movementProgress;
        float eatenTimer;
        Direction direction;
        GhostAIType aiType;
        int spriteIndex;
        int targetCornerIndex;
    };

    static constexpr float TILE_SIZE = 30.0f;
    static constexpr int MAZE_WIDTH = 30;
    static constexpr int MAZE_HEIGHT = 15;

    std::vector<std::string> mMazeTemplate;
    std::vector<std::string> mCurrentMaze;
    std::vector<Ghost> mGhosts;

    int mLevelNumber;
    int mPlayerTileX{1}; 
    Texture2D mPacmanClosedMouthSprite{};
    Texture2D mPacmanOpenMouthSprite{};
    Texture2D mGhostSprites[4]{};
    int mPlayerTileY{1};
    float mPacmanAnimationTimer{0.0f};
    float mDeathAnimationTimer{0.0f};
    float mPlayerMovementProgress{0.0f};
    float mPlayerSpeed{150.0f}; 
    Direction mPlayerDirection{RIGHT};
    Direction mRequestedDirection{RIGHT};
    float mGhostSpeed;
    float mPowerPelletTimer{0.0f};
    float mWipeDurationRemaining{0.0f};
    int mPelletsRemaining{0};
    int mWipesRemaining{3};
    SceneID mNextLevelScene;
    Shader mDarknessShader{};
    
    int mLightPositionUniformLocation{-1};
    int mLightRadiusUniformLocation{-1};
    bool mIsDying{false};
    bool mUseWidePacmanSprite{false};
    bool mUseAlternateGhostSprites{false};
    Texture2D mMazeSpriteSheet{};

    Texture2D mAlternateGhostSprites[4]{};
    Texture2D mPacmanDeathFrames[11]{};
    Texture2D mFrightenedGhostSprite{};
    Texture2D mFlashingFrightenedGhostSprite{};
    Texture2D mGhostEyesSprite{};

    bool canMove(int tileX, int tileY, Direction direction) const;
    void resetActors();
    void advancePlayer(float deltaTime);
    void advanceGhost(Ghost &ghost, float deltaTime);
    void chooseGhostDirection(Ghost &ghost);
    void collectPellet();
    Vector2 playerPosition() const;
    Vector2 ghostPosition(const Ghost &ghost) const;
    Vector2 tilePosition(int tileX, int tileY) const;
    static Vector2 directionOffset(Direction direction);
    void handleGhostCollisions();

public:
    PacmanLevel(Vector2 origin, int levelNumber, SceneID nextLevel,
                const std::vector<std::string> &maze);
    ~PacmanLevel() override;

    void processInput() override;
    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void renderOverlay(Camera2D camera) override;
    Vector2 getCameraTarget() const override;
    void shutdown() override;
};

#endif // PACMAN_LEVEL_H
