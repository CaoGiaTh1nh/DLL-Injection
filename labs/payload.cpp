#include <windows.h>

BOOL WINAPI DllMain(
    HINSTANCE hinstDll,
    DWORD fdwReason, 
    LPVOID lpvReserved
){
    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        WinExec("calc.exe",SW_SHOW);
        break;
    
    case DLL_THREAD_ATTACH:
        break;
    case DLL_THREAD_DETACH:
        break;
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}