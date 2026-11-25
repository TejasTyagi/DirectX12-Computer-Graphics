#include "ToolsController.h"

ToolsController::ToolsController()
    : m_module(nullptr), m_showForm(nullptr), m_closeForm(nullptr),
      m_getBackground(nullptr), m_getSpotlights(nullptr)
{}

ToolsController::~ToolsController()
{
    if (m_module != nullptr)
        FreeLibrary(m_module);
}

void ToolsController::LoadToolsLibrary()
{
    if (m_module != nullptr)
        return;

    m_module = LoadLibraryW(L"ToolsGUI.dll");
    M_ASSERT(m_module != nullptr, "Failed to load ToolsGUI.dll.");

    m_showForm = reinterpret_cast<FormAction>(GetProcAddress(m_module, "ShowToolsForm"));
    m_closeForm = reinterpret_cast<FormAction>(GetProcAddress(m_module, "CloseToolsForm"));
    m_getBackground = reinterpret_cast<GetToggle>(GetProcAddress(m_module, "GetRenderBackground"));
    m_getSpotlights = reinterpret_cast<GetToggle>(GetProcAddress(m_module, "GetRenderSpotlights"));

    M_ASSERT(m_showForm && m_closeForm && m_getBackground && m_getSpotlights,
        "ToolsGUI.dll is outdated. Rebuild the entire solution.");
}

void ToolsController::ShowForm() const
{
    m_showForm();
}

void ToolsController::CloseForm() const
{
    if (m_closeForm)
        m_closeForm();
}

bool ToolsController::GetRenderBackground() const
{
    return m_getBackground();
}

bool ToolsController::GetRenderSpotlights() const
{
    return m_getSpotlights();
}
