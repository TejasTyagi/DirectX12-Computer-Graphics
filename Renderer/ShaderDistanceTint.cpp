#include "ShaderDistanceTint.h"
#include "Texture.h"

ShaderDistanceTint::ShaderDistanceTint(bool _background)
    : m_background(_background)
{
    SetShaderFile(L"DistanceTint.hlsl");
}

void ShaderDistanceTint::CreatePipelineState()
{
    SetVertexType(&m_layout);
    SetInputElementDescs(m_layout.InputElementDescs);
    SetInputElemDescSize(_countof(m_layout.InputElementDescs));
    SetConstantBufferSize(sizeof(CB_DistanceTint));
    Shader::CreatePipelineState();
}

void ShaderDistanceTint::CreateConstantBuffer(UINT64 _bufferSize)
{
    Shader::CreateConstantBuffer(sizeof(CB_DistanceTint));
}

void ShaderDistanceTint::SetSceneData(
    XMFLOAT2 _player,
    bool _spotlights,
    const std::array<XMFLOAT4, A2_MAX_LIGHTS>& _lights,
    UINT _lightCount
)
{
    m_player = _player;
    m_spotlights = _spotlights;
    m_lights = _lights;
    m_lightCount = _lightCount > A2_MAX_LIGHTS ? A2_MAX_LIGHTS : _lightCount;
}

void ShaderDistanceTint::SetPipelineState(
    IRenderable* _renderable,
    PipelineStateDefs _def
)
{
    Shader::SetPipelineState(_renderable, _def);

    auto cbData = reinterpret_cast<CB_DistanceTint*>(ConstantBufferAddress());

    cbData->PlayerAndRange = XMFLOAT4(m_player.x, m_player.y, 10.0f, 10.0f);

    Texture* texture = _renderable->GetTexDiffuse();
    cbData->TextureIndex = texture ? texture->GetIndex() : -1;
    cbData->IsBackground = m_background ? 1u : 0u;
    cbData->SpotlightsEnabled = m_spotlights ? 1u : 0u;
    cbData->LightCount = m_lightCount;

    for (UINT i = 0; i < A2_MAX_LIGHTS; ++i)
        cbData->Lights[i] = m_lights[i];
}
