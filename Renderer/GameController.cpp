#include "GameController.h"
#include "Renderer.h"
#include "ToolsController.h"
#include "Unit.h"
#include "ShaderDistanceTint.h"
#include "ShaderSolidColor.h"
#include "Camera.h"
#include "FontController.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <vector>

namespace
{
    constexpr size_t NPC_COUNT = 8;
    static_assert(NPC_COUNT + 1 == A2_MAX_LIGHTS);
    constexpr float WORLD_WIDTH = 64.0f;
    constexpr float PLAYER_SIZE = 2.0f;
    constexpr float NPC_SIZE = 2.2f;
    constexpr float PLAYER_SPEED = 14.0f;
    constexpr float NPC_SPEED = 5.0f;
    constexpr float NPC_TARGET_DISTANCE = 10.0f;
    constexpr float PLAYER_SPOT_RADIUS = 6.0f;
    constexpr float NPC_SPOT_RADIUS = 5.0f;

    void ClampPosition(XMFLOAT3& position, float width, float height, float margin)
    {
        float maxX = width * 0.5f - margin;
        float maxY = height * 0.5f - margin;
        position.x = std::clamp(position.x, -maxX, maxX);
        position.y = std::clamp(position.y, -maxY, maxY);
    }

    void FacePlayer(Unit& npc, const XMFLOAT3& player)
    {
        XMFLOAT3 position = npc.GetPosition();
        float dx = player.x - position.x;
        float dy = player.y - position.y;
        if (dx * dx + dy * dy > 0.000001f)
            npc.SetRotation(XMFLOAT3(0, 0, std::atan2(-dx, dy)));
    }

    bool Intersects(const Unit& player, const Unit& npc)
    {
        XMFLOAT3 p = player.GetPosition();
        XMFLOAT3 n = npc.GetPosition();
        float dx = p.x - n.x;
        float dy = p.y - n.y;
        float angle = npc.GetRotation().z;
        float c = std::cos(angle);
        float s = std::sin(angle);
        float a = PLAYER_SIZE * 0.5f;
        float b = NPC_SIZE * 0.5f;
        float projection = std::fabs(c) + std::fabs(s);

        if (std::fabs(dx) > a + b * projection ||
            std::fabs(dy) > a + b * projection)
            return false;

        float localX = dx * c + dy * s;
        float localY = -dx * s + dy * c;

        return std::fabs(localX) <= b + a * projection &&
            std::fabs(localY) <= b + a * projection;
    }
}

struct GameController::Scene
{
    struct NPC
    {
        std::unique_ptr<Unit> unit;
        bool tagged = false;
    };

    ShaderDistanceTint npcShader;
    ShaderDistanceTint backgroundShader{ true };
    ShaderSolidColor playerShader;
    ShaderSolidColor taggedShader{ XMFLOAT4(1, 1, 0, 1) };

    std::unique_ptr<Unit> background;
    std::unique_ptr<Unit> player;
    std::array<NPC, NPC_COUNT> npcs;
    std::vector<IRenderable*> renderables;

    float width = WORLD_WIDTH;
    float height = 40.0f;
    bool renderBackground = false;
    bool renderSpotlights = false;
};

GameController::GameController()
    : m_windowC(nullptr), m_renderer(nullptr), m_toolsC(nullptr)
{}

GameController::~GameController()
{
    delete Camera::Current();
    Camera::SetCurrent(nullptr);
}

void GameController::Initialize(HINSTANCE _hInstance, int _nShowCmd)
{
    m_windowC = &WindowController::GetInstance();
    m_windowC->Create(_hInstance, _nShowCmd, WindowMode::WINDOWED);

    m_renderer = &Renderer::GetInstance();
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
        Renderer::GetFrameCount()
    );

    Camera::SetCurrent(new Camera(
        m_windowC->GetWindowWidth(),
        m_windowC->GetWindowHeight()
    ));

    m_toolsC = &ToolsController::GetInstance();
    m_toolsC->LoadToolsLibrary();
}

double GameController::GetTime()
{
    static LARGE_INTEGER frequency;
    static BOOL initialized = QueryPerformanceFrequency(&frequency);
    LARGE_INTEGER current;
    QueryPerformanceCounter(&current);
    return static_cast<double>(current.QuadPart) /
        static_cast<double>(frequency.QuadPart);
}

bool GameController::HandleMessages()
{
    MSG msg = {};
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
            return false;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return true;
}

void GameController::SceneInitialize(Scene& scene)
{
    scene.height = scene.width *
        static_cast<float>(m_windowC->GetWindowHeight()) /
        static_cast<float>(m_windowC->GetWindowWidth());

    Camera::Current()->ConfigureOrthographic(scene.width, scene.height);

    scene.npcShader.Initialize();
    scene.backgroundShader.Initialize();
    scene.playerShader.Initialize();
    scene.taggedShader.Initialize();

    scene.background = std::make_unique<Unit>();
    scene.background->Initialize(
        "Assets\\Models\\AssignmentQuad.obj", &scene.backgroundShader
    );
    scene.background->SetPosition(XMFLOAT3(0, 0, 1.0f));
    scene.background->SetScale(XMFLOAT3(scene.width, scene.height, 1.0f));

    scene.player = std::make_unique<Unit>();
    scene.player->Initialize(
        "Assets\\Models\\AssignmentSolid.obj", &scene.playerShader
    );
    scene.player->SetPosition(XMFLOAT3(0, 0, -0.1f));
    scene.player->SetScale(XMFLOAT3(PLAYER_SIZE, PLAYER_SIZE, 1.0f));

    const std::array<float, NPC_COUNT> angles = {
        60.0f, 140.0f, 185.0f, 200.0f, 270.0f, 332.0f, 348.0f, 20.0f
    };

    for (size_t i = 0; i < NPC_COUNT; ++i)
    {
        auto& npc = scene.npcs[i];
        npc.unit = std::make_unique<Unit>();
        npc.unit->Initialize(
            "Assets\\Models\\AssignmentQuad.obj", &scene.npcShader
        );

        float angle = XMConvertToRadians(angles[i]);
        npc.unit->SetPosition(XMFLOAT3(
            NPC_TARGET_DISTANCE * std::cos(angle),
            NPC_TARGET_DISTANCE * std::sin(angle),
            0.0f
        ));
        npc.unit->SetScale(XMFLOAT3(NPC_SIZE, NPC_SIZE, 1.0f));
        FacePlayer(*npc.unit, scene.player->GetPosition());
    }

    scene.renderables.reserve(NPC_COUNT + 2);
}

void GameController::UpdateTools(Scene& scene)
{
    scene.renderBackground = m_toolsC->GetRenderBackground();
    scene.renderSpotlights = m_toolsC->GetRenderSpotlights();
}

void GameController::HandleInput(Scene& scene, float dt)
{
    bool* keys = m_windowC->GetKeyStates();
    if (GetForegroundWindow() != m_windowC->GetHWND())
    {
        std::fill_n(keys, 256, false);
        return;
    }

    float x = 0.0f;
    float y = 0.0f;

    if (keys[VK_RIGHT] || keys['D']) x += 1.0f;
    if (keys[VK_LEFT] || keys['A']) x -= 1.0f;
    if (keys[VK_UP] || keys['W']) y += 1.0f;
    if (keys[VK_DOWN] || keys['S']) y -= 1.0f;

    float length = std::sqrt(x * x + y * y);
    if (length > 0.0f)
    {
        XMFLOAT3 p = scene.player->GetPosition();
        p.x += x / length * PLAYER_SPEED * dt;
        p.y += y / length * PLAYER_SPEED * dt;
        ClampPosition(p, scene.width, scene.height, PLAYER_SIZE * 0.5f);
        scene.player->SetPosition(p);
    }
}

void GameController::UpdateNPCs(Scene& scene, float dt)
{
    XMFLOAT3 player = scene.player->GetPosition();

    for (auto& npc : scene.npcs)
    {
        if (npc.tagged)
            continue;

        XMFLOAT3 position = npc.unit->GetPosition();
        float dx = player.x - position.x;
        float dy = player.y - position.y;
        float distance = std::sqrt(dx * dx + dy * dy);

        if (distance > 0.0001f)
        {
            float maxStep = NPC_SPEED * dt;
            float step = std::clamp(distance - NPC_TARGET_DISTANCE, -maxStep, maxStep);
            position.x += dx / distance * step;
            position.y += dy / distance * step;
            ClampPosition(position, scene.width, scene.height, NPC_SIZE * 0.75f);
            npc.unit->SetPosition(position);
        }

        FacePlayer(*npc.unit, player);
    }
}

void GameController::CheckTags(Scene& scene)
{
    for (auto& npc : scene.npcs)
    {
        if (!npc.tagged && Intersects(*scene.player, *npc.unit))
        {
            npc.tagged = true;
            npc.unit->SetShader(&scene.taggedShader);
        }
    }
}

void GameController::RenderScene(Scene& scene)
{
    XMFLOAT3 player = scene.player->GetPosition();
    XMFLOAT2 playerXY(player.x, player.y);

    std::array<XMFLOAT4, A2_MAX_LIGHTS> lights = {};
    lights[0] = XMFLOAT4(player.x, player.y, PLAYER_SPOT_RADIUS, 0.85f);

    for (size_t i = 0; i < NPC_COUNT; ++i)
    {
        XMFLOAT3 p = scene.npcs[i].unit->GetPosition();
        lights[i + 1] = XMFLOAT4(p.x, p.y, NPC_SPOT_RADIUS, 0.85f);
    }

    scene.npcShader.SetSceneData(playerXY, false, lights, 0);
    scene.backgroundShader.SetSceneData(
        playerXY, scene.renderSpotlights, lights, A2_MAX_LIGHTS
    );

    scene.playerShader.SetColor(scene.renderBackground
        ? XMFLOAT4(0, 0, 0, 1)
        : XMFLOAT4(1, 1, 1, 1));

    auto bg = m_renderer->GetBGColor();
    bg[0] = 0.0f;
    bg[1] = 0.0f;
    bg[2] = 0.0f;
    bg[3] = 1.0f;

    scene.renderables.clear();
    if (scene.renderBackground)
        scene.renderables.push_back(scene.background.get());

    for (auto& npc : scene.npcs)
        scene.renderables.push_back(npc.unit.get());

    scene.renderables.push_back(scene.player.get());

    scene.npcShader.ResetCurrentObjectIndex();
    scene.backgroundShader.ResetCurrentObjectIndex();
    scene.playerShader.ResetCurrentObjectIndex();
    scene.taggedShader.ResetCurrentObjectIndex();

    m_renderer->Render(scene.renderables, Camera::Current()->GetViewProjection());
}

void GameController::FocusRenderer()
{
    HWND hwnd = m_windowC->GetHWND();
    ShowWindow(hwnd, SW_RESTORE);
    BringWindowToTop(hwnd);
    SetForegroundWindow(hwnd);
    SetActiveWindow(hwnd);
    SetFocus(hwnd);
}

void GameController::CleanupScene(Scene& scene)
{
    m_renderer->WaitForPreviousFrame();
    scene.renderables.clear();
    for (auto& npc : scene.npcs)
        npc.unit.reset();
    scene.background.reset();
    scene.player.reset();
    m_toolsC->CloseForm();
    delete Camera::Current();
    Camera::SetCurrent(nullptr);
}

void GameController::Run()
{
    Scene scene;
    SceneInitialize(scene);
    m_toolsC->ShowForm();
    FocusRenderer();

    double previous = GetTime();

    while (HandleMessages())
    {
        double now = GetTime();
        float dt = std::clamp(static_cast<float>(now - previous), 0.0f, 0.05f);
        previous = now;

        UpdateTools(scene);
        HandleInput(scene, dt);
        CheckTags(scene);
        UpdateNPCs(scene, dt);
        CheckTags(scene);
        RenderScene(scene);
    }

    CleanupScene(scene);
}
