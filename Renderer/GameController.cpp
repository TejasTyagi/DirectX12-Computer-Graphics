#include "GameController.h"
#include "Renderer.h"
#include "ToolsController.h"
#include "Unit.h"
#include "ShaderPhong.h"
#include "ShaderColor.h"
#include "ShaderSkybox.h"

GameController::GameController()
{
    m_windowC =
        nullptr;

    m_renderer =
        nullptr;

    m_toolsC =
        nullptr;
}

GameController::~GameController()
{}

void GameController::Initialize(
    HINSTANCE _hInstance,
    int _nShowCmd
)
{
    m_windowC =
        &WindowController
        ::GetInstance();

    m_windowC->Create(
        _hInstance,
        _nShowCmd,
        WindowMode::WINDOWED
    );

    m_renderer =
        &Renderer
        ::GetInstance();

    m_renderer
        ->ConfigurePipeline(
            false,
            m_windowC
            ->GetHWND(),
            m_windowC
            ->GetWindowWidth(),
            m_windowC
            ->GetWindowHeight()
        );

    FontController
        ::GetInstance()
        .Initialize(
            m_renderer
            ->GetDevice()
            .Get(),
            m_renderer
            ->GetCommands(),
            m_renderer
            ->GetRenderTargets(),
            Renderer
            ::GetFrameCount()
        );

    Camera::SetCurrent(
        new Camera(
            m_windowC
            ->GetWindowWidth(),
            m_windowC
            ->GetWindowHeight()
        )
    );

    m_toolsC =
        &ToolsController
        ::GetInstance();

    m_toolsC
        ->LoadToolsLibrary();

    srand(
        0
    );
}

float GameController::RndF(
    float _min,
    float _max
)
{
    static std::random_device
        rd;

    static std::mt19937
        engine(
            rd()
        );

    std::uniform_real_distribution<float>
        distribution(
            _min,
            _max
        );

    return
        distribution(
            engine
        );
}

void GameController::Run()
{
    m_toolsC
        ->ShowForm();

    bool firstFrame =
        true;

    vector<IRenderable*>
        units;

    ShaderSkybox shaderSkybox =
        ShaderSkybox();

    shaderSkybox
        .Initialize();

    Unit* skybox =
        new Unit();

    skybox->Initialize(
        "Assets\\Models\\Skybox.obj",
        &shaderSkybox
    );

    skybox->SetPosition(
        XMFLOAT3(
            0.0f,
            0.0f,
            0.0f
        )
    );

    units.push_back(
        skybox
    );

    ShaderColor shaderColor =
        ShaderColor();

    shaderColor
        .Initialize();

    Unit* light =
        new Unit();

    light->Initialize(
        "Assets\\Models\\Teapot.obj",
        &shaderColor
    );

    light->SetPosition(
        XMFLOAT3(
            0.5f,
            0.5f,
            -2.0f
        )
    );

    light->SetScale(
        XMFLOAT3(
            0.01f,
            0.01f,
            0.01f
        )
    );

    units.push_back(
        light
    );

    ShaderPhong shaderPhong =
        ShaderPhong();

    shaderPhong
        .Initialize();

    Unit* unit =
        new Unit();

    unit->Initialize(
        "Assets\\Models\\Teapot.obj",
        &shaderPhong
    );

    unit->SetPosition(
        XMFLOAT3(
            0.0f,
            0.0f,
            0.35f
        )
    );

    unit->SetScale(
        XMFLOAT3(
            0.04f,
            0.04f,
            0.04f
        )
    );

    units.push_back(
        unit
    );

    unit =
        new Unit();

    unit->Initialize(
        "Assets\\Models\\Plane.obj",
        &shaderPhong
    );

    unit->SetPosition(
        XMFLOAT3(
            0.0f,
            0.0f,
            1.0f
        )
    );

    unit->SetRotation(
        XMFLOAT3(
            0.0f,
            135.0f,
            0.0f
        )
    );

    unit->SetScale(
        XMFLOAT3(
            0.3f,
            0.3f,
            0.3f
        )
    );

    units.push_back(
        unit
    );

    unit =
        new Unit();

    unit->Initialize(
        "Assets\\Models\\Window.obj",
        &shaderPhong
    );

    unit->SetPosition(
        XMFLOAT3(
            0.0f,
            0.5f,
            -0.1f
        )
    );

    unit->SetRotation(
        XMFLOAT3(
            0.0f,
            135.0f,
            0.0f
        )
    );

    unit->SetScale(
        XMFLOAT3(
            0.125f,
            0.125f,
            0.125f
        )
    );

    units.push_back(
        unit
    );

    MSG msg =
    {};

    bool running =
        true;

    while (
        running
        )
    {
        while (
            PeekMessage(
                &msg,
                NULL,
                0,
                0,
                PM_REMOVE
            )
            )
        {
            if (
                msg.message
                ==
                WM_QUIT
                )
            {
                running =
                    false;
            }

            TranslateMessage(
                &msg
            );

            DispatchMessage(
                &msg
            );
        }

        if (
            !running
            )
        {
            break;
        }

        m_renderer
            ->GetBGColor()[0] =
            static_cast<float>(
                m_toolsC
                ->GetRedData()
                );

        m_renderer
            ->GetBGColor()[1] =
            static_cast<float>(
                m_toolsC
                ->GetGreenData()
                );

        m_renderer
            ->GetBGColor()[2] =
            static_cast<float>(
                m_toolsC
                ->GetBlueData()
                );

        shaderSkybox
            .ResetCurrentObjectIndex();

        shaderColor
            .ResetCurrentObjectIndex();

        shaderPhong
            .ResetCurrentObjectIndex();

        Camera
            ::Current()
            ->Rotate();

        m_renderer->Render(
            units,
            Camera
            ::Current()
            ->GetViewProjection()
        );

        if (
            firstFrame
            )
        {
            HWND hwnd =
                m_windowC
                ->GetHWND();

            ShowWindow(
                hwnd,
                SW_RESTORE
            );

            SetWindowPos(
                hwnd,
                HWND_TOP,
                0,
                0,
                0,
                0,
                SWP_NOMOVE
                |
                SWP_NOSIZE
                |
                SWP_SHOWWINDOW
            );

            SetForegroundWindow(
                hwnd
            );

            SetFocus(
                hwnd
            );

            firstFrame =
                false;
        }
    }

    for (
        auto u :
        units
        )
    {
        delete u;
    }

    units.clear();

    delete Camera::Current();

    Camera::SetCurrent(
        nullptr
    );
}