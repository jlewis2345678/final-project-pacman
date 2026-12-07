#ifndef SCENE_H
#define SCENE_H

#include "cs3113.h"

enum SceneID{
    NO_SCENE = -1,
    START_SCREEN,
    LOSE_SCREEN,
    WIN_SCREEN,
    LEVEL_ONE,
    LEVEL_TWO,
    LEVEL_THREE,
};

class Scene
{
protected:
    SceneID mNextSceneID = NO_SCENE;
    Vector2 mOrigin;

public:
    explicit Scene(Vector2 origin);
    virtual ~Scene() = default;

    virtual void processInput() {}
    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void renderOverlay(Camera2D camera) { (void) camera; }
    virtual Vector2 getCameraTarget() const { return mOrigin; }
    virtual void shutdown() = 0;

    SceneID getNextSceneID() const { return mNextSceneID; }
    Vector2 getOrigin() const { return mOrigin; }
};

#endif // SCENE_H