#include "GameController.h"

int main()
{
    auto& gc = GameController::GetInstance();
    gc.Initialize(GetModuleHandleW(nullptr), SW_SHOWNORMAL);
    gc.Run();
    return 0;
}
