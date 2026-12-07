#ifndef WIN_SCREEN_H
#define WIN_SCREEN_H

#include "Scene.h"

class WinScreen : public Scene
{
public:
    WinScreen();
    explicit WinScreen(Vector2 origin);
    ~WinScreen();

    void processInput() override;
    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // WIN_SCREEN_H
