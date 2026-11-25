#pragma once

#include "StandardIncludes.h"

class Renderer;
class ToolsController;
class WindowController;
class ShaderColor;
class ShaderPhong;
class IRenderable;
class Unit;

class GameController : public Singleton<GameController>
{
public:
    GameController();
    virtual ~GameController();

    void Initialize(
        HINSTANCE _hInstance,
        int _nShowCmd
    );

    void Run();

private:
    float RndF(
        float _min,
        float _max
    );

    double GetTime();

    void SceneInitialize(
        vector<IRenderable*>& _units,
        ShaderColor& _shaderColor,
        ShaderPhong& _shaderPhong
    );

    void HandleInput(
        Unit* _unit
    );

    void UpdateBackground();

    void FocusRenderer();

    void CleanupScene(
        vector<IRenderable*>& _units
    );

    WindowController* m_windowC;
    Renderer* m_renderer;
    ToolsController* m_toolsC;
};