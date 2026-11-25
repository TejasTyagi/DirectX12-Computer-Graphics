#pragma once

#include "Shader.h"
#include <array>

constexpr UINT A2_MAX_LIGHTS = 9;

class ShaderDistanceTint : public Shader
{
public:
    explicit ShaderDistanceTint(bool _background = false);

    struct CB_DistanceTint : ConstantBuffer
    {
        XMFLOAT4 PlayerAndRange;
        int32_t TextureIndex;
        UINT IsBackground;
        UINT SpotlightsEnabled;
        UINT LightCount;
        XMFLOAT4 Lights[A2_MAX_LIGHTS];
    };

    void SetSceneData(
        XMFLOAT2 _player,
        bool _spotlights,
        const std::array<XMFLOAT4, A2_MAX_LIGHTS>& _lights,
        UINT _lightCount
    );

    void SetPipelineState(
        IRenderable* _renderable,
        PipelineStateDefs _def = EN_PSD_DEFAULT
    ) override;

protected:
    void CreatePipelineState() override;
    void CreateConstantBuffer(UINT64 _bufferSize) override;

private:
    VTX_PosNormTex m_layout;
    bool m_background;
    bool m_spotlights = false;
    XMFLOAT2 m_player = {};
    UINT m_lightCount = 0;
    std::array<XMFLOAT4, A2_MAX_LIGHTS> m_lights = {};
};

static_assert(sizeof(Shader::ConstantBuffer) == 192,
    "ConstantBuffer must contain exactly three float4x4 matrices. Align buffer offsets, not the base struct.");
static_assert(sizeof(ShaderDistanceTint::CB_DistanceTint) == 368,
    "DistanceTint C++ and HLSL layouts must match.");
