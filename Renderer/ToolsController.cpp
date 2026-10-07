#include "ToolsController.h"

ToolsController::ToolsController()
{
    m_module = nullptr;

    m_showForm = nullptr;

    m_getYData = nullptr;

    m_getUData = nullptr;

    m_getVData = nullptr;

    m_getInvertData = nullptr;
}

ToolsController::~ToolsController()
{
    m_showForm = nullptr;

    m_getYData = nullptr;

    m_getUData = nullptr;

    m_getVData = nullptr;

    m_getInvertData = nullptr;

    if (m_module != nullptr)
    {
        FreeLibrary(m_module);
        m_module = nullptr;
    }
}

void ToolsController::LoadToolsLibrary()
{
    m_module =
        LoadLibraryW(
            L"ToolsGUI.dll"
        );

    M_ASSERT(
        m_module != nullptr,
        "Failed to load ToolsGUI.dll"
    );

    FARPROC address =
        GetProcAddress(
            m_module,
            "ShowToolsForm"
        );

    M_ASSERT(
        address != nullptr,
        "Failed to load ShowToolsForm"
    );

    m_showForm =
        reinterpret_cast
        <ShowToolsForm>(
            address
            );

    address =
        GetProcAddress(
            m_module,
            "GetToolsYData"
        );

    M_ASSERT(
        address != nullptr,
        "Failed to load GetToolsYData"
    );

    m_getYData =
        reinterpret_cast
        <GetToolsYData>(
            address
            );

    address =
        GetProcAddress(
            m_module,
            "GetToolsUData"
        );

    M_ASSERT(
        address != nullptr,
        "Failed to load GetToolsUData"
    );

    m_getUData =
        reinterpret_cast
        <GetToolsUData>(
            address
            );

    address =
        GetProcAddress(
            m_module,
            "GetToolsVData"
        );

    M_ASSERT(
        address != nullptr,
        "Failed to load GetToolsVData"
    );

    m_getVData =
        reinterpret_cast
        <GetToolsVData>(
            address
            );

    address =
        GetProcAddress(
            m_module,
            "GetToolsInvertData"
        );

    M_ASSERT(
        address != nullptr,
        "Failed to load GetToolsInvertData"
    );

    m_getInvertData =
        reinterpret_cast
        <GetToolsInvertData>(
            address
            );
}