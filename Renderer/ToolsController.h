#pragma once

#include "StandardIncludes.h"

class ToolsController :
    public Singleton<ToolsController>
{
public:

    ToolsController();

    virtual ~ToolsController()
    {}

    typedef void(__stdcall* ShowToolsForm)();

    typedef int(__stdcall* GetToolsYData)();

    typedef int(__stdcall* GetToolsUData)();

    typedef int(__stdcall* GetToolsVData)();

    typedef bool(__stdcall* GetToolsInvertData)();

    void ShowForm() const
    {
        return m_showForm();
    }

    int GetYData() const
    {
        return m_getYData();
    }

    int GetUData() const
    {
        return m_getUData();
    }

    int GetVData() const
    {
        return m_getVData();
    }

    bool GetInvertData() const
    {
        return m_getInvertData();
    }

    void LoadToolsLibrary();

private:

    HMODULE m_module;

    ShowToolsForm
        m_showForm;

    GetToolsYData
        m_getYData;

    GetToolsUData
        m_getUData;

    GetToolsVData
        m_getVData;

    GetToolsInvertData
        m_getInvertData;
};