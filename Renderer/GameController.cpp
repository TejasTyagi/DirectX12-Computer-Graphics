#include "GameController.h"
#include "Renderer.h"
#include "ToolsController.h"
#include "Unit.h"
#include "ShaderPhong.h"
#include "ShaderColor.h"

GameController::GameController()
{
    m_windowC =
        nullptr;

    m_renderer =
        nullptr;

    m_camera =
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
        &Renderer::GetInstance();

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

    m_camera =
        new Camera(
            m_windowC
            ->GetWindowWidth(),
            m_windowC
            ->GetWindowHeight()
        );

    m_toolsC =
        &ToolsController
        ::GetInstance();

    m_toolsC
        ->LoadToolsLibrary();

    srand(0);
}

float GameController::RndF(
    float _min,
    float _max
)
{
    static std::random_device rd;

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

    vector<IRenderable*>
        units;

    ShaderColor shaderColor =
        ShaderColor();

    shaderColor
        .Initialize();

    Unit* light =
        new Unit();

    light->Initialize(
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
            0.1f,
            0.1f,
            0.1f
        )
    );

    units.push_back(
        light
    );

    ShaderPhong shaderPhong =
        ShaderPhong();

    shaderPhong
        .Initialize();

    Texture* t0 =
        new Texture();

    t0->Initialize(
        L"Assets\\Textures\\MetalFrameWood.dds",
        &shaderPhong
    );

    Texture* t1 =
        new Texture();

    t1->Initialize(
        L"Assets\\Textures\\MetalFrame.dds",
        &shaderPhong
    );

    for (
        int countX = 0;
        countX < 10;
        countX++
        )
    {
        for (
            int countY = 0;
            countY < 10;
            countY++
            )
        {
            Unit* unit =
                new Unit();

            unit->Initialize(
                &shaderPhong
            );

            unit->SetPosition(
                XMFLOAT3(
                    -1.0f
                    +
                    countX
                    *
                    0.2f,

                    -1.0f
                    +
                    countY
                    *
                    0.2f,

                    0.0f
                )
            );

            unit->SetScale(
                XMFLOAT3(
                    0.2f,
                    0.2f,
                    0.2f
                )
            );

            unit->SetTexDiffuse(
                t0
            );

            unit->SetTexSpecular(
                t1
            );

            units.push_back(
                unit
            );
        }
    }

    MSG msg =
    {};

    bool running =
        true;

    while (running)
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

        if (!running)
        {
            break;
        }

        m_renderer
            ->GetBGColor()[0] =
            (float)
            m_toolsC
            ->GetRedData();

        m_renderer
            ->GetBGColor()[1] =
            (float)
            m_toolsC
            ->GetGreenData();

        m_renderer
            ->GetBGColor()[2] =
            (float)
            m_toolsC
            ->GetBlueData();

        shaderColor
            .ResetCurrentObjectIndex();

        shaderPhong
            .ResetCurrentObjectIndex();

        m_renderer->Render(
            units,
            m_camera
            ->GetViewProjection()
        );
    }

    delete t0;
    delete t1;

    for (
        auto u :
        units
        )
    {
        delete u;
    }

    units.clear();
}