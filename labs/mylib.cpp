#include <windows.h>

HMODULE g_hModule = nullptr;
int number = 0;
extern "C" __declspec(dllexport)
int GetNumber(){
    return number;
}

BOOL WINAPI DllMain(
    HINSTANCE hinstDLL,
    DWORD fdwReason,
    LPVOID lpvReserved
){
    switch(fdwReason){
        case DLL_PROCESS_ATTACH:
        g_hModule = hinstDLL
    }
}