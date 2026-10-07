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

    m_getInvertData =
        reinterpret_cast
        <GetToolsInvertData>(
            address
            );
}