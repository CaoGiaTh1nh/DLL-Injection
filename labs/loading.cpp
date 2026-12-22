#include <stdio.h>
#include <windows.h>

int main(){
    HMODULE hModule = LoadLibraryExW(
        L"user32.dll",
        nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32
    );

    if(hModule == nullptr){
        printf("load fail\n");
        return 1;
    }
    
    printf("dll load at : %p\n",hModule);

    FARPROC func = GetProcAddress(
        hModule,
        "MessageBoxA"
    );

    printf("MessageBoxA at : %p\n", func);
    getchar();
    
    if(func== nullptr){
        FreeLibrary(hModule);
        return 1;
    }

    using MessageBoxCustom = int(WINAPI*)(
        HWND, LPCSTR  ,LPCSTR  ,UINT   
    );

    auto custom = (MessageBoxCustom)(func);

    custom(
        NULL,
        "Hello",
        "ABCD",
        MB_OK
    );


    return 0;
}