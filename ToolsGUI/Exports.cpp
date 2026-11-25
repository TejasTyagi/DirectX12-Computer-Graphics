#include "ToolsForm.h"

using namespace ToolsGUI;
using namespace System::Windows::Forms;

static ToolsForm^ GetToolsForm()
{
    return dynamic_cast<ToolsForm^>(Application::OpenForms[L"ToolsForm"]);
}

extern "C" __declspec(dllexport)
void __stdcall ShowToolsForm()
{
    ToolsForm^ form = GetToolsForm();
    if (form != nullptr)
    {
        form->Show();
        return;
    }

    static bool initialized = false;
    if (!initialized)
    {
        Application::EnableVisualStyles();
        Application::SetCompatibleTextRenderingDefault(false);
        initialized = true;
    }

    form = gcnew ToolsForm();
    form->Show();
}

extern "C" __declspec(dllexport)
void __stdcall CloseToolsForm()
{
    ToolsForm^ form = GetToolsForm();
    if (form != nullptr)
        form->Close();
}

extern "C" __declspec(dllexport)
bool __stdcall GetRenderBackground()
{
    ToolsForm^ form = GetToolsForm();
    return form != nullptr && form->checkBoxBackground->Checked;
}

extern "C" __declspec(dllexport)
bool __stdcall GetRenderSpotlights()
{
    ToolsForm^ form = GetToolsForm();
    return form != nullptr && form->checkBoxSpotlights->Checked;
}
