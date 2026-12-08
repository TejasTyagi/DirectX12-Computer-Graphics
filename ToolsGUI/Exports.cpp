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
    if (Application::OpenForms->Count == 0) return false;
    ToolsForm^ form = dynamic_cast<ToolsForm^>(Application::OpenForms[0]);
    if (form == nullptr) return false;

    return
        form->
        checkBoxRed->
        Checked;
}


extern "C" __declspec(dllexport)
bool __stdcall GetToolsGreenData()
{
    if (Application::OpenForms->Count == 0) return false;
    ToolsForm^ form = dynamic_cast<ToolsForm^>(Application::OpenForms[0]);
    if (form == nullptr) return false;

    return
        form->
        checkBoxGreen->
        Checked;
}


extern "C" __declspec(dllexport)
bool __stdcall GetToolsBlueData()
{
    return false;
}
