#include "GameController.h"
#include "Renderer.h"
#include "ToolsController.h"
#include "Unit.h"
#include "ShaderColor.h"
#include "ShaderPhong.h"
#include "Camera.h"
#include "FontController.h"
#include "Mesh.h"

GameController::GameController()
{
    m_windowC = nullptr;
    m_renderer = nullptr;
    m_toolsC = nullptr;
}

GameController::~GameController()
{}

void GameController::Initialize(
    HINSTANCE _hInstance,
    int _nShowCmd
)
{
    m_windowC =
        &WindowController::GetInstance();

    m_windowC->Create(
        _hInstance,
        _nShowCmd,
        WindowMode::WINDOWED
    );

    m_renderer =
        &Renderer::GetInstance();

    m_renderer->ConfigurePipeline(
        false,
        m_windowC->GetHWND(),
        m_windowC->GetWindowWidth(),
        m_windowC->GetWindowHeight()
    );

    FontController::GetInstance().Initialize(
        m_renderer->GetDevice().Get(),
        m_renderer->GetCommands(),
        m_renderer->GetRenderTargets(),
        Renderer::GetSwapChainCount()
    );

    Camera::SetCurrent(
        new Camera(
            m_windowC->GetWindowWidth(),
            m_windowC->GetWindowHeight()
        )
    );

    m_toolsC =
        &ToolsController::GetInstance();

    m_toolsC->LoadToolsLibrary();

    srand(0);
}

float GameController::RndF(
    float _min,
    float _max
)
{
    static std::random_device rd;

    static std::mt19937 engine(
        rd()
    );

    std::uniform_real_distribution<float>
        distribution(
            _min,
            _max
        );

    return distribution(engine);
}

double GameController::GetTime()
{
    static LARGE_INTEGER frequency;

    static BOOL initialized =
        QueryPerformanceFrequency(
            &frequency
        );

    LARGE_INTEGER currentTime;

    QueryPerformanceCounter(
        &currentTime
    );

    return
        static_cast<double>(
            currentTime.QuadPart
            )
        /
        static_cast<double>(
            frequency.QuadPart
            );
}

void GameController::SceneInitialize(
    vector<IRenderable*>& _units,
    ShaderColor& _shaderColor,
    ShaderPhong& _shaderPhong
)
{
    Unit* light =
        new Unit();

    light->Initialize(
        "Assets\\Models\\Teapot.obj",
        &_shaderColor
    );

    light->SetPosition(
        XMFLOAT3(
            0.0f,
            0.5f,
            -2.5f
        )
    );

    light->SetScale(
        XMFLOAT3(
            0.005f,
            0.005f,
            0.005f
        )
    );

    _units.push_back(light);

    Unit* unit =
        new Unit();

    unit->Initialize(
        "Assets\\Models\\Teapot.obj",
        &_shaderPhong
    );

    unit->SetPosition(
        XMFLOAT3(
            1.0f,
            -0.25f,
            -0.2f
        )
    );

    unit->SetScale(
        XMFLOAT3(
            0.04f,
            0.04f,
            0.04f
        )
    );

    _units.push_back(unit);

    vector<InstanceData> instances;

    instances.reserve(2000);

    for (
        int count = 0;
        count < 2000;
        count++
        )
    {
        InstanceData instanceData = {};

        XMMATRIX worldMatrix =
            XMMatrixScaling(
                0.005f,
                0.005f,
                0.005f
            )
            *
            XMMatrixTranslation(
                RndF(-0.5f, 0.5f),
                RndF(-0.5f, 0.5f),
                RndF(-0.5f, 0.5f)
            );

        XMStoreFloat4x4(
            &instanceData.world,
            XMMatrixTranspose(
                worldMatrix
            )
        );

        XMVECTOR det;

        XMMATRIX invWorld =
            XMMatrixInverse(
                &det,
                worldMatrix
            );

        XMStoreFloat4x4(
            &instanceData.invWorld,
            XMMatrixTranspose(
                invWorld
            )
        );

        instances.push_back(
            instanceData
        );
    }

    unit =
        new Unit();

    unit->Initialize(
        "Assets\\Models\\Teapot.obj",
        &_shaderPhong,
        &instances
    );

    unit->SetPosition(
        XMFLOAT3(
            0.0f,
            0.0f,
            0.0f
        )
    );

    unit->SetScale(
        XMFLOAT3(
            1.0f,
            1.0f,
            1.0f
        )
    );

    _units.push_back(unit);
}

void GameController::HandleInput(
    Unit* _unit
)
{
    auto pos =
        _unit->GetPosition();

    auto rot =
        _unit->GetRotation();

    auto scl =
        _unit->GetScale();

    if (m_windowC->GetKeyStates()[VK_RIGHT])
        pos.x += 0.01f;

    if (m_windowC->GetKeyStates()[VK_LEFT])
        pos.x -= 0.01f;

    if (m_windowC->GetKeyStates()[VK_UP])
        pos.z += 0.01f;

    if (m_windowC->GetKeyStates()[VK_DOWN])
        pos.z -= 0.01f;

    if (m_windowC->GetKeyStates()['Q'])
        rot.y += 0.1f;

    if (m_windowC->GetKeyStates()['W'])
        rot.y -= 0.1f;

    if (m_windowC->GetKeyStates()['A'])
        scl.x -= 0.001f;

    if (m_windowC->GetKeyStates()['S'])
        scl.x += 0.001f;

    if (scl.x < 0.001f)
        scl.x = 0.001f;

    _unit->SetPosition(
        XMFLOAT3(
            pos.x,
            pos.y,
            pos.z
        )
    );

    _unit->SetRotation(
        XMFLOAT3(
            rot.x,
            rot.y,
            rot.z
        )
    );

    _unit->SetScale(
        XMFLOAT3(
            scl.x,
            scl.y,
            scl.z
        )
    );
}

void GameController::UpdateBackground()
{
    m_renderer->GetBGColor()[0] =
        static_cast<float>(
            m_toolsC->GetRedData()
            );

    m_renderer->GetBGColor()[1] =
        static_cast<float>(
            m_toolsC->GetGreenData()
            );

    m_renderer->GetBGColor()[2] =
        static_cast<float>(
            m_toolsC->GetBlueData()
            );
}

void GameController::FocusRenderer()
{
    HWND hwnd = m_windowC->GetHWND();

    ShowWindow(hwnd, SW_RESTORE);

    SetWindowPos(
        hwnd,
        HWND_NOTOPMOST,
        0,
        0,
        0,
        0,
        SWP_NOMOVE |
        SWP_NOSIZE |
        SWP_SHOWWINDOW
    );

    BringWindowToTop(hwnd);
    SetForegroundWindow(hwnd);
    SetActiveWindow(hwnd);
    SetFocus(hwnd);
}

void GameController::CleanupScene(
    vector<IRenderable*>& _units
)
{
    for (auto unit : _units)
    {
        delete unit;
    }

    _units.clear();

    delete Camera::Current();

    Camera::SetCurrent(nullptr);
}

void GameController::Run()
{
    vector<IRenderable*> units;

    ShaderColor shaderColor;
    shaderColor.Initialize();

    ShaderPhong shaderPhong;
    shaderPhong.Initialize();

    SceneInitialize(
        units,
        shaderColor,
        shaderPhong
    );

    m_toolsC->ShowForm();

    FocusRenderer();

    MSG msg = {};

    bool running = true;
    bool firstFrame = true;

    double lastTime =
        GetTime();

    int fps = 0;

    wstring fpsS =
        L"FPS: 0";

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
            if (msg.message == WM_QUIT)
                running = false;

            TranslateMessage(&msg);

            DispatchMessage(&msg);
        }

        if (!running)
            break;

        double currentTime =
            GetTime();

        fps++;

        double elapsed =
            currentTime - lastTime;

        if (elapsed >= 1.0)
        {
            fpsS =
                L"FPS: " +
                to_wstring(
                    static_cast<int>(
                        fps / elapsed
                        )
                );

            fps = 0;

            lastTime =
                currentTime;
        }

        UpdateBackground();

        HandleInput(
            static_cast<Unit*>(
                units[1]
                )
        );

        FontController::GetInstance().Write(
            fpsS,
            L"Arial 20",
            D2D1_RECT_F(
                20,
                80,
                800,
                120
            ),
            D2D1::ColorF::Yellow
        );

        shaderColor.ResetCurrentObjectIndex();

        shaderPhong.ResetCurrentObjectIndex();

        m_renderer->Render(
            units,
            Camera::Current()
            ->GetViewProjection()
        );

        if (firstFrame)
        {
            FocusRenderer();

            firstFrame = false;
        }
    }

    CleanupScene(units);
}   