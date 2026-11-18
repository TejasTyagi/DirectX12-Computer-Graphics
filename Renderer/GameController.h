#pragma once

#include "StandardIncludes.h"

class Renderer;
class ToolsController;

class GameController :
    public Singleton<GameController>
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
    WindowController*
        m_windowC;

    Renderer*
        m_renderer;

    ToolsController*
        m_toolsC;

    float RndF(
        float _min,
        float _max
    );
};