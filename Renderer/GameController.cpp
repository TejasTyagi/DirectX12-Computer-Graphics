#include "GameController.h"
#include "Renderer.h"
#include "ToolsController.h"
#include "Unit.h"
#include "ShaderColor.h"
#include "ShaderPhong.h"
#include "ShaderWindow.h"
#include "Camera.h"
#include <array>
#include <memory>
#include <cmath>

namespace
{
    constexpr int LargeCount = 4;
    constexpr int SmallCount = 100;
    constexpr float LargeScale = 0.00165f;
    constexpr float SmallScale = 0.00027f;
    constexpr float SmallSpeed = 0.58f;
    const XMFLOAT3 LightPosition(0.0f, 2.45f, -3.0f);
    const XMFLOAT3 Center(0.0f, -0.35f, -4.6f);
    struct FighterPose
    {
        XMFLOAT3 position;
        XMFLOAT3 rotation;
    };
    struct SmallFighter
    {
        XMFLOAT3 position;
        XMFLOAT3 destination;
        int target;
        float heading;
    };
    std::mt19937& RandomEngine()
    {
        static std::mt19937 generator(2026);
        return generator;
    }
    float Random(float low, float high)
    {
        M_ASSERT(std::isfinite(low) && std::isfinite(high) && low <= high, "Invalid random bounds.");
        return std::uniform_real_distribution<float>(low, high)(RandomEngine());
    }
    int NextTarget(int previous)
    {
        int index = std::uniform_int_distribution<int>(0, previous < 0 ? LargeCount - 1 : LargeCount - 2)(RandomEngine());
        if (previous >= 0 && index >= previous) ++index;
        return index;
    }
    XMMATRIX WorldMatrix(const FighterPose& pose, float scale)
    {
        return XMMatrixScaling(scale, scale, scale) *
            XMMatrixRotationRollPitchYaw(pose.rotation.x, pose.rotation.y, pose.rotation.z) *
            XMMatrixTranslation(pose.position.x, pose.position.y, pose.position.z);
    }
    InstanceData MakeInstance(const FighterPose& pose, float scale)
    {
        InstanceData data = {};
        XMMATRIX world = WorldMatrix(pose, scale);
        XMStoreFloat4x4(&data.world, world);
        XMStoreFloat4x4(&data.invWorld, XMMatrixTranspose(XMMatrixInverse(nullptr, world)));
        return data;
    }
    XMFLOAT3 MoveTowards(XMFLOAT3 from, XMFLOAT3 to, float step)
    {
        XMVECTOR a = XMLoadFloat3(&from), b = XMLoadFloat3(&to);
        XMVECTOR delta = b - a;
        float distance = XMVectorGetX(XMVector3Length(delta));
        if (distance <= step || distance < 0.00001f) return to;
        XMFLOAT3 result;
        XMStoreFloat3(&result, a + delta * (step / distance));
        return result;
    }
    float LerpAngle(float from, float to, float weight)
    {
        return from + std::remainder(to - from, XM_2PI) * weight;
    }
    bool RayBox(XMVECTOR origin, XMVECTOR direction, XMMATRIX world, float& distance)
    {
        XMMATRIX inverse = XMMatrixInverse(nullptr, world);
        XMFLOAT3 o, d;
        XMStoreFloat3(&o, XMVector3TransformCoord(origin, inverse));
        XMStoreFloat3(&d, XMVector3TransformNormal(direction, inverse));
        const float lo[3] = { -771.77f, -373.87f, -991.17f };
        const float hi[3] = { 771.77f, 373.87f, 991.17f };
        const float p[3] = { o.x, o.y, o.z }, v[3] = { d.x, d.y, d.z };
        float enter = 0.0f, exit = 10000.0f;
        for (int axis = 0; axis < 3; ++axis)
        {
            if (fabsf(v[axis]) < 0.00001f)
            {
                if (p[axis] < lo[axis] || p[axis] > hi[axis]) return false;
                continue;
            }
            float a = (lo[axis] - p[axis]) / v[axis];
            float b = (hi[axis] - p[axis]) / v[axis];
            if (a > b) std::swap(a, b);
            enter = std::max(enter, a);
            exit = std::min(exit, b);
            if (enter > exit) return false;
        }
        distance = enter;
        return true;
    }
}

struct GameController::Scene
{
    ShaderColor color;
    ShaderPhong phong;
    ShaderWindow windowShader;
    std::unique_ptr<Unit> light;
    std::unique_ptr<Unit> largeMesh;
    std::unique_ptr<Unit> smallMesh;
    std::unique_ptr<Unit> window;
    std::array<FighterPose, LargeCount> original;
    std::array<FighterPose, LargeCount> current;
    std::array<SmallFighter, SmallCount> smallFighters;
    vector<InstanceData> largeInstances;
    vector<InstanceData> smallInstances;
    int selected = -1;
    bool showSmall = false;
    bool showWindow = false;
};

GameController::GameController() : m_renderer(nullptr), m_windowC(nullptr), m_toolsC(nullptr) {}
GameController::~GameController() {}

void GameController::Initialize(
    HINSTANCE _hInstance,
    int _nShowCmd
)
{
    m_windowC = &WindowController::GetInstance();

    m_windowC->Create(
        _hInstance,
        SW_SHOWNORMAL,
        WindowMode::WINDOWED
    );

    m_renderer = &Renderer::GetInstance();

    m_renderer->ConfigurePipeline(
        false,
        m_windowC->GetHWND(),
        m_windowC->GetWindowWidth(),
        m_windowC->GetWindowHeight()
    );

    const auto backDesc =
        m_renderer->GetRenderTargets()[0]->GetDesc();

    Camera::SetCurrent(
        new Camera(
            static_cast<int>(backDesc.Width),
            static_cast<int>(backDesc.Height)
        )
    );

    m_toolsC = &ToolsController::GetInstance();

    m_toolsC->LoadToolsLibrary();
}

double GameController::GetTime()
{
    LARGE_INTEGER frequency, now;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) / frequency.QuadPart;
}

bool GameController::HandleMessages()
{
    MSG msg = {};
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT) return false;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return true;
}

void GameController::SceneInitialize(Scene& scene)
{
    scene.color.Initialize();
    scene.phong.Initialize();
    scene.windowShader.Initialize();
    const auto backDesc = m_renderer->GetRenderTargets()[0]->GetDesc();
    float aspect = static_cast<float>(backDesc.Width) / static_cast<float>(backDesc.Height);
    float x = 2.45f * aspect;

    scene.original = { {
        { { -x, 1.95f, 0.0f },{ -0.30f, 0.0f, 0.0f } },
        { { x, 1.95f, 0.0f },{ -0.30f, 0.0f, 0.0f } },
        { { -x,-1.85f, 0.0f },{ -0.30f, 0.0f, 0.0f } },
        { { x,-1.85f, 0.0f },{ -0.30f, 0.0f, 0.0f } }
    } };
    scene.current = scene.original;
    for (const auto& pose : scene.current) scene.largeInstances.push_back(MakeInstance(pose, LargeScale));
    scene.largeMesh = std::make_unique<Unit>();
    scene.largeMesh->Initialize("Assets\\Models\\Fighter.obj", &scene.phong, &scene.largeInstances);
    scene.light = std::make_unique<Unit>();
    scene.light->Initialize("Assets\\Models\\Teapot.obj", &scene.color);
    scene.light->SetPosition(LightPosition);
    scene.light->SetScale(XMFLOAT3(0.007f, 0.007f, 0.007f));
    scene.window = std::make_unique<Unit>();
    scene.window->Initialize("Assets\\Models\\Window.obj", &scene.windowShader);
    scene.window->SetScale(XMFLOAT3(0.50f, 0.50f, 0.50f));
    scene.window->SetRotation(XMFLOAT3(0.05f, -0.20f, 0.025f));
    scene.window->SetPosition(XMFLOAT3(-0.45f, -0.10f, -5.3f));
}

void GameController::SpawnSmallFighters(Scene& scene)
{
    const auto backDesc = m_renderer->GetRenderTargets()[0]->GetDesc();
    float aspect = static_cast<float>(backDesc.Width) / static_cast<float>(backDesc.Height);
    scene.smallInstances.reserve(SmallCount);
    for (auto& fighter : scene.smallFighters)
    {
        fighter.position = XMFLOAT3(Random(-3.8f * aspect, 3.8f * aspect), Random(-3.7f, 3.7f), 0.0f);
        fighter.target = NextTarget(-1);
        fighter.destination = scene.current[fighter.target].position;
        fighter.heading = 0;
        scene.smallInstances.push_back(MakeInstance({fighter.position, XMFLOAT3(0.8f, 0, 0)}, SmallScale));
    }
    scene.smallMesh = std::make_unique<Unit>();
    scene.smallMesh->Initialize("Assets\\Models\\Fighter.obj", &scene.phong, &scene.smallInstances);
}

void GameController::HandleInput(Scene& scene)
{
    scene.showSmall = m_toolsC->GetRedData() != 0;
    scene.showWindow = m_toolsC->GetGreenData() != 0;
    if (scene.showSmall && !scene.smallMesh) SpawnSmallFighters(scene);
    POINT p;
    if (!m_windowC->ConsumeClick(p)) return;
    RECT client;
    GetClientRect(m_windowC->GetHWND(), &client);
    float width = static_cast<float>(client.right - client.left);
    float height = static_cast<float>(client.bottom - client.top);
    if (width <= 0 || height <= 0) return;
    float x = 2.0f * p.x / width - 1.0f;
    float y = 1.0f - 2.0f * p.y / height;
    XMMATRIX inv = XMMatrixInverse(nullptr, Camera::Current()->GetViewProjection());
    XMVECTOR start = XMVector3TransformCoord(XMVectorSet(x, y, 0, 1), inv);
    XMVECTOR end = XMVector3TransformCoord(XMVectorSet(x, y, 1, 1), inv);
    XMVECTOR direction = XMVector3Normalize(end - start);
    float nearest = 10000.0f;
    int hit = -1;
    for (int i = 0; i < LargeCount; ++i)
    {
        float distance;
        if (RayBox(start, direction, WorldMatrix(scene.current[i], LargeScale), distance) && distance < nearest)
        {
            nearest = distance;
            hit = i;
        }
    }
    if (hit >= 0) scene.selected = hit;
}

void GameController::UpdateLargeFighters(
    Scene& scene,
    float dt
)
{
    for (int i = 0; i < LargeCount; ++i)
    {
        FighterPose target = scene.original[i];

        if (i == scene.selected)
        {
            target.position = Center;
        }

        auto& pose = scene.current[i];

        pose.position =
            MoveTowards(
                pose.position,
                target.position,
                1.5f * dt
            );

        pose.rotation =
            scene.original[i].rotation;

        scene.largeInstances[i] =
            MakeInstance(
                pose,
                LargeScale
            );
    }

    scene.largeMesh->UpdateInstances(
        scene.largeInstances
    );
}

void GameController::UpdateSmallFighters(Scene& scene, float dt)
{
    if (!scene.smallMesh) return;
    for (int i = 0; i < SmallCount; ++i)
    {
        auto& fighter = scene.smallFighters[i];
        XMVECTOR delta = XMLoadFloat3(&fighter.destination) - XMLoadFloat3(&fighter.position);
        if (XMVectorGetX(XMVector3Length(delta)) <= SmallSpeed * dt)
        {
            fighter.position = fighter.destination;
            fighter.target = NextTarget(fighter.target);
            fighter.destination = scene.current[fighter.target].position;
            delta = XMLoadFloat3(&fighter.destination) - XMLoadFloat3(&fighter.position);
        }
        if (XMVectorGetX(XMVector3LengthSq(delta)) > 0.00000001f)
        {
            XMFLOAT3 dir;
            XMStoreFloat3(&dir, XMVector3Normalize(delta));
            fighter.heading = atan2f(-dir.x, dir.y);
            fighter.position = MoveTowards(fighter.position, fighter.destination, SmallSpeed * dt);
        }
        scene.smallInstances[i] = MakeInstance({fighter.position, XMFLOAT3(-0.9f, 0, fighter.heading)}, SmallScale);
    }
    scene.smallMesh->UpdateInstances(scene.smallInstances);
}

void GameController::RenderScene(Scene& scene)
{
    scene.color.ResetCurrentObjectIndex();
    scene.phong.ResetCurrentObjectIndex();
    scene.windowShader.ResetCurrentObjectIndex();
    vector<IRenderable*> opaque = {scene.light.get(), scene.largeMesh.get()};
    m_renderer->RenderFinal(opaque, scene.showSmall ? scene.smallMesh.get() : nullptr,
        scene.showWindow ? scene.window.get() : nullptr, Camera::Current()->GetViewProjection());
}

void GameController::Run()
{
    Scene scene;
    SceneInitialize(scene);
    m_toolsC->ShowForm();
    double last = GetTime();
    while (HandleMessages())
    {
        double now = GetTime();
        float dt = std::clamp(static_cast<float>(now - last), 0.0f, 0.10f);
        last = now;
        HandleInput(scene);
        UpdateLargeFighters(scene, dt);
        UpdateSmallFighters(scene, dt);
        RenderScene(scene);
    }
    m_renderer->WaitForPreviousFrame();
    delete Camera::Current();
    Camera::SetCurrent(nullptr);
}
