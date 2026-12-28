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
        g_hModule = hinstDLL;
        number = 100;

        break;
    

    case DLL_THREAD_ATTACH:
        break;
    
    case DLL_THREAD_DETACH:
        break;
    
    case DLL_PROCESS_DETACH:
        if(lpvReserved != nullptr){
            break;
        }
        number = 0;
        g_hModule = nullptr;
        break;
    
    }
    return TRUE;   
} 