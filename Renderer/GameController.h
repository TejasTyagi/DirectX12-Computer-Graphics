#pragma once
#include "StandardIncludes.h"

class Renderer;
class ToolsController;
class WindowController;
class GameController : public Singleton<GameController>
{
public:
    GameController();
    virtual ~GameController();
    void Initialize(HINSTANCE _hInstance, int _nShowCmd);
    void Run();
private:
    struct Scene;
    double GetTime();
    bool HandleMessages();
    void SceneInitialize(Scene& scene);
    void SpawnSmallFighters(Scene& scene);
    void HandleInput(Scene& scene);
    void UpdateLargeFighters(Scene& scene, float dt);
    void UpdateSmallFighters(Scene& scene, float dt);
    void RenderScene(Scene& scene);
    Renderer* m_renderer;
    WindowController* m_windowC;
    ToolsController* m_toolsC;
};
