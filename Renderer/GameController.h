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
    void SceneInitialize(Scene& _scene);
    void UpdateTools(Scene& _scene);
    void HandleInput(Scene& _scene, float _dt);
    void UpdateNPCs(Scene& _scene, float _dt);
    void CheckTags(Scene& _scene);
    void RenderScene(Scene& _scene);
    void FocusRenderer();
    void CleanupScene(Scene& _scene);

    WindowController* m_windowC;
    Renderer* m_renderer;
    ToolsController* m_toolsC;
};
