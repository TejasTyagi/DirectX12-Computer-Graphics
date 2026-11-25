#pragma once

#include "StandardIncludes.h"

class ToolsController : public Singleton<ToolsController>
{
public:
    ToolsController();
    virtual ~ToolsController();

    void LoadToolsLibrary();

    void ShowForm() const;
    void CloseForm() const;
    bool GetRenderBackground() const;
    bool GetRenderSpotlights() const;

private:
    typedef void(__stdcall* FormAction)();
    typedef bool(__stdcall* GetToggle)();

    HMODULE m_module;
    FormAction m_showForm;
    FormAction m_closeForm;
    GetToggle m_getBackground;
    GetToggle m_getSpotlights;
};
