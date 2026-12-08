#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

// Standard / Windows
#include <Windows.h>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <wrl.h>
#include <random>
#include <fstream>
#include <map>

// DirectX 12
#include <initguid.h>
#include <d3d12.h>
#include <d3d11on12.h>
#include <d2d1_3.h>
#include <dwrite_3.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <include/d3dx12/d3dx12.h>

// Microsoft WRL
using namespace Microsoft::WRL;

// Namespaces
using namespace std;
using namespace DirectX;

// Project headers
#include "Singleton.h"
#include "WindowController.h"
#include "IRenderable.h"
#include "Renderer.h"
#include "CommandController.h"
#include "Texture.h"
#include "Shader.h"
#include "Mesh.h"
#include "Camera.h"
#include "FontController.h"

#define M_ASSERT(_cond, _msg) \
    if (!(_cond)) { OutputDebugStringA(_msg); OutputDebugStringA("\n"); MessageBoxA(nullptr, _msg, "Renderer error", MB_OK | MB_ICONERROR); std::abort(); }

#ifndef MAKEFOURCC
#define MAKEFOURCC(ch0, ch1, ch2, ch3) \
    ((uint32_t)(uint8_t)(ch0) | ((uint32_t)(uint8_t)(ch1) << 8) | \
    ((uint32_t)(uint8_t)(ch2) << 16) | ((uint32_t)(uint8_t)(ch3) << 24))
#endif

static LPVOID lpErrorMessage;

static char* GetError()
{
    DWORD dwErrorCode = GetLastError();

    FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,
        dwErrorCode,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPTSTR)&lpErrorMessage,
        0,
        nullptr
    );

    return static_cast<char*>(lpErrorMessage);
}