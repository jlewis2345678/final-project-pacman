#ifndef START_SCREEN_H
#define START_SCREEN_H

#include "Scene.h"

class StartScreen : public Scene
{
private:
    GameDifficulty mSelectedDifficulty = NORMAL;

public:
    StartScreen();
    explicit StartScreen(Vector2 origin);
    ~StartScreen();

    void processInput() override;
    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // START_SCREEN_H