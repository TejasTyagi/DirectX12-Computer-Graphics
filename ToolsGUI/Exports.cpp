#include "ToolsForm.h"

using namespace ToolsGUI;


extern "C" __declspec(dllexport)
void __stdcall ShowToolsForm()
{
    Application::EnableVisualStyles();

    Application::
        SetCompatibleTextRenderingDefault(
            false);

    ToolsForm^ form =
        gcnew ToolsForm();

    form->Show();
}


extern "C" __declspec(dllexport)
bool __stdcall GetToolsRedData()
{
    ToolsForm^ form =
        (ToolsForm^)
        Application::OpenForms[0];

    return
        form->
        checkBoxRed->
        Checked;
}


extern "C" __declspec(dllexport)
bool __stdcall GetToolsGreenData()
{
    ToolsForm^ form =
        (ToolsForm^)
        Application::OpenForms[0];

    return
        form->
        checkBoxGreen->
        Checked;
}


extern "C" __declspec(dllexport)
bool __stdcall GetToolsBlueData()
{
    ToolsForm^ form =
        (ToolsForm^)
        Application::OpenForms[0];

    return
        form->
        checkBoxBlue->
        Checked;
}