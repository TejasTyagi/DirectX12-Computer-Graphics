#include "ToolsForm.h"

using namespace ToolsGUI;

extern "C" __declspec(dllexport)
void __stdcall ShowToolsForm()
{
    Application::EnableVisualStyles();

    Application::
        SetCompatibleTextRenderingDefault(
            false
        );

    ToolsForm^ form =
        gcnew ToolsForm();

    form->Show();
}

extern "C" __declspec(dllexport)
int __stdcall GetToolsYData()
{
    ToolsForm^ form =
        (ToolsForm^)
        Application::OpenForms[0];

    return
        form->
        trackBarY->
        Value;
}

extern "C" __declspec(dllexport)
int __stdcall GetToolsUData()
{
    ToolsForm^ form =
        (ToolsForm^)
        Application::OpenForms[0];

    return
        form->
        trackBarU->
        Value;
}

extern "C" __declspec(dllexport)
int __stdcall GetToolsVData()
{
    ToolsForm^ form =
        (ToolsForm^)
        Application::OpenForms[0];

    return
        form->
        trackBarV->
        Value;
}

extern "C" __declspec(dllexport)
bool __stdcall GetToolsInvertData()
{
    ToolsForm^ form =
        (ToolsForm^)
        Application::OpenForms[0];

    return
        form->
        checkBoxInvert->
        Checked;
}